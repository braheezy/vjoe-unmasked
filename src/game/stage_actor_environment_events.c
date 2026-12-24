#include "include_asm.h"

extern void (*lbl_80241CEC[])(void* actor);

void fn_80153E44(void* actor)
{
    lbl_80241CEC[((unsigned char*)actor)[0x90]](actor);
}

void fn_80153E7C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* object;
    int state = p[0x91];
    switch (state) {
    case 0:
        if (*(int*)(lbl_803381B0 + 0x120) < 0) {
            if (*(unsigned int*)(lbl_803381B0 + 0xa74) & 0x01000000) {
                p[0x91]++;
                *(unsigned int*)(lbl_803381B0 + 0xa80) |= 0x100;
            }
        } else {
            p[0x91]++;
        }
        break;
    case 1:
        if (*(int*)(lbl_803381B0 + 0x120) < 0) {
            *(void**)(p + 0xd8) = fn_800F47C8(-1, 0x40007, 0x61, 0, 0.0f, 0,
                0.0f, *(float*)(player + 0x188), *(float*)(player + 0x18c), 0x202, 0);
            object = fn_800F47C8(-1, 0x48047, 0x62, 0, 0.0f, 0,
                0.0f, *(float*)(player + 0x188), *(float*)(player + 0x18c), 0x202, 0);
            *(void**)(p + 0xdc) = object;
            if (object) {
                *(void**)(object + 0x808) = *(void**)(p + 0xd8);
            }
            object = fn_800F47C8(-1, 0x48047, 0x62, 1, 0.0f, 0,
                0.0f, *(float*)(player + 0x188), *(float*)(player + 0x18c), 0x202, 0);
            *(void**)(p + 0xe0) = object;
            if (object) {
                *(void**)(object + 0x808) = *(void**)(p + 0xd8);
            }
            *(unsigned int*)(lbl_803381B0 + 0xa70) |= 0x200;
            p[0x91] = *(short*)(p + 0xa0) = 0;
            p[0x90] = 1;
        }
        break;
    }
}

void fn_80154008(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern short fn_80154844(void);
    extern void fn_80154758(void*);
    extern void fn_801548C8(void*);
    extern void* memset_like();
    extern void fn_8018B500(int,int,int);
    extern void fn_8019CF9C(void*);
    extern int fn_801542B8(void*,void*);
    extern unsigned char* lbl_80241C54[];
    extern unsigned char* lbl_80241C6C[];
    extern unsigned char* lbl_80241C84[];
    extern short lbl_80241CA0[][2],lbl_80241CB8[][2],lbl_80241CD0[][2];
    extern const float lbl_80209244[];
    struct WaveCount { short unused, count; };
    unsigned char* context;
    unsigned char* p=actor;
    unsigned char* object=*(unsigned char**)(p+0xd8);
    unsigned char* target=*(unsigned char**)(lbl_803381B0+0x1ddc);
    int limit=6;
    switch ((signed char)lbl_803381B0[0xf1]) {
    case 1: break;
    case 2: case 3: limit=7; break;
    }
    context=lbl_803381B0;
    if (*(int*)(context+0xc5c)>=0) {
        switch (p[0x91]) {
        case 0:
            ++*(short*)(p+0xa0);
            *(unsigned int*)(context+0xa80)|=0x100;
            if (*(short*)(p+0xa0)>140) p[0x91]++;
            break;
        case 1:
            if (*(int*)(context+0x120)<0) {
                *(unsigned int*)(context+0xc5c)|=0x80000000;
                *(unsigned int*)(context+0xa80)&=~0x100u;
                p[0x91]++;
            }
            break;
        }
    }
    if (*(unsigned int*)(lbl_803381B0+0xa70)&0x08000000) return;
    if (!fn_80154844()) {
        unsigned char* resetContext=lbl_803381B0;
        *(short*)(p+0x1a0)=0;
        memset_like(resetContext+0xa90,0,8);
        if (*(short*)(p+0x9e)<limit) *(unsigned int*)(lbl_803381B0+0xa7c)&=~0x80000000u;
    }
    *(float*)(target+0xc)=*(float*)(object+0x68)-lbl_80209244[0];
    fn_80154758(actor);
    fn_801548C8(actor);
    if (*(short*)(p+0x9e)>=limit) {
        fn_8018B500(0x5c,3,1);
        fn_8019CF9C(actor);
    } else if (*(short*)(p+0x1a0)!=1) {
        unsigned char* table;
        int count;
        short i;
        switch ((signed char)lbl_803381B0[0xf1]) {
        case 1:
            table=lbl_80241C6C[*(short*)(p+0x9e)];
            count=((struct WaveCount*)lbl_80241CB8)[*(short*)(p+0x9e)].count;
            break;
        case 2: case 3:
            table=lbl_80241C84[*(short*)(p+0x9e)];
            count=((struct WaveCount*)lbl_80241CD0)[*(short*)(p+0x9e)].count;
            break;
        default:
            table=lbl_80241C54[*(short*)(p+0x9e)];
            count=((struct WaveCount*)lbl_80241CA0)[*(short*)(p+0x9e)].count;
            break;
        }
        for (i=0;i<count;i++) {
            unsigned char* flagsBase=(unsigned char*)((i>>5)*4+(unsigned int)p);
            unsigned int mask=0x80000000u>>(i&31);
            if (!(*(unsigned int*)(flagsBase+0x198)&mask)) {
                unsigned char* entry=(unsigned char*)(i*24+(unsigned int)table);
                if (*(float*)(object+0x18c)>*(float*)entry) {
                    if (fn_801542B8(entry,actor)) {
                        *(unsigned int*)(flagsBase+0x198)|=mask;
                        if (i==count-1) {
                            *(short*)(p+0x9c)=0;
                            *(unsigned int*)(p+0x198)=0;
                            ++*(short*)(p+0x9e);
                            *(short*)(p+0x1a0)=1;
                            *(unsigned int*)(lbl_803381B0+0xa7c)|=0x80000000;
                        }
                    }
                }
            }
        }
    }
}

int fn_801542B8(void* event, void* actor)
{
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void* fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    unsigned char* p = event;
    unsigned char* a = actor;
    unsigned char* base = *(unsigned char**)(a + 0xd8);
    unsigned char* object;
    /* The high half of each spawn ID holds the wrapping sequence number.
     * Widen the final slot sum to retain the packed-ID addition grouping. */
    short i;
    int flags;
    switch (*(unsigned int*)(p + 4)) {
    case 0x16:
        if (p[0x14] == 1) {
            for (i = 0; i < 5; i++) {
                object = fn_8009F3C4(-1, 0x6b707, *(int*)(p + 4),
                    (int)((long long)i + ((int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16) + 0x10)),
                    3.1415927f, 255, *(float*)(p + 8), *(float*)(p + 12),
                    *(float*)(base + 0x18c) + *(float*)(p + 16) + (float)(i * 100),
                    0x202, p[0x15], 0);
                if (object) {
                    *(float*)(object + 0x268) = 7.0f;
                    *(float*)(object + 0x26c) = *(float*)(object + 0x18c);
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                object = fn_8009F3C4(-1, 0x6b707, *(int*)(p + 4),
                    (int)((long long)i + ((int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16) + 0x20)),
                    3.1415927f, 255, *(float*)(p + 8), *(float*)(p + 12),
                    *(float*)(base + 0x18c) + *(float*)(p + 16) + (float)(i * 100),
                    0x202, p[0x15], 0);
                if (object) {
                    *(float*)(object + 0x7c4) = 0.0f;
                    *(float*)(object + 0x7c8) = *(float*)(object + 0x188);
                    *(float*)(object + 0x7cc) = *(float*)(object + 0x18c) - *(float*)(p + 16) - 300.0f;
                    *(float*)(object + 0x26c) = *(float*)(object + 0x18c);
                    *(float*)(object + 0x268) = 7.0f;
                }
            }
        }
        break;
    case 0x15:
        for (i = 0; i < 5; i++) {
            fn_8009F3C4(-1, 0x6b707, *(int*)(p + 4),
                (int)((long long)i + ((int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16) + 2)),
                3.1415927f, 255, *(float*)(p + 8), *(float*)(p + 12),
                *(float*)(base + 0x18c) + *(float*)(p + 16), 0x100501, p[0x15], 0);
        }
        break;
    case 0x10:
        for (i = 0; i < 5; i++) {
            fn_8009F3C4(-1, 0x6b707, *(int*)(p + 4),
                (int)((long long)i + ((int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16) + 3)),
                3.1415927f, 255, *(float*)(p + 8), *(float*)(p + 12),
                *(float*)(base + 0x18c) + *(float*)(p + 16), 0x100501, p[0x15], 0);
        }
        break;
    case 0xae:
        flags = p[0x14];
        if (flags & 0x80) {
            fn_8009F4E8(-1, 0x6b707, 0xae,
                (flags & 0x7f) | (int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16),
                0.0f, 255, *(float*)(p + 8), *(float*)(p + 12),
                *(float*)(base + 0x18c) - *(float*)(p + 16), 0x100501, p[0x15], 0);
        } else {
            fn_8009F4E8(-1, 0x6b707, 0xae,
                (flags & 0x7f) | (int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16),
                3.1415927f, 255, *(float*)(p + 8), *(float*)(p + 12),
                *(float*)(base + 0x18c) + *(float*)(p + 16), 0x100501, p[0x15], 0);
        }
        break;
    case 9:
        flags = p[0x14];
        fn_8009F3C4(-1, 0x6b707, 9,
            flags | (int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16),
            3.1415927f, 255, *(float*)(p + 8), *(float*)(p + 12),
            *(float*)(base + 0x18c) + *(float*)(p + 16), 0x100501, p[0x15], 0);
        break;
    case 0xbe:
        fn_8009F3C4(-1, 0x6b707, 0xbe,
            (int)((unsigned int)(++*(unsigned short*)(a + 0x9c)) << 16),
            3.1415927f, 255, *(float*)(p + 8), *(float*)(p + 12),
            *(float*)(base + 0x18c) + *(float*)(p + 16), 0x100501, 255, 0);
        break;
    }
    return 1;
}

void fn_80154758(void* unused)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    unsigned char* p;
    unsigned char* player = lbl_802C6280;
    unsigned char* context = lbl_803381B0;
    for (p = *(unsigned char**)(context + 4);
         p < *(unsigned char**)(context + 4) + *(unsigned int*)(context + 0x38) * 0x1270;
         p += 0x1270) {
        if (*(unsigned int*)(p + 0x8c) & 7) {
            if (p[0x94] == 9) {
                if (*(unsigned int*)(p + 0xb7c) & 0x40000000) {
                    *(unsigned int*)(p + 0x7a8) |= 0x80000000;
                }
            } else {
                if (*(int*)(p + 0xb7c) < 0) {
                    *(unsigned int*)(p + 0x7a8) |= 0x80000000;
                } else {
                    if (((*(float*)(player + 0x188) - *(float*)(p + 0x188)) < 0.0f ?
                         -(*(float*)(player + 0x188) - *(float*)(p + 0x188)) :
                          (*(float*)(player + 0x188) - *(float*)(p + 0x188))) > 2000.0f) {
                        *(unsigned int*)(p + 0x7a8) |= 0x80000000;
                    } else if (*(int*)(p + 0x250) == 0) {
                        if (((*(float*)(player + 0x18c) - *(float*)(p + 0x18c)) < 0.0f ?
                             -(*(float*)(player + 0x18c) - *(float*)(p + 0x18c)) :
                              (*(float*)(player + 0x18c) - *(float*)(p + 0x18c))) > 2000.0f) {
                            *(unsigned int*)(p + 0x7a8) |= 0x80000000;
                        }
                    }
                }
            }
        }
    }
}

extern unsigned char* lbl_803381B0;

short fn_80154844(void)
{
    short count = 0;
    short i;
    for (i = 0; (unsigned int)i < *(unsigned int*)(lbl_803381B0 + 0x38); i++) {
        unsigned char* actor = *(unsigned char**)(lbl_803381B0 + 4) + i * 0x1270;
        if ((*(unsigned int*)(actor + 0x8c) & 1) &&
            actor[0x94] != 0xc5 && actor[0x94] != 0x55 &&
            actor[0x94] != 0xbc && actor[0x94] != 0x2d &&
            actor[0x94] != 0x54) {
            count++;
        }
    }
    return count;
}

void fn_801548C8(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern void* fn_800F4A14(int type, int index);

    unsigned char* player = lbl_802C6280;
    unsigned char* lower = fn_800F4A14(0x62, 0);
    unsigned char* upper = fn_800F4A14(0x62, 1);

    if (*(float*)(player + 0x18c) > *(float*)(lower + 0x18c)) {
        *(float*)(player + 0x18c) = *(float*)(lower + 0x18c);
    }
    if (*(float*)(player + 0x18c) < *(float*)(upper + 0x18c)) {
        *(float*)(player + 0x18c) = *(float*)(upper + 0x18c);
    }
}

extern void (*lbl_80241CF4[3])(void*);

void fn_80154938(void* actor)
{
    lbl_80241CF4[((unsigned char*)actor)[0x90]](actor);
}

void fn_80154970(void* actor)
{
    typedef struct EntityLookupRecord {
        unsigned char before_flags[0x8c];
        unsigned int flags;
        unsigned char before_id[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    } EntityLookupRecord;
    extern EntityLookupRecord* findActiveEntityById(int id);
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_80154CAC(void);
    extern void fn_8019CF9C(void* actor);
    unsigned char* p = actor;
    EntityLookupRecord* object;
    if (!(*(unsigned int*)(lbl_803381B0 + 0x120) & 0x4000)) {
        object = findActiveEntityById(0x194);
        if (object) object->flags &= ~4u;
        object = findActiveEntityById(0x21c);
        if (object) object->flags &= ~4u;
    } else {
        object = findActiveEntityById(0);
        if (object) object->flags &= ~4u;
        object = findActiveEntityById(0x21b);
        if (object) object->flags &= ~4u;
        object = findActiveEntityById(0x194);
        if (object) object->flags |= 4;
        object = findActiveEntityById(0x21c);
        if (object) object->flags |= 4;
    }
    fn_800F47C8(-1, 0x47, 0xa3, 0, 0.0f, 255,
                0.0f, 0.0f, 0.0f, 0x202, 0);
    if (*(unsigned int*)(lbl_803381B0 + 0x144) & 0x08000000) {
        *(unsigned int*)(lbl_803381B0 + 0x120) |= 0x4000;
        fn_80154CAC();
    } else {
        *(void**)(p + 0xd8) = fn_800F47C8(-1, 0x40000007, 0x38, 0, -1.5707963705062866f, 255,
                2021.0f, 200.0f, 3101.0f, 0x202, 0);
        *(void**)(p + 0xdc) = fn_800F47C8(-1, 0x40000007, 0x39, 0, -1.5707963705062866f, 255,
                2021.0f, 200.0f, 2900.0f, 0x202, 0);
        *(void**)(p + 0xe0) = fn_800F47C8(-1, 0x47, 0xde, 0, 0.0f, 255,
                0.0f, 0.0f, 0.0f, 0x202, 0);
    }
    if (*(unsigned int*)(lbl_803381B0 + 0x120) & 0x4000) {
        fn_8019CF9C(actor);
    } else {
        p[0x90] = 1;
    }
}

void fn_80154B84(void* actor)
{
    typedef struct EntityLookupRecord {
        unsigned char before_flags[0x8c];
        unsigned int flags;
        unsigned char before_id[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    } EntityLookupRecord;
    extern EntityLookupRecord* findActiveEntityById(int id);
    extern void fn_80154CAC(void);
    extern void fn_8019C7CC(void* entity);
    extern void fn_80005490(short index);
    extern void fn_8018A744(void* actor, int flag);
    extern void fn_8019CF9C(void* actor);
    unsigned char* context = lbl_803381B0 + 0x10000;
    unsigned char* p = actor;
    unsigned char* first = *(unsigned char**)(p + 0xd8);
    unsigned char* second = *(unsigned char**)(p + 0xdc);
    void* third = *(void**)(p + 0xe0);
    EntityLookupRecord* entity;

    fn_80154CAC();
    *(unsigned int*)(lbl_803381B0 + 0x120) |= 0x4000;
    entity = findActiveEntityById(0x21b);
    if (entity) entity->flags &= ~4u;
    entity = findActiveEntityById(0x21c);
    if (entity) entity->flags |= 4;
    entity = findActiveEntityById(0x194);
    if (entity) entity->flags |= 4;
    entity = findActiveEntityById(0);
    if (entity) entity->flags &= ~4u;
    *(unsigned int*)(context - 0x20e0) &= ~1u;
    fn_8019C7CC(third);
    *(float*)(first + 0x68) = 3300.0f;
    *(float*)(second + 0x68) = 2700.0f;
    *(unsigned int*)(lbl_803381B0 + 0xa98) &= ~0x100u;
    fn_80005490(*(short*)(p + 0xd2));
    *(unsigned int*)(lbl_803381B0 + 0xa98) &= ~0x200u;
    fn_8018A744(actor, 0);
    fn_8019CF9C(actor);
}

typedef struct EnvironmentEventActor {
    unsigned char pad00[0x8c];
    unsigned int flags;
    unsigned char pad90[4];
    unsigned char type;
    unsigned char pad95[0xf3];
    float value;
    unsigned char pad18c[0x624];
    float height;
    unsigned char pad7b4[0x2d4];
} EnvironmentEventActor;

typedef struct EnvironmentEventState {
    unsigned char pad00[8];
    EnvironmentEventActor* actors;
    unsigned char pad0c[0x30];
    unsigned int count;
    unsigned char pad40[0xc1c];
    unsigned int flags;
} EnvironmentEventState;

void fn_80154CAC(void)
{
    EnvironmentEventState* state;
    short i;
    for (i = 0; (unsigned int)i < ((EnvironmentEventState*)lbl_803381B0)->count; i++) {
        EnvironmentEventActor* actor = &((EnvironmentEventState*)lbl_803381B0)->actors[i];
        if ((actor->flags & 1) && actor->type == 0x42) {
            actor->value = actor->height + 330.0f;
        }
    }
    state = (EnvironmentEventState*)lbl_803381B0;
    state->flags |= 0x04000000;
}

void fn_80154D28(void* actor)
{
    extern void* fn_8009F844(int id);
    extern void fn_8012A478(void);
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80188D90(void*);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int sound);
    extern void fn_8018B2E8(int, int);
    extern void fn_800D75D4(int);
    extern int fn_8018AC50(void*, void*, void*);
    extern void fn_80154E90(void*);
    extern const float lbl_8020928C[], lbl_80209290[], lbl_80209294[];
    extern const float lbl_80209298[], lbl_8020929C[], lbl_802092A0[];
    unsigned char* p = actor;
    unsigned char* other;
    switch (p[0x91]) {
    case 0:
        other = fn_8009F844(0x8c);
        if (other && (*(unsigned int*)(other + 0xa14) & 0x400000)) {
            unsigned char* context;
            fn_8012A478();
            fn_8018A344(1, 0);
            context = lbl_803381B0;
            *(unsigned int*)(context + 0xa98) |= 0x200;
            *(unsigned int*)(context + 0xa70) |= 8;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020928C[0], lbl_80209290[0], lbl_80209294[0],
                        lbl_80209298[0], lbl_8020929C[0], lbl_802092A0[0]);
            p[0x91]++;
        }
        break;
    case 1:
        fn_80188D90(actor);
        break;
    case 2:
        if ((*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x100000) && fn_8012A4B0()) {
            fn_8012A368(0x1a);
            fn_8018B2E8(0x426, 0x128);
            fn_800D75D4(13);
            p[0x91]++;
        }
        break;
    case 3:
        if (fn_8018AC50(actor, 0, 0)) {
            p[0x90] = 2;
        } else {
            fn_80154E90(actor);
        }
        break;
    }
}

void fn_80154E90(void* actor)
{
    struct Position { float x, y, z; };
    typedef struct EntityLookupRecord {
        unsigned char before_flags[0x8c];
        unsigned int flags;
        unsigned char before_id[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    } EntityLookupRecord;
    extern EntityLookupRecord* findActiveEntityById(int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80005378(int, int, float);
    extern void fn_80005490(short);
    extern void fn_8019C7CC(void*);
    extern const struct Position lbl_802092A4[];
    extern const float lbl_802092B0[], lbl_802092C0[];
    extern const float lbl_802092C4[], lbl_802092C8[], lbl_802092CC[], lbl_802092D0[], lbl_802092D4[], lbl_802092D8[], lbl_802092DC[];
    extern const float lbl_802092E0[], lbl_802092E4[], lbl_802092E8[], lbl_802092EC[], lbl_802092F0[], lbl_802092F4[], lbl_802092F8[], lbl_802092FC[], lbl_80209300[];
    struct Position position = lbl_802092A4[0];
    unsigned char* p = actor;
    unsigned char* first = *(unsigned char**)(p + 0xd8);
    unsigned char* second = *(unsigned char**)(p + 0xdc);
    unsigned char* third = *(unsigned char**)(p + 0xe0);
    EntityLookupRecord* object;
    unsigned char* context = lbl_803381B0;
    unsigned char* far = context + 0x10000;
    /* The first state advances this counter a second time below. */
    ++*(short*)(p + 0xa0);
    switch (p[0x93]) {
    case 0:
        if (++*(short*)(p + 0xa0) == 0x100) {
            object = findActiveEntityById(0x21b);
            if (object) object->flags &= ~4u;
            object = findActiveEntityById(0x21c);
            if (object) object->flags |= 4;
        }
        if (*(short*)(p + 0xa0) > 0x250) {
            fn_8012A478();
            if (fn_8012A4B0()) {
                fn_8012A368(0x17);
                p[0x93]++;
            }
        }
        break;
    case 1:
        *(unsigned int*)(context + 0xa8c) |= 0x02000000;
        *(int*)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 30, 0);
        *(short*)(p + 0x9c) = 120;
        *(float*)(first + 0xa4) = (*(float*)(first + 0x1a4) - lbl_802092B0[0]) / (float)*(short*)(p + 0x9c);
        *(float*)(second + 0xa4) = (*(float*)(second + 0x1a4) - lbl_802092C0[0]) / (float)*(short*)(p + 0x9c);
        p[0x93]++;
        break;
    case 2:
        if (fn_800E2A20(*(int*)(p + 0x198))) {
            fn_800E2A5C(*(int*)(p + 0x198));
            fn_800E28FC(0x14000000, 255, 0, 30, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_802092C4[0], lbl_802092C8[0], lbl_802092CC[0], lbl_802092D0[0], lbl_802092D4[0], lbl_802092D8[0]);
            *(int*)(p + 0xd0) = fn_80005378(2, -1, lbl_802092DC[0]);
            p[0x93]++;
        }
        break;
    case 3:
        *(float*)(third + 0x64) -= lbl_802092E0[0];
        if (*(float*)(third + 0x64) < lbl_802092E4[0]) {
            *(unsigned int*)(context + 0x120) |= 0x4000;
            *(unsigned int*)(context + 0xa98) &= ~0x200u;
            fn_80005490(*(short*)(p + 0xd2));
            fn_8019C7CC(third);
            p[0x93]++;
        }
        break;
    case 4:
        *(unsigned int*)(context + 0xa98) |= 0x100;
        *(unsigned int*)(far - 0x20e0) |= 1;
        *(struct Position*)(far - 0x20dc) = position;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_802092E8[0], lbl_802092EC[0], lbl_802092F0[0], lbl_802092F4[0], lbl_802092F8[0], lbl_802092FC[0]);
        {
            unsigned char* fresh = lbl_803381B0;
            *(float*)(fresh + 0x1c00) = *(float*)(fresh + 0x1bfc) = lbl_80209300[0];
            *(unsigned int*)(fresh + 0xa78) |= 0x08000000;
        }
        p[0x93]++;
        break;
    case 5:
        if (*(short*)(p + 0x9e) > 60) {
            *(unsigned int*)(context + 0xa98) &= ~0x100u;
            object = findActiveEntityById(0x194);
            if (object) object->flags |= 4;
            object = findActiveEntityById(0);
            if (object) object->flags &= ~4u;
        }
        if (++*(short*)(p + 0x9e) > 80) p[0x93]++;
        break;
    case 6:
        *(float*)(context + 0x1af8) -= lbl_802092DC[0];
        if (*(float*)(context + 0x1af8) < *(float*)(first + 0x64)) {
            *(int*)(p + 0xd0) = fn_80005378(2, -1, lbl_802092DC[0]);
            p[0x93]++;
        }
        break;
    case 7:
        *(float*)(first + 0x68) -= *(float*)(first + 0xa4);
        *(float*)(second + 0x68) -= *(float*)(second + 0xa4);
        if (--*(short*)(p + 0x9c) < 0) {
            fn_80005490(*(short*)(p + 0xd2));
            p[0x93]++;
        }
        break;
    case 8:
        *(int*)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 30, 0);
        p[0x93]++;
        break;
    case 9:
        if (fn_800E2A20(*(int*)(p + 0x198))) {
            fn_800E2A5C(*(int*)(p + 0x198));
            fn_800E28FC(0x14000000, 255, 0, 30, 0);
            p[0x90] = 2;
        }
        break;
    }
}

extern void (*lbl_80241D00[])(void* actor);

void fn_8015536C(void* actor)
{
    lbl_80241D00[((unsigned char*)actor)[0x90]](actor);
}

void fn_801553A4(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_801553B0(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_80003480(void);
    extern void fn_801C86F8(void*,float,float,float);
    extern void fn_80155970(void*);
    extern void fn_8018E5C4(int,int,int);
    extern void fn_801556C4(void*);
    extern const float lbl_80209308[],lbl_8020930C[],lbl_80209310[],lbl_80209314[],lbl_80209318[],lbl_8020931C[],lbl_80209320[],lbl_80209324[],lbl_80209328[],lbl_8020932C[],lbl_80209330[],lbl_80209340[],lbl_80209344[],lbl_80209348[];
    extern const double lbl_80209338[];
    unsigned char* p=actor;
    unsigned char* player=lbl_802C6280;
    float step=*(float*)(lbl_803381B0+0x52484);
    float angle=lbl_80209308[0];
    if (!(*(unsigned int*)(lbl_803381B0+0xa70)&0x08000000)) {
        if (*(unsigned int*)(lbl_803381B0+0xab0)&0x80000000) {
            float distance;
            unsigned char* context;
            *(short*)(p+0x9c)=1;
            distance=*(float*)(player+0x1a0)-*(float*)(player+0x2d4)-lbl_8020930C[0];
            if (distance>lbl_80209310[0]) {
                if (distance>lbl_8020930C[0]) distance=lbl_8020930C[0];
                angle=(lbl_8020930C[0]-distance)/lbl_8020930C[0]*lbl_80209308[0];
            }
            context=lbl_803381B0;
            *(float*)(context+0x1b04)=lbl_80209314[0];
            *(float*)(context+0x1af8)=lbl_80209314[0];
            *(float*)(context+0x1b0c)=angle*lbl_80209318[0]/lbl_8020930C[0]+lbl_8020931C[0];
            *(float*)(context+0x1b10)=lbl_80209320[0];
            *(float*)(context+0x1af4)=lbl_80209310[0];
            *(float*)(context+0x1b24)=lbl_80209324[0];
            *(float*)(context+0x1b2c)=lbl_80209328[0];
            *(float*)(context+0x1b30)=lbl_8020932C[0];
        } else if (*(short*)(p+0x9c)==1) {
            fn_80003480();
            *(short*)(p+0x9c)=0;
        }
    }
    { unsigned char* context=lbl_803381B0;
    if (*(unsigned int*)(context+0x120)&0x4000) {
        unsigned char* object;
        *(unsigned int*)(context+0xa98)&=~0x200u;
        *(unsigned int*)(context+0xa88)&=~0x02000000u;
        object=*(unsigned char**)(context+0xc);
        if (object<*(unsigned char**)(context+0xc)+*(unsigned int*)(context+0x40)*0x7c8) do {
            switch (*(unsigned short*)(object+0x7b8)) {
            case 0x114:case 0x115:case 0x116:case 0x117:case 0x118:case 0x119:case 0x11a:case 0x11b:
                *(unsigned int*)(object+0x178)|=0x10;
                *(float*)(object+0xa4)+=(step*lbl_80209330[0])*lbl_80209338[0];
                if (*(float*)(object+0xa4)>lbl_80209340[0]) *(float*)(object+0xa4)=lbl_80209310[0];
                fn_801C86F8(object+0x27c,lbl_80209310[0],-*(float*)(object+0xa4),lbl_80209340[0]);
                break;
            }
            object+=0x7c8;
        } while (object<*(unsigned char**)(lbl_803381B0+0xc)+*(unsigned int*)(lbl_803381B0+0x40)*0x7c8);
        if (!(*(unsigned int*)(lbl_803381B0+0xa70)&0x08000000)) fn_80155970(*(void**)(lbl_803381B0+0x1dd4));
    } else {
        unsigned char* context;
        fn_8018E5C4(2,9,0);
        fn_8018E5C4(2,0,0);
        context=lbl_803381B0;
        if (*(unsigned int*)(context+0xab0)&0x00400000) {
            *(float*)(context+0x52424)=lbl_80209344[0];
            if (!(*(unsigned int*)(context+0xa70)&0x08000000)) *(unsigned int*)(context+0xa88)|=0x02000000;
        } else if (*(int*)(context+0xab0)<0) {
            *(float*)(context+0x52424)=lbl_80209348[0];
            if (!(*(unsigned int*)(context+0xa70)&0x08000000)) *(unsigned int*)(context+0xa88)|=0x02000000;
        } else {
            *(unsigned int*)(context+0xa88)&=~0x02000000u;
        }
        if (*(float*)(lbl_803381B0+0x19ec)<*(float*)(lbl_803381B0+0x52424)) {
            *(unsigned int*)(lbl_803381B0+0xa98)|=0x200;
        } else {
            *(unsigned int*)(lbl_803381B0+0xa98)&=~0x200u;
        }
    }
    }
    fn_801556C4(actor);
}

void fn_801556C4(void* actor)
{
    struct ShortTable { short values[3]; };
    extern const struct ShortTable lbl_8020934C[], lbl_80209352[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void* fn_800F4A14(int, int);
    extern void fn_8018A744(void*, int);
    struct ContextBits {
        unsigned char padding[0x104];
        unsigned int complete[16];
        unsigned int triggers[16];
    };
    struct ShortTable triggers = lbl_8020934C[0];
    unsigned char* p = actor;
    struct ShortTable complete = lbl_80209352[0];
    short i;
    for (i = 0; i < 3; i++) {
        if (!(((struct ContextBits*)lbl_803381B0)->complete[complete.values[i] >> 5] &
              (0x80000000u >> (complete.values[i] & 31)))) {
            if (((struct ContextBits*)lbl_803381B0)->triggers[triggers.values[i] >> 5] &
                (0x80000000u >> (triggers.values[i] & 31))) {
                switch (p[0x92]) {
                case 0: {
                    unsigned char* context;
                    fn_8018A344(3, 3);
                    context = lbl_803381B0;
                    *(unsigned int*)(context + 0xa80) |= 0xe0000;
                    *(unsigned int*)(context + 0xa70) |= 8;
                    fn_8009FEC0(0x42, 4, 6);
                    fn_8009FEC0(0xdf, 4, 6);
                    fn_8009FEC0(0xe0, 4, 6);
                    fn_8009FEC0(0xe1, 4, 6);
                    fn_8009FEC0(0xa3, 4, 6);
                    fn_800050EC(0, 0, 0);
                    if (i == 0) {
                        fn_80004FF8(2530.0f, -420.0f, 5735.0f,
                                    -0.2f, 5.48f, 530.0f);
                    }
                    if (i == 1) {
                        fn_80004FF8(4108.0f, 197.0f, 7210.0f,
                                    -0.1f, 3.91f, 340.0f);
                    }
                    if (i == 2) {
                        fn_80004FF8(2823.0f, 817.0f, 8841.0f,
                                    -0.06f, 2.27f, 310.0f);
                    }
                    p[0x92]++;
                    break;
                }
                case 1: {
                    unsigned char* object = fn_800F4A14(0x42, i + 13);
                    if (object && object[0x91] == 0) {
                        p[0x92]++;
                    }
                    break;
                }
                case 2:
                    fn_8018A744(actor, 0);
                    ((struct ContextBits*)lbl_803381B0)->complete[complete.values[i] >> 5] |=
                        0x80000000u >> (complete.values[i] & 31);
                    p[0x92] = 0;
                    break;
                }
            }
        }
    }
}

extern int fn_800EA708(void**, int, int);

extern void fn_800E9AD8(void*, float*, int);

extern const float lbl_802093A0[], lbl_802093A4[], lbl_802093A8[], lbl_802093AC[];

extern const float lbl_802093B0[], lbl_802093B4[], lbl_802093B8[], lbl_802093BC[];

extern const float lbl_802093C0[], lbl_802093C4[], lbl_802093C8[], lbl_802093CC[];

void fn_80155970(void* owner)
{
    void* objects[256];
    short i;
    int count;
    int selected = 0;
    float* delta = 0;
    float step = *(float*)(lbl_803381B0 + 0x52484) * lbl_802093A0[0];
    float first[3] = {lbl_802093A4[0], lbl_802093A4[0], step * lbl_802093A8[0]};
    float second[3] = {lbl_802093A4[0], step * lbl_802093AC[0], step * lbl_802093A8[0]};
    count = fn_800EA708(objects, 0x2003, 0x80);
    for (i = 0; i < count; i++) {
        unsigned char* object = objects[i];
        if ((*(float*)(object + 0x18c) > lbl_802093B0[0] &&
             *(float*)(object + 0x18c) < lbl_802093B4[0]) ||
            (*(float*)(object + 0x18c) > lbl_802093B8[0] &&
             *(float*)(object + 0x18c) < lbl_802093BC[0])) {
            selected = 1;
            delta = first;
        }
        if ((*(float*)(object + 0x18c) > lbl_802093C0[0] &&
             *(float*)(object + 0x18c) < lbl_802093C4[0]) ||
            (*(float*)(object + 0x18c) > lbl_802093C8[0] &&
             *(float*)(object + 0x18c) < lbl_802093CC[0])) {
            selected = 1;
            delta = second;
        }
        if (*(void**)(object + 0x30c) == owner && selected == 1) {
            if (object[0x97] != 1 ||
                (object[0x7e7] == 0 && *(float*)(object + 0x7ec) == lbl_802093A4[0])) {
                fn_800E9AD8(object, delta, 0);
            } else {
                *(float*)(object + 0x1b8) += delta[1];
                *(float*)(object + 0x260) += delta[1];
            }
        }
        selected = 0;
    }
}

extern unsigned char lbl_802093D0[];

extern int fn_8012A0C4(unsigned short group, int sound);

extern int fn_80129D10(int group, int sound);

extern void fn_8019CF9C(void* actor);

void fn_80155B7C(void* actor)
{
    struct HandlerTable { void (*handlers[2])(void*); };
    struct HandlerTable table = *(struct HandlerTable*)lbl_802093D0;
    unsigned char* p = actor;
    unsigned char* context = lbl_803381B0;
    short i;
    if (*(unsigned int*)(context + 0x120) & 0x4000) {
        table.handlers[p[0x90]](actor);
        {
            unsigned char** children = (unsigned char**)(p + 0xd8);
            for (i = 0; i < 4; i++) {
                unsigned char* linked = children[i];
                if (linked) {
                    linked[0x95] = 4;
                }
            }
        }
        fn_8019CF9C(actor);
    } else {
        if (!(*(unsigned int*)(context + 0xa90) & 0x40) &&
            !(*(unsigned int*)(context + 0xa70) & 0x08004000)) {
            if (!fn_8012A0C4(1, 10)) {
                fn_80129D10(1, 10);
            }
            if (!fn_8012A0C4(1, 11)) {
                fn_80129D10(1, 11);
            }
        }
        table.handlers[p[0x90]](actor);
    }
}

void fn_80155C9C(void* actor)
{
    struct Variants { unsigned short values[2][4]; };
    extern const struct Variants lbl_802093D8;
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8015600C(void*, float, float, float);
    struct Variants variants = lbl_802093D8;
    unsigned char* p = actor;
    unsigned char* object;
    int variant = 0;
    if (*(unsigned int*)(lbl_803381B0 + 0x144) & 0x40000000) variant = 1;

    object = fn_800F47C8(-1, 0x40007, 0x3e, variants.values[variant][0] | 0x30,
                        0.0f, 255, 0.0f, 500.0f, 6000.0f, 0x202, 0);
    *(void**)(p + 0xd8) = object;
    fn_8015600C(object, 1.2f, 2.0f, 180.0f);
    object = fn_800F47C8(-1, 0x40007, 0x3e, variants.values[variant][1] | 0x20,
                        0.0f, 255, 0.0f, 50.0f, 6400.0f, 0x202, 0);
    *(void**)(p + 0xdc) = object;
    fn_8015600C(object, 1.2f, 2.0f, 0.0f);
    object = fn_800F47C8(-1, 0x40007, 0x3e, variants.values[variant][2] | 0x30,
                        0.0f, 255, 0.0f, 100.0f, 6855.0f, 0x202, 0);
    *(void**)(p + 0xe0) = object;
    fn_8015600C(object, 1.2f, 1.5f, 180.0f);
    object = fn_800F47C8(-1, 0x40007, 0x3e, variants.values[variant][3] | 0x20,
                        0.0f, 255, 0.0f, -200.0f, 7320.0f, 0x202, 0);
    *(void**)(p + 0xe4) = object;
    fn_8015600C(object, 1.2f, 2.0f, 0.0f);

    *(void**)(p + 0x108) = fn_800F47C8(-1, 0x40007, 0x41, 4, 0.0f, 6,
                                    0.0f, 850.0f, 13800.0f, 0x1000202, 0);
    *(void**)(p + 0x10c) = fn_800F47C8(-1, 0x40007, 0x41, 4, 0.0f, 6,
                                    0.0f, 700.0f, 14500.0f, 0x1000202, 0);
    object = fn_800F47C8(-1, 0x40007, 0x42, 13, 0.0f, 255,
                         0.0f, -600.0f, 7691.0f, 0x202, 0);
    *(void**)(p + 0x118) = object;
    if (object) *(float*)(object + 0x194) = 0.15f;
    *(void**)(p + 0x11c) = fn_800F47C8(-1, 0x40007, 0x42, 14, 0.0f, 255,
                                    0.0f, 0.0f, 10375.0f, 0x202, 0);
    object = fn_800F47C8(-1, 0x40007, 0x42, 15, 0.0f, 255,
                         -21.0f, 600.0f, 13056.0f, 0x202, 0);
    *(void**)(p + 0x120) = object;
    if (object) *(float*)(object + 0x194) = -0.13f;
    p[0x90] = 1;
}

void fn_8015600C(void* actor, float x, float y, float z)
{
    if (actor) {
        *(float*)((unsigned char*)actor + 0xa4) = x;
        *(float*)((unsigned char*)actor + 0xa8) = y;
        *(float*)((unsigned char*)actor + 0xac) = z;
    }
}

extern void (*lbl_80241D08[4])(void* actor);

void fn_80156024(void* actor)
{
    short i;
    short count = 4;
    for (i = 0; i < count; i++) {
        lbl_80241D08[i](actor);
    }
}

void fn_8015607C(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_80156708(void*, void*, int);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B180(unsigned int, int);
    unsigned char* p = actor;
    unsigned char* first_a = *(unsigned char**)(*(unsigned char**)(p + 0xd8) + 0x808);
    unsigned char* first_b = *(unsigned char**)(*(unsigned char**)(p + 0xdc) + 0x808);
    unsigned char* second_a = *(unsigned char**)(*(unsigned char**)(p + 0xe0) + 0x808);
    unsigned char* second_b = *(unsigned char**)(*(unsigned char**)(p + 0xe4) + 0x808);
    unsigned char* object = *(unsigned char**)(p + 0x118);
    unsigned char* player = lbl_802C6280;
    struct EventBits { unsigned char padding[0xa90]; unsigned int flags[9]; };
    unsigned int bit;
    if (!(*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x20000000)) {
        fn_80156708(first_a, first_b, 2);
    } else if (*(int*)(p + 0xd4) >= 0) {
        *(unsigned int*)(p + 0xd4) |= 0x80000000u;
        fn_8009F3C4(-1, 0x6b707, 0x38, 0, 0.0f, 255,
            0.0f, -230.0f, 6190.0f, 0x202, 7, 0);
    }
    if (!(*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x10000000)) {
        fn_80156708(second_a, second_b, 3);
    } else if (!(*(unsigned int*)(p + 0xd4) & 0x40000000)) {
        *(unsigned int*)(p + 0xd4) |= 0x40000000u;
        fn_8009F3C4(-1, 0x6b707, 0x38, 0, 0.0f, 255,
            0.0f, -470.0f, 7080.0f, 0x202, 5, 0);
    }
    if (*(unsigned int*)(lbl_803381B0 + 0x144) & 0x40000000) {
        if (*(float*)(player + 0x18c) < *(float*)(object + 0x18c)) {
            object[0x91] = 1;
        }
        if (*(float*)(player + 0x18c) > *(float*)(object + 0x18c) + 50.0f) {
            object[0x91] = 4;
        }
        if (!(*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x20)) {
            if (*(signed char*)(lbl_803381B0 + 0xf1) <= 1) {
                *(void**)(p + 0x130) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 2,
                    0.0f, 0.0f, 8500.0f, 0x200002, 0, 0);
                *(void**)(p + 0x134) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 2,
                    0.0f, 230.0f, 9820.0f, 0x200002, 0, 0);
            } else {
                *(void**)(p + 0x130) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 2,
                    0.0f, 0.0f, 8500.0f, 0x200002, 1, 0);
                *(void**)(p + 0x134) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 2,
                    0.0f, 230.0f, 9820.0f, 0x200002, 1, 0);
            }
            *(unsigned int*)(lbl_803381B0 + 0xa90) |= 0x20;
        }
    }
    bit = object[0x95];
    if (((struct EventBits*)lbl_803381B0)->flags[bit >> 5] & (0x80000000u >> (bit & 31))) {
        fn_8018B180(3, 1);
    }
}

void fn_80156388(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B180(unsigned int mask, int enabled);
    unsigned char* p = actor;
    unsigned char* object = *(unsigned char**)(p + 0x11c);
    unsigned char* first = *(unsigned char**)(p + 0x130);
    unsigned char* second = *(unsigned char**)(p + 0x134);
    unsigned char* player = lbl_802C6280;
    struct EventBits {
        unsigned char padding[0xa90];
        unsigned int flags[9];
    };
    unsigned int bit;
    if (*(unsigned int*)(lbl_803381B0 + 0x144) & 0x20000000) {
        if (*(float*)(player + 0x18c) < *(float*)(object + 0x18c)) {
            object[0x91] = 1;
        }
        if (*(float*)(player + 0x18c) > *(float*)(object + 0x18c) + 50.0f) {
            object[0x91] = 4;
        }
        if (!(*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x10)) {
            if (*(signed char*)(lbl_803381B0 + 0xf1) <= 1) {
                *(void**)(p + 0x138) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 3,
                    0.0f, 485.0f, 11254.0f, 0x200002, 0, 0);
                *(void**)(p + 0x13c) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 3,
                    0.0f, 723.0f, 12182.0f, 0x200002, 0, 0);
            } else {
                *(void**)(p + 0x138) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 3,
                    0.0f, 485.0f, 11254.0f, 0x200002, 1, 0);
                *(void**)(p + 0x13c) = fn_8009F3C4(-1, 0x4b707, 0x42, 0, 0.0f, 3,
                    0.0f, 723.0f, 12182.0f, 0x200002, 1, 0);
            }
            *(unsigned int*)(lbl_803381B0 + 0xa90) |= 0x10;
        }
    }
    if (*(unsigned int*)(lbl_803381B0 + 0xc58) & 0x20000000) {
        if (first && first[0x94] == 0x42 && (*(unsigned int*)(first + 0x8c) & 1)) {
            *(unsigned int*)(first + 0x8c) |= 0x20000;
        }
        if (second && second[0x94] == 0x42 && (*(unsigned int*)(second + 0x8c) & 1)) {
            *(unsigned int*)(second + 0x8c) |= 0x20000;
        }
    }
    bit = object[0x95];
    if (((struct EventBits*)lbl_803381B0)->flags[bit >> 5] & (0x80000000u >> (bit & 31))) {
        fn_8018B180(7, 1);
    }
}

void fn_801565F4(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_8018B180(unsigned int mask, int enabled);
    unsigned char* object = *(unsigned char**)((unsigned char*)actor + 0x120);
    unsigned char* first = *(unsigned char**)((unsigned char*)actor + 0x138);
    unsigned char* second = *(unsigned char**)((unsigned char*)actor + 0x13c);
    unsigned char* player = lbl_802C6280;
    struct EventBits {
        unsigned char padding[0xa90];
        unsigned int flags[9];
    };
    unsigned int bit;
    if (*(unsigned int*)(lbl_803381B0 + 0x144) & 0x10000000) {
        if (*(float*)(player + 0x18c) < *(float*)(object + 0x18c)) {
            object[0x91] = 1;
        }
        if (*(float*)(player + 0x18c) > *(float*)(object + 0x18c) + 50.0f) {
            object[0x91] = 4;
        }
    }
    if (*(unsigned int*)(lbl_803381B0 + 0xc58) & 0x10000000) {
        if (first && first[0x94] == 0x42 && (*(unsigned int*)(first + 0x8c) & 1)) {
            *(unsigned int*)(first + 0x8c) |= 0x20000;
        }
        if (second && second[0x94] == 0x42 && (*(unsigned int*)(second + 0x8c) & 1)) {
            *(unsigned int*)(second + 0x8c) |= 0x20000;
        }
    }
    bit = object[0x95];
    if (((struct EventBits*)lbl_803381B0)->flags[bit >> 5] & (0x80000000u >> (bit & 31))) {
        fn_8018B180(0xf, 1);
    }
}

void fn_80156704(void* actor) {
}

int fn_80156708(void* actor, void* other, int bit)
{
    extern unsigned char* lbl_803381B0;
    extern void fn_800FE8C0(void*, int, int);
    extern int fn_80129E1C(void*, int, int);
    struct EventBits {
        unsigned char padding[0xa90];
        unsigned int flags[9];
    };
    unsigned char* a = actor;
    unsigned char* b = other;
    if ((*(unsigned int*)(a + 0xa14) & 0x40000000) &&
        (*(unsigned int*)(b + 0xa14) & 0x40000000)) {
        fn_800FE8C0(a, 1, 3);
        fn_800FE8C0(b, 1, 3);
        ((struct EventBits*)lbl_803381B0)->flags[bit >> 5] |= 0x80000000u >> (bit & 31);
        fn_80129E1C(a, 5, 0);
        return 1;
    }
    if ((*(unsigned int*)(a + 0xa14) & 0x20000000) ||
        (*(unsigned int*)(b + 0xa14) & 0x20000000)) {
        *(unsigned int*)(a + 0xa14) &= ~0x20000000u;
        fn_800FE8C0(a, 1, 2);
        fn_800FE8C0(b, 1, 2);
        fn_80129E1C(a, 4, 0);
        return -1;
    }
    return 0;
}

extern unsigned char* lbl_803381B0;
extern void (*lbl_80241D18[5])(void* actor);
extern void fn_80156B14(void* actor);

void fn_80156808(void* actor)
{
    short i;
    short count = 5;
    if (*(unsigned int*)(lbl_803381B0 + 0x120) & 0x4000) {
        for (i = 0; i < count; i++) {
            lbl_80241D18[i](actor);
        }
    }
    fn_80156B14(actor);
}

void fn_80156878(void* actor)
{
    extern void* fn_800F4A14(int kind, int subtype);
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern unsigned char lbl_802C6280[];
    unsigned char* object = fn_800F4A14(0x42, 0xf);
    unsigned char* player = lbl_802C6280;
    struct Context {
        unsigned char padding[0xa90];
        unsigned int flags[9];
    };
    struct Context* context;
    unsigned int bit;
    if (*(float*)(player + 0x18c) > *(float*)(object + 0x18c)) {
        object[0x91] = 1;
    }
    if (*(float*)(player + 0x18c) < *(float*)(object + 0x18c) - 50.0f) {
        object[0x91] = 4;
    }
    context = (struct Context*)lbl_803381B0;
    bit = object[0x95] + 5;
    if (context->flags[bit >> 5] & (0x80000000u >> (bit & 31))) {
        fn_8018B180(0x7f, 1);
    }
}

extern void *fn_800F4A14(int kind, int subtype);

extern unsigned char lbl_802C6280[];

extern float lbl_80209490[];

extern void fn_8018B180(unsigned int mask, int enabled);

void fn_8015691C(void *unused_actor)
{
    struct EnvironmentPosition { unsigned char pad[0x18c]; float position; };
    unsigned char *actor = fn_800F4A14(0x42, 0xe);
    unsigned int bit;
    struct FlagContext { unsigned char pad[0xa90]; unsigned int flags[9]; };
    if (((struct EnvironmentPosition *)lbl_802C6280)->position > *(float *)(actor + 0x18c))
        actor[0x91] = 1;
    if (((struct EnvironmentPosition *)lbl_802C6280)->position < *(float *)(actor + 0x18c) - lbl_80209490[0])
        actor[0x91] = 4;
    bit = actor[0x95] + 5;
    if (((struct FlagContext *)lbl_803381B0)->flags[bit >> 5] & (0x80000000u >> (bit & 31)))
        fn_8018B180(0xfe, 1);
}

extern void* fn_800F4A14(int kind, int subtype);
extern unsigned char lbl_802C6280[];
extern void fn_8018B180(unsigned int mask, int enabled);

void fn_801569C0(void)
{
    unsigned char* object = fn_800F4A14(0x42, 0xd);
    unsigned char* player = lbl_802C6280;
    struct EventBits {
        unsigned char padding[0xa90];
        unsigned int flags[9];
    };
    unsigned int bit;
    if (*(float*)(player + 0x18c) > *(float*)(object + 0x18c)) {
        object[0x91] = 1;
    }
    if (*(float*)(player + 0x18c) < *(float*)(object + 0x18c) - 50.0f) {
        object[0x91] = 4;
    }
    bit = object[0x95] + 5;
    if (((struct EventBits*)lbl_803381B0)->flags[bit >> 5] & (0x80000000u >> (bit & 31))) {
        fn_8018B180(0x1ff, 1);
    }
}

void fn_80156A64(void)
{
    unsigned char* object = fn_800F4A14(0x42, 0xc);
    unsigned char* player = lbl_802C6280;
    struct EventBits {
        unsigned char padding[0xa90];
        unsigned int flags[9];
    };
    unsigned int bit;
    if (object) {
        if (*(float*)(player + 0x18c) > *(float*)(object + 0x18c)) {
            object[0x91] = 1;
        }
        if (*(float*)(player + 0x18c) < *(float*)(object + 0x18c) - 50.0f) {
            object[0x91] = 4;
        }
        bit = object[0x95] + 5;
        if (((struct EventBits*)lbl_803381B0)->flags[bit >> 5] & (0x80000000u >> (bit & 31))) {
            fn_8018B180(0x3ff, 1);
        }
    }
}

void fn_80156B10(void) {
}

void fn_80156B14(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    struct ScanContext {
        unsigned char pad0[4];
        unsigned char* pool;
        unsigned char pad8[0x30];
        unsigned int count;
        unsigned char pad3c[0xa34];
        unsigned int flags;
    };
    unsigned char* p;
    struct ScanContext* context = (struct ScanContext*)lbl_803381B0;
    context->flags |= 0x200;
    for (p = ((struct ScanContext*)lbl_803381B0)->pool;
         p < ((struct ScanContext*)lbl_803381B0)->pool + ((struct ScanContext*)lbl_803381B0)->count * 0x1270;
         p += 0x1270) {
        if ((*(unsigned int*)(p + 0x8c) & 1) &&
            p[0x94] == 0x8d &&
            (*(unsigned int*)(p + 0xb7c) & 0x001e0000) &&
            p[0x90] == 1) {
            fn_800FE8C0(p, 3, 0);
        }
    }
}

void fn_80156BC0(void* actor)
{
    extern void* fn_8009F844(int id);
    extern int fn_8018F640(void*, int, int, int, int, float, float, float);
    extern double func_801B5398(double);
    extern void fn_800E9730(void*, float*, int, int);
    struct Vec3Words { unsigned int x, y, z; };
    unsigned char* p = actor;
    unsigned char* other = fn_8009F844(0x89);
    float delta[3];
    double y;

    fn_8018F640(actor, 4, 6, 2, 1,
                300.0f, 15150.0f, 3.1415927f);
    if (other && !(*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x08000000)) {
        switch (*(short*)(p + 0x1a0)) {
        case 0:
            *(struct Vec3Words*)(p + 0xb4) = *(struct Vec3Words*)(other + 0x184);
            *(float*)(p + 0xc4) = 0.0f;
            ++*(short*)(p + 0x1a0);
            break;
        case 1:
            y = *(float*)(other + 0x188);
            *(float*)(other + 0x188) = y + func_801B5398(
                *(float*)(p + 0xc4) * 3.1415927f / 180.0f);
            *(float*)(p + 0xc4) += 1.0f;
            if (*(float*)(p + 0xc4) >= 360.0f) {
                *(float*)(other + 0x188) = *(float*)(p + 0xb8);
                *(float*)(p + 0xc4) -= 360.0f;
            }
            delta[0] = *(float*)(other + 0x184) - *(float*)(other + 0x1b4);
            delta[1] = *(float*)(other + 0x188) - *(float*)(other + 0x1b8);
            delta[2] = *(float*)(other + 0x18c) - *(float*)(other + 0x1bc);
            fn_800E9730(*(void**)(other + 0x304), delta, 1, 1);
            break;
        }
    }
}

extern unsigned char* lbl_803381B0;
extern void fn_8019CF9C(void* actor);
extern void (*lbl_80241D2C[3])(void* actor);

void fn_80156D44(void* actor)
{
    if (*(unsigned int*)(lbl_803381B0 + 0x120) & 0x2000) {
        fn_8019CF9C(actor);
    } else {
        lbl_80241D2C[((unsigned char*)actor)[0x90]](actor);
    }
}

void fn_80156D94(void* actor)
{
    extern void fn_800050EC(int, int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(unsigned short sound);
    extern void fn_8018B2E8(int effect_id, int value);
    unsigned char* player = lbl_802C6280;
    *(float*)(player + 0x188) = 14000.0f;
    *(float*)(player + 0x18c) = 2100.0f;
    *(float*)(player + 0x194) = 0.0f;
    *(float*)(player + 0x2d4) = 0.0f;
    *(float*)(player + 0x7ec) = -20.0f;
    fn_800050EC(0, 2, 0);
    fn_800E28FC(0x14000000, 255, 0, 60, 0);
    fn_8012A478();
    if (fn_8012A4B0()) {
        fn_8012A368(25);
        fn_8018B2E8(0x425, 0x157);
        *(unsigned int*)(lbl_803381B0 + 0xa90) |= 0x40;
        ((unsigned char*)actor)[0x90] = 1;
    }
}

extern void fn_8018A990(int flag);

void fn_80156E5C(void* actor)
{
    unsigned char* state = lbl_803381B0;
    *(unsigned int*)(state + 0xa78) &= ~0x00100000u;
    *(unsigned int*)(state + 0x120) |= 0x2000u;
    *(unsigned int*)(state + 0xa90) &= ~0x40u;
    fn_8018A990(1);
    fn_8019CF9C(actor);
}

void fn_80156EBC(void* actor)
{
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80003568(void);
    extern const float lbl_802094C8[], lbl_802094CC[], lbl_802094D0[];
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* context = lbl_803381B0;
    *(unsigned int*)(context + 0xa78) |= 0x40000000;
    if (*(unsigned int*)(context + 0xaa4) & 0x01000000) {
        *(float*)(context + 0x1ba4) = 0.0f;
        *(float*)(context + 0x1ba8) = 0.0f;
        *(float*)(context + 0x1bac) = 0.0f;
        *(float*)(context + 0x1bb0) = 0.0f;
        *(float*)(context + 0x1bb4) = 0.0f;
        *(float*)(context + 0x1bb8) = 0.0f;
        *(float*)(context + 0x1bbc) = 0.0f;
        *(float*)(context + 0x1bc0) = 0.0f;
        *(float*)(context + 0x1bc4) = 0.0f;
    } else {
        *(float*)(context + 0x1ba8) = -200.0f;
        *(float*)(context + 0x1bb4) = -200.0f;
        *(float*)(context + 0x1bbc) = -0.4f;
        *(float*)(context + 0x1bc0) = 0.0f;
        *(float*)(context + 0x1bc4) = 0.0f;
    }
    switch (p[0x91]) {
    case 0:
        *(short*)(p + 0x9c) = 0;
        fn_800F93A4(player, 5, 20, 0, 0);
        p[0x91]++;
        break;
    case 1:
        if (++*(short*)(p + 0x9c) > 0x150) {
            *(unsigned int*)(lbl_803381B0 + 0xa90) &= ~0x40u;
            p[0x91]++;
        }
    case 2:
        if (*(unsigned int*)(lbl_803381B0 + 0xab0) & 0x00400000) {
            short i;
            unsigned int *src, *dst;
            *(unsigned int*)(lbl_803381B0 + 0xa78) &= ~0x40000000u;
            fn_8018B180(0x8000, 1);
            dst = (unsigned int*)(lbl_803381B0 + 0x148);
            src = (unsigned int*)(lbl_803381B0 + 0xaf0);
            for (i = 0; i < 1; i++) dst[i] = src[i];
            fn_80003568();
        } else break;
    case 3:
        p[0x90] = 2;
        break;
    }
}

extern void (*lbl_80241D38[])(void* actor);

void fn_80157058(void* actor)
{
    lbl_80241D38[((unsigned char*)actor)[0x90]](actor);
}

void fn_80157090(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

extern void fn_8018A220(int, int, int, float, float, float);

void fn_8015709C(void* actor)
{
    unsigned int flags = *(unsigned int*)(lbl_803381B0 + 0xa80);
    flags |= 0x0000c000u;
    flags |= 0x000f0000u;
    *(unsigned int*)(lbl_803381B0 + 0xa80) = flags;
    fn_8018A220(2, 2, 0, 0.0f, 0.0f, 0.0f);
    fn_8019CF9C(actor);
}

void fn_80157100(void* actor)
{
    extern void fn_8018A344(int, int);
    extern void fn_800D75D4(int group);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80188D90(void*);
    extern int fn_8018AC50(void*, void*, void*);
    extern void fn_801571F8(void*);
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    int state = p[0x91];
    switch (state) {
    case 0:
        if ((*(unsigned int*)(lbl_803381B0 + 0x120) & 0x4000) &&
            (*(unsigned int*)(lbl_803381B0 + 0xab0) & 0x00800000)) {
            fn_8018A344(1, 0);
            fn_800D75D4(13);
            fn_800F93A4(player, 0, 0, 1, 10);
            p[0x91]++;
        }
        break;
    case 1:
        fn_80188D90(actor);
        break;
    case 2:
        if (fn_8018AC50(actor, 0, 0)) {
            unsigned int flags = *(unsigned int*)(lbl_803381B0 + 0xa80);
            flags |= 0xc000;
            flags |= 0xf0000;
            *(unsigned int*)(lbl_803381B0 + 0xa80) = flags;
            p[0x90] = 2;
        } else {
            fn_801571F8(actor);
        }
        break;
    }
}

void fn_801571F8(void* actor)
{
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern float fn_800E9358(void*, void*, float, float);
    extern const float lbl_802094D8[], lbl_802094DC[], lbl_802094E0[];
    extern const float lbl_802094E4[], lbl_802094E8[], lbl_802094EC[];
    extern const float lbl_802094F0[], lbl_802094F4[];
    extern const float lbl_802094F8[], lbl_802094FC[], lbl_80209500[];
    extern const float lbl_80209504[], lbl_80209508[], lbl_8020950C[];
    extern const float lbl_80209510[], lbl_80209514[], lbl_80209518[], lbl_8020951C[];
    struct Position { float x, y, z; };
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* context;
    switch (p[0x92]) {
    case 0:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_802094D8[0], lbl_802094DC[0], lbl_802094E0[0],
                    lbl_802094E4[0], lbl_802094E8[0], lbl_802094EC[0]);
        *(struct Position*)(p + 0xb4) = *(struct Position*)(player + 0x184);
        *(float*)(p + 0xb4) += lbl_802094F0[0];
        *(unsigned int*)(player + 0x7a8) &= ~1u;
        fn_800F93A4(player, 2, 0, 1, 10);
        p[0x92]++;
        break;
    case 1:
        if (*(float*)(player + 0x184) > lbl_802094F4[0]) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_802094F8[0], lbl_802094FC[0], lbl_80209500[0],
                        lbl_80209504[0], lbl_80209508[0], lbl_8020950C[0]);
            context = lbl_803381B0;
            *(float*)(context + 0x1bfc) = lbl_80209510[0];
            *(float*)(context + 0x1c00) = lbl_80209510[0];
            *(unsigned int*)(context + 0xa78) |= 0x08000000;
        }
        if (*(float*)(player + 0x184) > lbl_80209514[0]) {
            *(int*)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 60, 0);
            p[0x92]++;
        }
        /* fall through */
    case 2:
        *(float*)(player + 0x194) += fn_800E9358(player + 0x184, p + 0xb4,
                                               *(float*)(player + 0x194), lbl_80209518[0]);
        *(float*)(player + 0x184) += lbl_8020951C[0];
        if (fn_800E2A20(*(int*)(p + 0x198))) {
            p[0x90] = 2;
        }
        break;
    }
}

void fn_80157400(void* actor)
{
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_80157664(void*);
    extern void fn_801578C0(void*);
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* object;
    unsigned char* context;
    switch (p[0x90]) {
    case 0:
        object = fn_800F47C8(-1, 0x40007, 0x42, 12, 0.0f, 255,
                            20.0f, 0.0f, 4990.0f, 0x202, 0);
        *(void**)(p + 0x114) = object;
        if (object) {
            *(float*)(object + 0x194) = -0.02f;
        }
        object = fn_8009F3C4(-1, 0x3016b707, 0x37, 0, 0.0f, 255,
                            0.0f, -25.0f, 4600.0f, 0x202, 255, 0);
        context = lbl_803381B0;
        *(void**)(p + 0x124) = object;
        if (*(int*)(context + 0xaf0) < 0) {
            *(unsigned int*)(context + 0x144) |= 0x80000000u;
        }
        if (*(int*)(lbl_803381B0 + 0x144) < 0) {
            object = fn_8009F3C4(-1, 0x2006b707, 0xb7, 0, 0.0f, 255,
                            0.0f, 350.0f, 4600.0f, 0x202, 255, 0);
            *(void**)(p + 0x128) = object;
            if (object) {
                *(float*)(object + 0x9fc) = 350.0f;
                *(unsigned int*)(object + 0xa14) |= 0x20000000u;
                *(float*)(object + 0x9f0) = 1000.0f;
            }
        } else {
            object = fn_8009F3C4(-1, 0x2006b707, 0xb7, 0, 0.0f, 255,
                            0.0f, 300.0f, 1850.0f, 0x202, 255, 0);
            *(void**)(p + 0x128) = object;
            if (object) {
                *(float*)(object + 0x9fc) = 350.0f;
                *(unsigned int*)(object + 0xa14) |= 0x20000000u;
                *(float*)(object + 0x9f0) = 1000.0f;
            }
        }
        if (*(int*)(lbl_803381B0 + 0x144) < 0) {
            fn_8019CF9C(actor);
        } else {
            p[0x90]++;
        }
        break;
    case 1:
        fn_80157664(actor);
        fn_801578C0(actor);
        break;
    case 2:
        if (*(unsigned int*)(lbl_803381B0 + 0x120) & 0x4000) {
            fn_8019CF9C(actor);
        } else {
            object = *(unsigned char**)(p + 0x114);
            if (*(float*)(player + 0x68) < *(float*)(object + 0x68)) {
                fn_80157664(actor);
            } else {
                object[0x91] = 4;
            }
        }
        break;
    }
}

void fn_80157664(void* actor)
{
    extern void* memset_like();
    extern void* fn_800E99CC(void*, void*, int);
    extern void fn_800E9730(void*, float*, int, int);
    extern void* fn_8009F844(int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_80209548[], lbl_8020954C[], lbl_80209550[];
    extern const float lbl_80209554[], lbl_80209558[], lbl_8020955C[];
    unsigned char* p = actor;
    unsigned char* other = *(unsigned char**)(p + 0x128);
    unsigned char* object = *(unsigned char**)(p + 0x124);
    unsigned char* linked;
    unsigned char* trigger = *(unsigned char**)(p + 0x114);
    unsigned char* player = lbl_802C6280;
    float step = *(float*)(lbl_803381B0 + 0x52484);
    float delta[3];
    int riding;
    memset_like(delta, 0, 12);
    riding = 0;
    linked = *(unsigned char**)(p + 0x12c);
    if ((*(unsigned int*)(other + 0x174) & 0x100000) &&
        fn_800E99CC(*(void**)(object + 0x304), other, 0)) {
        riding = 2;
    }
    if ((*(unsigned int*)(player + 0x174) & 0x100000) &&
        fn_800E99CC(*(void**)(object + 0x304), player, 0)) {
        riding = 1;
    }
    if (riding) {
        *(float*)(object + 0x188) -= step * lbl_80209548[0];
        delta[1] = step * lbl_8020954C[0];
        fn_800E9730(*(void**)(object + 0x304), delta, 0, 0);
    } else {
        *(float*)(object + 0x188) += step * lbl_80209548[0];
        delta[1] = step * lbl_80209548[0];
        fn_800E9730(*(void**)(object + 0x304), delta, 0, 0);
    }
    if (*(float*)(object + 0x188) < lbl_80209550[0] ||
        (*(float*)(object + 0x188) < lbl_80209554[0] && riding == 2)) {
        if (riding == 2 && linked) {
            *(unsigned int*)(*(unsigned char**)(linked + 0x304)) &= ~0x04000000u;
        }
        if (*(float*)(object + 0x188) < lbl_80209550[0]) {
            *(float*)(object + 0x188) = lbl_80209550[0];
        }
        delta[1] = lbl_80209558[0];
        trigger[0x91] = 3;
    } else {
        trigger[0x91] = 4;
    }
    if (*(float*)(object + 0x188) > lbl_8020955C[0]) {
        if (linked) {
            *(unsigned int*)(*(unsigned char**)(linked + 0x304)) |= 0x04000000u;
        }
        delta[1] = lbl_80209558[0];
        *(float*)(object + 0x188) = lbl_8020955C[0];
    }
    if ((*(unsigned int*)(lbl_803381B0 + 0xa8c) & 0x2000) &&
        !(*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x08000000)) {
        if (*(float*)(other + 0x18c) < *(float*)(object + 0x18c)) {
            *(unsigned int*)(other + 0xa14) |= 0x08000000u;
        } else {
            unsigned char* released;
            *(unsigned int*)(other + 0xa14) &= ~0x08000000u;
            *(float*)(other + 0x9ec) = *(float*)(object + 0x18c);
            released = fn_8009F844(0xb1);
            if (released) fn_800FE8C0(released, 3, 0);
        }
    }
}

void fn_801578C0(void* actor)
{
    /* Preserve the original 44-byte spawn records as copied words. */
    struct SpawnTable { unsigned int words[33]; };
    struct LastSpawnTable { unsigned int words[22]; };
    struct Condition { unsigned int words[3]; };
    struct Event { int count; void* data; };
    struct Position { float x, y, z; };
    extern const struct SpawnTable lbl_80209560[], lbl_802095F0[], lbl_80209680[], lbl_80209710[];
    extern const struct LastSpawnTable lbl_802097A0[];
    extern const struct Condition lbl_802095E4[], lbl_80209674[], lbl_80209704[], lbl_80209794[], lbl_802097F8[];
    extern const float lbl_80209808[], lbl_8020980C[], lbl_80209810[];
    extern const float lbl_80209814[], lbl_80209818[], lbl_8020981C[], lbl_80209820[];
    extern const float lbl_80209824[], lbl_80209828[], lbl_8020982C[], lbl_80209830[];
    extern const float lbl_80209834[], lbl_80209838[], lbl_8020983C[];
    extern void fn_8018D1FC(void*, int, void*, void*, int);
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void* fn_8009F844(int);
    extern int fn_8009F7C4(int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800FE8C0(void*, int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8018A744(void*, int);
    extern void fn_800D75D4(int);
    struct SpawnTable spawns1 = lbl_80209560[0];
    struct Event event1 = {3, &spawns1};
    struct Condition condition1 = lbl_802095E4[0];
    struct SpawnTable spawns2 = lbl_802095F0[0];
    struct Event event2 = {3, &spawns2};
    struct Condition condition2 = lbl_80209674[0];
    struct SpawnTable spawns3 = lbl_80209680[0];
    struct Event event3 = {3, &spawns3};
    struct Condition condition3 = lbl_80209704[0];
    struct SpawnTable spawns4 = lbl_80209710[0];
    struct Event event4 = {3, &spawns4};
    struct Condition condition4 = lbl_80209794[0];
    struct LastSpawnTable spawns5 = lbl_802097A0[0];
    struct Event event5 = {2, &spawns5};
    struct Condition condition5 = lbl_802097F8[0];
    unsigned char* p = actor;
    unsigned char* other = *(unsigned char**)(p + 0x128);
    unsigned char* trigger = *(unsigned char**)(p + 0x114);
    unsigned char* object = *(unsigned char**)(p + 0x124);
    unsigned char* player = lbl_802C6280;
    /* This context is live only between calls; r11 preserves the original schedule. */
    register unsigned char* context asm("r11");
    unsigned char* spawned;
    switch (p[0x92]) {
    case 0:
        *(void**)(p + 0x12c) = fn_800F47C8(-1, 0x40003, 0x5a, 0, 0.0f, 255,
            0.0f, lbl_80209808[0], *(float*)(trigger + 0x18c), 0x202, 0);
        p[0x92]++;
        break;
    case 1:
        fn_8018D1FC(actor, 1, &condition1, &event1, 0);
        if (*(short*)(p + 0x1a0) > 3 && !(other = fn_8009F844(0xc3))) {
            *(int*)(p + 0xd4) = 0;
            *(float*)(p + 0xa4) = 0.0f;
            p[0x92]++;
        }
        break;
    case 2:
        fn_8018D1FC(actor, 1, &condition2, &event2, 0);
        if (*(short*)(p + 0x1a2) > 3 && !(other = fn_8009F844(0xc3))) {
            *(int*)(p + 0xd4) = 0;
            *(float*)(p + 0xa4) = 0.0f;
            p[0x92]++;
        }
        break;
    case 3:
        fn_8018D1FC(actor, 1, &condition3, &event3, 0);
        if (*(short*)(p + 0x1a6) > 1 && !(other = fn_8009F844(0xc))) {
            *(int*)(p + 0xd4) = 0;
            *(float*)(p + 0xa4) = 0.0f;
            p[0x92]++;
        }
        break;
    case 4:
        if ((signed char)lbl_803381B0[0xf1] > 1) {
            fn_8018D1FC(actor, 1, &condition4, &event4, 0);
            if (*(short*)(p + 0x1a8) > 2 && !(other = fn_8009F844(0xf))) {
                *(int*)(p + 0xd4) = 0;
                *(float*)(p + 0xa4) = 0.0f;
                p[0x92]++;
            }
        } else p[0x92]++;
        break;
    case 5:
        fn_8018D1FC(actor, 1, &condition5, &event5, 0);
        if (*(int*)(p + 0xd4) && !fn_8009F844(0x4c)) p[0x92]++;
        break;
    case 6:
        switch (*(unsigned int*)(p + 0x1c0)) {
        case 0:
            if (fn_8009F7C4(0x4c)) {
                *(float*)(p + 0xa4) = 0.0f;
                ++*(unsigned int*)(p + 0x1c0);
            }
            break;
        case 1:
            *(float*)(p + 0xa4) += lbl_8020980C[0];
            if (*(float*)(p + 0xa4) > lbl_80209810[0]) {
                fn_8012A478();
                ++*(unsigned int*)(p + 0x1c0);
            }
            break;
        case 2:
            if (fn_8012A4B0()) {
                fn_8018A344(3, 3);
                fn_8009FEC0(0xb1, 3, 6);
                fn_8009FEC0(0x38, 4, 6);
                fn_8009FEC0(0x39, 4, 6);
                context = lbl_803381B0;
                *(unsigned int*)(context + 0xa70) |= 8;
                *(unsigned int*)(context + 0xa80) |= 0xc0000;
                spawned = fn_8009F3C4(0, 0x2006b707, 0xb1, 0, 0.0f, 0,
                    0.0f, lbl_80209814[0], lbl_80209818[0], 0x1202, 255, 0);
                if (spawned) fn_800FE8C0(spawned, 6, 0);
                fn_800050EC(0, 0, 0);
                fn_80004FF8(lbl_8020981C[0], lbl_80209820[0], lbl_80209824[0],
                    lbl_80209828[0], lbl_8020982C[0], lbl_80209830[0]);
                context = lbl_803381B0;
                *(float*)(p + 0xa4) = 0.0f;
                ++*(unsigned int*)(p + 0x1c0);
                *(unsigned int*)(context + 0xa90) |= 0x200;
            }
            break;
        case 3:
            other = fn_8009F844(0xb1);
            if (other) {
                *(struct Position*)(lbl_803381B0 + 0x1af4) = *(struct Position*)(other + 0x60);
                *(float*)(lbl_803381B0 + 0x1af8) += lbl_80209834[0];
                if (!other[0x7e7]) {
                    *(float*)(p + 0xa4) += lbl_8020980C[0];
                    if (*(float*)(p + 0xa4) > lbl_80209838[0]) {
                        fn_800FE8C0(other, 1, 0);
                        *(unsigned int*)(lbl_803381B0 + 0xa80) &= ~0x80000u;
                        fn_8018A744(actor, 0);
                        p[0x92]++;
                        *(unsigned int*)(lbl_803381B0 + 0xa90) &= ~0x200u;
                    }
                }
            }
            break;
        }
        break;
    case 7:
        if (*(float*)(player + 0x18c) > *(float*)(trigger + 0x18c) + lbl_8020983C[0]) {
            *(unsigned int*)(other + 0xa14) &= ~0x08000000u;
            *(float*)(other + 0x9ec) = *(float*)(object + 0x18c);
            fn_8018B180(1, 1);
            fn_800D75D4(0xd);
            p[0x90]++;
        }
        break;
    }
}

void fn_801580BC(void* actor)
{
    struct SpawnPositions { float value[3]; };
    extern const struct SpawnPositions lbl_80209840[];
    extern const float lbl_8020984C[], lbl_80209850[], lbl_80209854[];
    extern const float lbl_80209858[], lbl_8020985C[], lbl_80209860[];
    extern const float lbl_80209864[], lbl_80209868[], lbl_8020986C[];
    extern const float lbl_80209870[], lbl_80209874[];
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B6EC(void*, int);
    extern void fn_800FE8C0(void*, int, int);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void*, int, int);
    extern void fn_8018A744(void*, int);
    unsigned char* p = actor;
    unsigned char* object;
    short i;
    struct SpawnPositions positions = lbl_80209840[0];
    switch (p[0x90]) {
    case 0:
        if ((*(unsigned int*)(lbl_803381B0 + 0x144) & 0x08000000) &&
            (*(unsigned int*)(lbl_803381B0 + 0xab0) & 0x08000000)) {
            fn_8018A344(3, 0);
            p[0x90]++;
        }
        break;
    case 1:
        switch (p[0x92]) {
        case 0:
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020984C[0], lbl_80209850[0], lbl_80209854[0],
                        lbl_80209858[0], lbl_8020985C[0], lbl_80209860[0]);
            *(float*)(p + 0xa4) += lbl_80209864[0];
            if (*(float*)(p + 0xa4) > lbl_80209868[0]) p[0x92]++;
            break;
        case 1:
            object = fn_8009F3C4(-1, 0x6b707, 8, 0, lbl_8020986C[0], 6,
                                lbl_80209870[0], lbl_80209874[0], positions.value[0], 0x100211, 0, 0);
            *(void**)(p + 0xd8) = object;
            if (object) {
                fn_8018B6EC(object, 0);
                p[0x92]++;
            }
            /* fall through */
        case 2:
            object = *(unsigned char**)(p + 0xd8);
            if (!fn_8012A0C4(0, 0x3a)) fn_80129D10(0, 0x3a);
            if (!(*(unsigned int*)(object + 0x790) & 0x10)) {
                *(float*)(object + 0x194) = lbl_80209870[0];
                fn_800FE8C0(object, 6, 0);
                fn_800E348C(object, 8, 0, 1, 5);
                fn_80129D10(0, 0x5a);
                p[0x92]++;
            }
            break;
        case 3:
            object = fn_8009F3C4(-1, 0x6b707, 8, 0, lbl_8020986C[0], 6,
                                lbl_80209870[0], lbl_80209874[0], positions.value[1], 0x100211, 0, 0);
            *(void**)(p + 0xdc) = object;
            if (object) {
                fn_8018B6EC(object, 0);
                p[0x92]++;
            }
            break;
        case 4:
            object = *(unsigned char**)(p + 0xdc);
            if (!fn_8012A0C4(0, 0x3a)) fn_80129D10(0, 0x3a);
            if (!(*(unsigned int*)(object + 0x790) & 0x10)) {
                *(float*)(object + 0x194) = lbl_80209870[0];
                fn_800FE8C0(object, 6, 0);
                fn_800E348C(object, 8, 0, 1, 5);
                fn_80129D10(0, 0x5a);
                p[0x92]++;
            }
            break;
        case 5:
            object = fn_8009F3C4(-1, 0x6b707, 8, 0, lbl_8020986C[0], 6,
                                lbl_80209870[0], lbl_80209874[0], positions.value[2], 0x100211, 0, 0);
            *(void**)(p + 0xe0) = object;
            if (object) {
                fn_8018B6EC(object, 0);
                p[0x92]++;
            }
            break;
        case 6:
            object = *(unsigned char**)(p + 0xe0);
            if (!fn_8012A0C4(0, 0x3a)) fn_80129D10(0, 0x3a);
            if (!(*(unsigned int*)(object + 0x790) & 0x10)) {
                *(float*)(object + 0x194) = lbl_80209870[0];
                fn_800FE8C0(object, 6, 0);
                fn_800E348C(object, 8, 0, 1, 5);
                *(float*)(p + 0xa4) = lbl_80209870[0];
                fn_80129D10(0, 0x5a);
                fn_80129E1C(object, 0x19, 0);
                p[0x92]++;
            }
            break;
        case 7:
            *(float*)(p + 0xa4) += lbl_80209864[0];
            if (*(float*)(p + 0xa4) > lbl_80209868[0]) p[0x90]++;
            break;
        }
        break;
    case 2: {
        unsigned char** objects;
        i = 0;
        objects = (unsigned char**)(p + 0xd8);
        do {
            object = objects[i];
            if (object) fn_800FE8C0(object, 1, 1);
            i++;
        } while (i < 3);
        fn_8018A744(actor, 0);
        fn_8019CF9C(actor);
        break;
    }
    }
}

void fn_80158554(void* actor)
{
    /* Six alternating delays followed by the -1 terminator. */
    struct Timing { short value[7]; };
    struct Vector { float x, y, z; };
    extern const struct Timing lbl_80209878[];
    extern const float lbl_80209888[], lbl_8020988C[], lbl_80209890[], lbl_80209894[], lbl_80209898[];
    extern const float lbl_8020989C[], lbl_802098A0[], lbl_802098A4[], lbl_802098A8[], lbl_802098AC[];
    extern const float lbl_802098B0[], lbl_802098B4[], lbl_802098B8[], lbl_802098BC[], lbl_802098C0[], lbl_802098C4[], lbl_802098C8[];
    extern void* memset_like();
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void* fn_8009F844(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern void* fn_800C513C(int, int, float*);
    extern float fn_800E9124(float*, float*);
    extern void fn_800F89C4(float*, void*);
    extern void fn_801C8A50(float*, float*, float*);
    extern void fn_8018A744(void*, int);
    unsigned char* p = actor;
    unsigned char* object = *(unsigned char**)(p + 0xd8);
    unsigned char* other = *(unsigned char**)(p + 0xdc);
    unsigned char* effect;
    unsigned char* context;
    struct Vector position;
    struct Vector rotation;
    struct Timing timing;
    float matrix[12];
    struct Vector temporary;

    memset_like(&rotation, 0, 12);
    context = lbl_803381B0;
    timing = lbl_80209878[0];
    if (*(unsigned int*)(context + 0x144) & 0xfc000000u) {
        fn_8019CF9C(actor);
        return;
    }
    switch (p[0x91]) {
    case 0:
        if (!(*(unsigned int*)(context + 0xa90) & 0x200) &&
            (*(unsigned int*)(context + 0xa8c) & 0x2000)) {
            fn_8012A478();
            *(void**)(p + 0xd8) = fn_8009F844(0xb1);
            p[0x91]++;
        }
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(0x16);
            fn_8018A344(3, 3);
            fn_8009FEC0(0xb7, 3, 6);
            fn_8009FEC0(0xb1, 3, 6);
            fn_8009FEC0(0x37, 3, 6);
            fn_8009FEC0(0x42, 4, 6);
            fn_8009FEC0(0xbc, 4, 6);
            fn_8009FEC0(0x38, 4, 6);
            fn_8009FEC0(0x39, 4, 6);
            *(unsigned int*)(lbl_803381B0+0xa70) |= 8;
            other = fn_8009F844(0xb7);
            if (other) {
                *(float*)(object + 0x9e4) = lbl_80209888[0];
                *(float*)(object + 0xa00) = lbl_80209888[0];
                *(float*)(other + 0x1b8) = lbl_80209888[0];
                *(float*)(other + 0x188) = lbl_80209888[0];
            }
            *(unsigned int*)(object + 0x8c) &= ~2u;
            p[0x91]++;
        }
        break;
    case 2:
        *(unsigned int*)(context + 0xa80) |= 0xc0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(*(float*)(object + 0x19c), *(float*)(object + 0x1a0)+lbl_8020988C[0],
            *(float*)(object + 0x1a4), lbl_80209890[0], lbl_80209894[0], lbl_80209898[0]);
        p[0x91]++;
        break;
    case 3:
        ++*(short*)(p + 0x9c);
        ++*(short*)(p + 0x9e);
        if (*(short*)(p + 0x9c) > 30) {
            position.x = lbl_8020989C[0];
            position.y = lbl_802098A0[0];
            position.z = lbl_802098A4[0];
            fn_800067D0(*(signed char*)(object + 0x794), *(unsigned int*)(object + 0x8c) & 0x80000u,
                object + 0x60, object + 0x6c, &position, &position, 0, 0);
            effect = fn_800C513C(0x342, 1, (float*)&position);
            if (effect) {
                other = fn_8009F844(0xb7);
                if (other) {
                    *(unsigned int*)(other + 0xa14) &= ~0x08000000u;
                    *(void**)(p + 0xdc) = other;
                    rotation.x = fn_800E9124((float*)(effect + 0x27c), (float*)(other + 0x19c))-lbl_802098AC[0];
                    position.x = lbl_8020989C[0];
                    position.y = lbl_8020989C[0];
                    position.z = lbl_802098A8[0];
                    temporary = rotation;
                    fn_800F89C4(matrix, &temporary);
                    fn_801C8A50(matrix, (float*)&position, (float*)&position);
                    *(float*)(effect + 0x58) += position.x;
                    *(float*)(effect + 0x5c) += position.y;
                    *(float*)(effect + 0x60) += position.z;
                }
                *(void**)(p + 0x158) = effect;
            }
            *(short*)(p + 0x9c) = 0;
        }
        if (*(short*)(p + 0x9e) > 90) p[0x91]++;
        break;
    case 4: {
        unsigned char* state;
        *(unsigned int*)(other + 0xa14) &= ~0x08000000u;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_802098B0[0], lbl_802098B4[0], lbl_802098B8[0], lbl_802098BC[0], lbl_802098C0[0], lbl_802098C4[0]);
        /* Refresh after the camera calls; keep this lifetime separate. */
        state = lbl_803381B0;
        *(unsigned int*)(state + 0xa78) |= 0x08000000;
        *(float*)(state + 0x1bfc) = lbl_802098C8[0];
        *(float*)(state + 0x1c00) = lbl_802098C8[0];
        *(float*)(other + 0x9e4) = lbl_80209888[0];
        *(unsigned int*)(state + 0xa98) |= 0x80;
        *(short*)(p + 0x9e) = 0;
        p[0x91]++;
        break;
    }
    case 5:
        if (++*(short*)(p + 0x9e) > 40) {
            *(unsigned int*)(context + 0xa98) &= ~0x80u;
            *(short*)(p + 0x9c) = 0;
            *(short*)(p + 0x9e) = 0;
            p[0x91]++;
        }
        break;
    case 6:
        if (++*(short*)(p + 0x9c) > timing.value[*(short*)(p + 0x9e)]) {
            *(short*)(p + 0x9c) = 0;
            *(unsigned int*)(other + 0xa14) ^= 0x08000000;
            ++*(short*)(p + 0x9e);
            if (timing.value[*(short*)(p + 0x9e)] == -1) {
                *(unsigned int*)(other + 0xa14) |= 0x08000000;
                p[0x91]++;
            }
        }
        break;
    case 7:
        if (++*(short*)(p + 0x9c) > 60) p[0x91]++;
        break;
    case 8:
        *(unsigned int*)(object + 0x8c) |= 2;
        *(unsigned int*)(context + 0xa80) &= ~0x80000u;
        fn_8018A744(actor, 0);
        fn_8019CF9C(actor);
        break;
    }
}

void fn_80158A90(void* actor) {
}

extern void (*lbl_80243470[])(void* actor);

void fn_80158A94(void* actor)
{
    lbl_80243470[((unsigned char*)actor)[0x90]](actor);
}

void fn_80158ACC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

extern unsigned char lbl_80242B6C[], lbl_80242AAC[], lbl_80243350[], lbl_80243290[];

extern void fn_80158B80(void* actor);

extern void fn_8018D1FC(void* actor, int count, void* conditions, void* events, int flag);

void fn_80158AD8(void* actor)
{
    unsigned char* p = actor;
    switch (p[0x91]) {
    case 0:
        if (*(unsigned int*)(lbl_803381B0 + 0x120) & 0x4000) {
            fn_80158B80(actor);
            p[0x91] = 1;
        } else {
            fn_8018D1FC(actor, 0x18, lbl_80242B6C, lbl_80242AAC, 0);
        }
        break;
    case 1:
        fn_8018D1FC(actor, 0x18, lbl_80243350, lbl_80243290, 0);
        break;
    }
}

typedef struct EnvironmentResetActor {
    unsigned char pad00[0x9c];
    short angle0, angle1, angle2, angle3;
    float x, y, z;
    float value;
    unsigned char padB4[0x20];
    int state;
    unsigned char padD8[0xc4];
    unsigned char flag;
    unsigned char pad19D[3];
    short entries[16];
} EnvironmentResetActor;

void fn_80158B80(void* actor)
{
    EnvironmentResetActor* p = actor;
    short i;
    p->angle0 = 0;
    p->angle1 = 0;
    p->angle2 = 0;
    p->angle3 = 0;
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 0.0f;
    p->flag = 0;
    p->value = 0.0f;
    p->state = 0;
    for (i = 0; i < 16; i++) {
        p->entries[i] = 0;
    }
}

extern void (*lbl_802437A4[])(void* actor);

void fn_80158BE0(void* actor)
{
    lbl_802437A4[((unsigned char*)actor)[0x90]](actor);
}

void fn_80158C18(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

extern unsigned char lbl_80243798[];
extern unsigned char lbl_80243790[];
extern void fn_8018D1FC(void* actor, int count, void* conditions, void* events, int flag);

void fn_80158C24(void* actor)
{
    fn_8018D1FC(actor, 1, lbl_80243798, lbl_80243790, 1);
}

extern void (*lbl_802437AC[3])(void* actor);

void fn_80158C5C(void* actor)
{
    lbl_802437AC[((unsigned char*)actor)[0x90]](actor);
}

void fn_80158C94(void* actor)
{
    extern void* fn_800F47C8(int,int,int,int,float,int,float,float,float,int,int);
    extern void fn_80194208(void*,float,float);
    extern void fn_8018A344(int,int);
    extern void fn_800050EC(int,int,int);
    extern void fn_80004FF8(float,float,float,float,float,float);
    extern int fn_800F93A4(unsigned char*,unsigned int,unsigned int,int,unsigned int);
    extern const float lbl_802098D0[],lbl_802098D4[],lbl_802098D8[],lbl_802098DC[],lbl_802098E0[],lbl_802098E4[],lbl_802098E8[],lbl_802098EC[],lbl_802098F0[],lbl_802098F4[],lbl_802098F8[],lbl_802098FC[],lbl_80209900[],lbl_80209904[],lbl_80209908[],lbl_8020990C[];
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* first;
    unsigned char* second;
    unsigned char* context;
    first = fn_800F47C8(-1,0x40040007,0x38,0,0.14f,255,155.0f,200.0f,4350.0f,0x202,0);
    *(void**)(p+0xd8)=first;
    second = fn_800F47C8(-1,0x40040007,0x39,0,0.14f,255,-45.0f,200.0f,4377.0f,0x202,0);
    context=lbl_803381B0;
    *(void**)(p+0xdc)=second;
    if (*(unsigned int*)(context+0x124)&0x02000000) {
        fn_8019CF9C(actor);
    } else {
        fn_80194208(first,-200.0f,*(float*)(first+0x194)-1.5707964f);
        fn_80194208(second,-200.0f,*(float*)(first+0x194)+1.5707964f);
        fn_8018A344(1,0);
        fn_800050EC(0,0,0);
        fn_80004FF8(563.0f,200.0f,2369.0f,0.15f,4.45f,560.0f);
        fn_800F93A4(player,2,0,1,0);
        *(unsigned int*)(player+0x8c)&=~0x1000u;
        *(float*)(player+0x18c)=4700.0f;
        *(float*)(player+0x194)=3.1415927f;
        *(float*)(p+0xa8)=6.6666665f;
        p[0x90]=1;
    }
}

extern unsigned char lbl_802C6280[];
extern void fn_8018A744(void* actor, int flag);

void fn_80158E48(void* actor)
{
    unsigned char* player = lbl_802C6280;
    *(unsigned int*)(player + 0x8c) |= 0x1000;
    fn_8018A744(actor, 1);
    *(unsigned int*)(lbl_803381B0 + 0x124) |= 0x02000000;
    fn_8019CF9C(actor);
}

void fn_80158EA4(void* actor)
{
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80194208(void*, float, float);
    extern const float lbl_80209910[], lbl_80209914[], lbl_80209918[], lbl_8020991C[];
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* first = *(unsigned char**)(p + 0xd8);
    unsigned char* second = *(unsigned char**)(p + 0xdc);

    switch (p[0x91]) {
    case 0:
        if (++*(short*)(p + 0x9c) > 20) {
            *(float*)(player + 0x18c) -= lbl_80209910[0];
            if (*(float*)(player + 0x18c) < lbl_80209914[0]) {
                fn_800F93A4(player, 0, 0, 1, 4);
                p[0x91]++;
            }
        }
    case 1:
        if (*(float*)(player + 0x18c) < lbl_80209918[0]) {
            switch (p[0x92]) {
            case 0:
                fn_80129D10(1, 12);
                p[0x92]++;
            case 1:
                fn_80194208(first, *(float*)(p + 0xa8), *(float*)(first + 0x194) - lbl_8020991C[0]);
                fn_80194208(second, *(float*)(p + 0xa8), *(float*)(first + 0x194) + lbl_8020991C[0]);
                if (++*(short*)(p + 0x9e) > 29) {
                    fn_80129D10(1, 8);
                    *(short*)(p + 0x9e) = 0;
                    p[0x91]++;
                }
                break;
            }
        }
        break;
    case 2:
        if (++*(short*)(p + 0x9e) > 19) {
            p[0x90]++;
        }
        break;
    }
}

extern void (*lbl_802437B8[])(void* actor);

void fn_80159040(void* actor)
{
    lbl_802437B8[((unsigned char*)actor)[0x90]](actor);
}

void fn_80159078(void* actor)
{
    typedef struct { unsigned int x, y, z; } Position;
    extern const Position lbl_80209920;
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void*, void*, int);
    Position position = lbl_80209920;
    unsigned char* p = actor;
    unsigned char* camera = *(unsigned char**)(lbl_803381B0 + 0x1ddc);
    unsigned char *first, *second, *third, *parent;
    *(Position*)(camera + 4) = position;
    first = fn_800F47C8(-1, 0x47, 0x36, 0, 0.0f, 255,
        1200.0f, 0.0f, -100.0f, 0x202, 0);
    second = fn_800F47C8(-1, 0x47, 0x9c, 0, 0.0f, 255,
        0.0f, 0.0f, 0.0f, 0x202, 0);
    third = fn_800F47C8(-1, 0x47, 0x9d, 0, 0.0f, 255,
        -100.0f, 0.0f, 1200.0f, 0x202, 0);
    parent = fn_800F47C8(-1, 0x47, 0x2f, 0, 0.0f, 255,
        800.0f, 0.0f, 1000.0f, 0x202, 0);
    if (parent) {
        if (first) fn_800EA618(first + 0x250, parent, 0);
        if (second) fn_800EA618(second + 0x250, parent, 0);
        if (third) fn_800EA618(third + 0x250, parent, 0);
        fn_800EA618(camera + 0x28, parent, 0);
        *(unsigned short*)(p + 0x9c) = *(unsigned short*)(parent + 0x98);
    }
    *(float*)(lbl_803381B0 + 0x5248c) = 8.0f;
    *(short*)(p + 0x9e) = -1;
    p[0x90] = 1;
}

void fn_8015924C(void* actor)
{
    extern void fn_8018E5C4(int kind, int index, int flags);
    extern int fn_80189E50(int index, float* position);
    extern int fn_80005378(int duration, int mode, float value);
    extern void fn_80005490(short index);
    extern const float lbl_80209944[], lbl_80209948[], lbl_8020994C[];
    unsigned char* p = actor;
    unsigned char* object = *(unsigned char**)(lbl_803381B0 + 8) + *(short*)(p + 0x9c) * 0xa88;
    unsigned char* player = lbl_802C6280;
    float delta = *(float*)(lbl_803381B0 + 0x52484);
    fn_8018E5C4(2, 0, 4);
    if (*(float*)(lbl_803381B0 + 0x19ec) < *(float*)(object + 0x64)) {
        *(unsigned int*)(lbl_803381B0 + 0xa98) |= 0x200;
    } else {
        *(unsigned int*)(lbl_803381B0 + 0xa98) &= ~0x200u;
    }
    if (fn_80189E50(0, (float*)(player + 0x19c))) {
        *(unsigned int*)(lbl_803381B0 + 0xa88) |= 0x02000000;
    }
    if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x80000000u) {
        if (*(short*)(p + 0x1a0) == 0) {
            *(unsigned int*)(lbl_803381B0 + 0xa90) &= ~0x40000000u;
            p[0x91] = 1;
            *(short*)(p + 0x1a0) = 1;
            if (*(short*)(p + 0x9e) == -1) {
                *(short*)(p + 0x9e) = fn_80005378(2, -1, lbl_80209944[0]);
            }
        }
    } else {
        *(short*)(p + 0x1a0) = 0;
    }
    if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x40000000u) {
        if (*(short*)(p + 0x1a2) == 0) {
            *(unsigned int*)(lbl_803381B0 + 0xa90) &= ~0x80000000u;
            p[0x91] = 2;
            *(short*)(p + 0x1a2) = 1;
            if (*(short*)(p + 0x9e) == -1) {
                *(short*)(p + 0x9e) = fn_80005378(2, -1, lbl_80209944[0]);
            }
        }
    } else {
        *(short*)(p + 0x1a2) = 0;
    }
    switch (p[0x91]) {
    case 0:
        break;
    case 1:
        *(float*)(object + 0x64) += *(float*)(lbl_803381B0 + 0x5248c) * delta;
        if (*(float*)(object + 0x64) >= lbl_80209948[0]) {
            *(float*)(object + 0x64) = lbl_80209948[0];
            p[0x91] = 0;
            fn_80005490(*(short*)(p + 0x9e));
            *(short*)(p + 0x9e) = -1;
        }
        break;
    case 2:
        *(float*)(object + 0x64) -= *(float*)(lbl_803381B0 + 0x5248c) * delta;
        if (*(float*)(object + 0x64) <= lbl_8020994C[0]) {
            *(float*)(object + 0x64) = lbl_8020994C[0];
            p[0x91] = 0;
            fn_80005490(*(short*)(p + 0x9e));
            *(short*)(p + 0x9e) = -1;
        }
        break;
    }
}

extern void (*lbl_802438AC[])(void* actor);

void fn_80159458(void* actor)
{
    unsigned char* linked = *(unsigned char**)((unsigned char*)actor + 0xd8);
    if (*(unsigned int*)(lbl_803381B0 + 0x124) & 0x04000000) {
        fn_8019CF9C(actor);
    } else {
        lbl_802438AC[((unsigned char*)actor)[0x90]](actor);
        if (linked && *(short*)((unsigned char*)actor + 0x1a0) == 0) {
            *(unsigned short*)(linked + 0xd8) |= 0x100;
        }
    }
}

void fn_801594DC(void* actor)
{
    extern void fn_8009F65C(int);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void* fn_800F49B4(int id);
    extern void fn_8012A1C0(int channel);
    extern void fn_800FE8C0(void*, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern unsigned char lbl_802437C0[];
    unsigned char* p = actor;
    unsigned char* linked;
    unsigned char* other;
    fn_8009F65C(1);
    linked = fn_8009F3C4(-1, 0x6b707, 3, 0, 3.1415927f, 255,
                           0.0f, -300.0f, 3000.0f,
                           0x300201, 255, 0);
    *(void**)(p + 0xd8) = linked;
    if (linked) {
        other = fn_800F49B4(0x2f);
        if (other) {
            unsigned char* context = lbl_803381B0;
            *(float*)(other + 0x64) = 0.0f;
            *(float*)(other + 0x260) = 0.0f;
            *(float*)(other + 0x1b8) = 0.0f;
            *(float*)(other + 0x188) = 0.0f;
            *(unsigned int*)(context + 0x124) &= ~0x20000000u;
            *(unsigned int*)(context + 0x124) |= 0x10000000u;
            *(unsigned int*)(context + 0x124) &= ~0x08000000u;
        }
        fn_8012A1C0(0);
        fn_800FE8C0(linked, 6, 0);
        fn_8018A344(1, 1);
        fn_8009FEC0(3, 3, 6);
        fn_8009FEC0(0x36, 4, 6);
        fn_8009FEC0(0x9c, 4, 6);
        fn_8009FEC0(0x9d, 4, 6);
        fn_8009FEC0(0x2f, 4, 6);
        fn_8009FEC0(0x3b, 4, 6);
        fn_8009FEC0(0x3c, 4, 6);
        *(void**)(linked + 0xe4) = lbl_802437C0;
        *(unsigned int*)(linked + 0x7a8) |= 0x20;
        *(unsigned int*)(linked + 0x7a8) &= ~1u;
        *(short*)(p + 0x1a0) = 1;
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_8015966C(void* actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct {
        unsigned char pad0[0x8c];
        unsigned int flags;
        unsigned char pad90[0xec];
        unsigned int flags17c;
        unsigned char pad180[4];
        Position position;
        unsigned char pad190[0x144];
        float value2d4;
        unsigned char pad2d8[0x4d0];
        unsigned int flags7a8;
    } LinkedActor;
    extern const Position lbl_80209960;
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    extern void fn_800FE8C0(void*, int, int);
    extern void fn_8018B500(int id, int mode, int enabled);
    Position position = lbl_80209960;
    unsigned char* p = actor;
    LinkedActor* linked = *(LinkedActor**)(p + 0xd8);
    unsigned char* player = lbl_802C6280;
    switch (p[0x91]) {
    case 0:
        fn_8012A1C0(0);
        p[0x91]++;
        break;
    case 1:
        if (fn_8012A200(0)) {
            unsigned char* context;
            linked->flags |= 4;
            linked->value2d4 = 0.0f;
            linked->position.y = 0.0f;
            linked->position.z = 1275.0f;
            context = lbl_803381B0;
            *(Position*)(player + 0x184) = position;
            linked->flags17c |= 0x180000;
            linked->flags17c &= ~0x60000u;
            *(unsigned int*)(context + 0x124) |= 0x04000000;
            fn_800FE8C0(linked, 1, 1);
            fn_8018B500(0x71, 3, 1);
            fn_8018A744(actor, 1);
            fn_8012A0E4(0, 3);
            linked->flags7a8 &= ~0x20u;
            linked->flags7a8 |= 1;
            fn_8019CF9C(actor);
        }
        break;
    }
}

void fn_801597B8(void* actor)
{
    typedef struct { float x, y, z; } Bounds;
    extern const Bounds lbl_80209960;
    extern const Bounds lbl_80209974;
    extern float lbl_802C6554[];
    extern int fn_8018AC50(void*, void*, void*);
    extern void fn_800FE8C0(void*, int, int);
    extern void (*lbl_802438B8[])(void*);
    Bounds a = lbl_80209960;
    Bounds b = lbl_80209974;

    if (fn_8018AC50(actor, &a, &b)) {
        fn_800FE8C0(actor, 2, 0);
    } else {
        if (((unsigned char*)actor)[0x91] == 0) {
            lbl_802C6554[0] = 0.0f;
        }
        lbl_802438B8[((unsigned char*)actor)[0x91]](actor);
    }
}

extern void fn_80004FF8(float, float, float, float, float, float);

void fn_8015988C(void)
{
    unsigned char* target = *(unsigned char**)(lbl_803381B0 + 0x18);
    fn_80004FF8(2115.0f, 100.0f, 600.0f, 0.6f, 4.19f, 160.0f);
    *(float*)(target + 0x18) = -0.45f;
}

void fn_801598F8(void)
{
    unsigned char* target = *(unsigned char**)(lbl_803381B0 + 0x18);
    fn_80004FF8(2313.0f, 100.0f, 620.0f, 0.46f, 4.26f, 170.0f);
    *(float*)(target + 0x18) = -0.45f;
}

void fn_80159964(void)
{
    unsigned char* target = *(unsigned char**)(lbl_803381B0 + 0x18);
    fn_80004FF8(1742.0f, 440.0f, 687.0f, 0.25f, 2.83f, 460.0f);
    *(float*)(target + 0x18) = -0.93f;
}

void fn_801599D0(void)
{
    unsigned char* target = *(unsigned char**)(lbl_803381B0 + 0x18);
    fn_80004FF8(1949.0f, 120.0f, 678.0f, 0.22f, 8.87f, 470.0f);
    *(float*)(target + 0x18) = -0.93f;
}

void fn_80159A3C(void* actor)
{
    struct Position { float x, y, z; };
    extern const struct Position lbl_802099F4[];
    extern unsigned char lbl_8024381C[];
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_801920D0(int, void*, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018B3E4(int, int, int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_80209A00[];
    extern const float lbl_80209A04[];
    extern const float lbl_80209A08[];
    extern const float lbl_80209A0C[];
    extern const float lbl_80209A10[];
    extern const float lbl_80209A14[];
    extern const float lbl_80209A18[];
    extern const float lbl_80209A1C[];
    extern const float lbl_80209A20[];
    extern const float lbl_80209A24[];
    extern const float lbl_80209A28[];
    extern const float lbl_80209A2C[];
    extern const float lbl_80209A30[];
    extern const float lbl_80209A34[];
    extern const float lbl_80209A38[];
    extern const float lbl_80209A3C[];
    extern const float lbl_80209A40[];
    extern const float lbl_80209A44[];
    extern const float lbl_80209A48[];
    extern const float lbl_80209A4C[];
    extern const float lbl_80209A50[];
    extern const float lbl_80209A54[];
    extern const float lbl_80209A58[];
    extern const float lbl_80209A5C[];
    extern const float lbl_80209A60[];
    extern const float lbl_80209A64[];
    extern const float lbl_80209A68[];
    extern const float lbl_80209A6C[];
    extern const float lbl_80209A70[];
    extern const float lbl_80209A74[];
    extern const float lbl_80209A78[];
    extern const float lbl_80209A7C[];
    extern const float lbl_80209A80[];
    unsigned char* context = lbl_803381B0;
    unsigned char* target = *(unsigned char**)(context + 0x18);
    unsigned char* scene = context + 0x10000;
    float delta = *(float*)(context + 0x52484);
    struct Position position = lbl_802099F4[0];
    unsigned char* p = actor;
    unsigned char* object = *(unsigned char**)(p + 0xd8);
    unsigned char* player = lbl_802C6280;
    unsigned char* motion = object + 0xcc;
    switch (p[0x92]) {
    case 0:
        fn_8012A478();
        if (fn_8012A4B0()) {
            fn_8012A368(0x1b);
            fn_801920D0(12, lbl_8024381C, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(*(float*)(object + 0x19c), *(float*)(object + 0x1a0) + lbl_80209A00[0],
                *(float*)(object + 0x1a4), lbl_80209A08[0], *(float*)(object + 0x1ac) - lbl_80209A04[0], lbl_80209A0C[0]);
            p[0x92]++;
            *(float*)(p + 0xa4) = lbl_80209A10[0];
        }
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(*(float*)(object + 0x19c), *(float*)(object + 0x1a0) + lbl_80209A00[0],
            *(float*)(object + 0x1a4), lbl_80209A08[0], *(float*)(object + 0x1ac) - lbl_80209A04[0], lbl_80209A0C[0]);
        *(float*)(object + 0x218) = lbl_80209A14[0];
        *(float*)(player + 0x188) = *(float*)(player + 0x2d4) = lbl_80209A10[0];
        *(float*)(player + 0x18c) = lbl_80209A18[0];
        *(float*)(player + 0x194) = lbl_80209A04[0];
        *(unsigned int*)(object + 0x8c) &= ~4u;
        *(float*)(object + 0x18c) -= lbl_80209A1C[0];
        if (*(float*)(object + 0x18c) < lbl_80209A20[0]) p[0x92]++;
        break;
    case 2:
        fn_800E348C(object, 4, 0, 0, 0);
        *(unsigned int*)(object + 0x7a8) &= ~0x20u;
        *(float*)(object + 0x7ec) = lbl_80209A24[0];
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(*(float*)(object + 0x19c), *(float*)(object + 0x1a0) + lbl_80209A00[0],
            *(float*)(object + 0x1a4), lbl_80209A08[0], *(float*)(object + 0x1ac) - lbl_80209A04[0], lbl_80209A0C[0]);
        *(struct Position*)(lbl_803381B0 + 0x1af4) = *(struct Position*)(player + 0x60);
        *(float*)(lbl_803381B0 + 0x1af8) += lbl_80209A28[0];
        if (*(float*)(object + 0x7ec) < lbl_80209A10[0]) {
            *(unsigned int*)(object + 0x8c) |= 4;
            *(float*)(object + 0x218) = lbl_80209A2C[0];
            fn_800E348C(object, 5, 0, 0, 5);
            *(float*)(target + 0x18) = lbl_80209A30[0];
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_80209A34[0], lbl_80209A38[0], lbl_80209A3C[0],
                lbl_80209A40[0], lbl_80209A44[0], lbl_80209A48[0]);
            *(unsigned int*)(lbl_803381B0 + 0xa98) |= 0x100;
            *(unsigned int*)(scene - 0x20e0) |= 1;
            *(struct Position*)(scene - 0x20dc) = position;
            p[0x92]++;
        }
        /* Fall through. */
    case 4:
        if (++*(short*)(p + 0x9c) == 30) *(unsigned int*)(lbl_803381B0 + 0xa80) &= ~0x800000u;
        if (!(*(unsigned int*)(lbl_803381B0 + 0xa80) & 0x800000)) {
            *(float*)(object + 0x7ec) += delta * lbl_80209A4C[0];
            *(float*)(object + 0x18c) -= lbl_80209A50[0];
            if (*(float*)(object + 0x188) == *(float*)(object + 0x2d4)) {
                fn_800E348C(object, 6, 0, 0, 10);
                p[0x92]++;
            }
        }
        break;
    case 5:
        fn_80005378(2, 30, lbl_80209A54[0]);
        {
            unsigned char* current = lbl_803381B0;
            *(float*)(current + 0x1c00) = *(float*)(current + 0x1bfc) = lbl_80209A58[0];
            *(unsigned int*)(current + 0xa78) |= 0x08000000;
        }
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        /* Fall through. */
    case 6:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_80209A5C[0], lbl_80209A60[0], lbl_80209A64[0],
            lbl_80209A68[0], lbl_80209A6C[0], lbl_80209A70[0]);
        {
            unsigned char* current = lbl_803381B0;
            *(float*)(current + 0x1c00) = *(float*)(current + 0x1bfc) = lbl_80209A74[0];
            *(unsigned int*)(current + 0xa78) |= 0x08000000;
        }
        if (*(float*)(target + 0x18) < lbl_80209A78[0]) *(float*)(target + 0x18) += lbl_80209A7C[0];
        if (++*(short*)(p + 0x9c) == 20) fn_8018B3E4(0x482, 200, 0, 0);
        if (*(float*)(motion + 0x28) > lbl_80209A80[0]) {
            *(unsigned int*)(lbl_803381B0 + 0xa98) &= ~0x100u;
            *(unsigned int*)(object + 0x17c) &= ~0x180000u;
            *(unsigned int*)(object + 0x17c) |= 0x60000;
            fn_800E348C(object, 0x20, 0, 0x101, 10);
            p[0x92]++;
        }
        break;
    case 7: case 8: case 9: case 10: case 11:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_80209A5C[0], lbl_80209A60[0], lbl_80209A64[0],
            lbl_80209A68[0], lbl_80209A6C[0], lbl_80209A70[0]);
        {
            unsigned char* current = lbl_803381B0;
            *(float*)(current + 0x1c00) = *(float*)(current + 0x1bfc) = lbl_80209A74[0];
            *(unsigned int*)(current + 0xa78) |= 0x08000000;
        }
        if (*(float*)(target + 0x18) < lbl_80209A78[0]) *(float*)(target + 0x18) += lbl_80209A7C[0];
        ++*(short*)(p + 0x9c);
        if (*(unsigned int*)(object + 0x174) & 0x10000) p[0x92]++;
        break;
    case 12:
        if (*(float*)(motion + 0x28) >= lbl_80209A54[0]) {
            *(float*)(player + 0x194) = *(float*)(player + 0x2ec) = lbl_80209A10[0];
            fn_800050EC(0, 0, 1);
            fn_800FE8C0(actor, p[0x90], ++p[0x91]);
        }
        break;
    }
}

void fn_8015A0D4(void* actor)
{
    struct StageCueActor;
    extern void fn_800D8464(struct StageCueActor*, int*);
    extern void* fn_8011825C(unsigned int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8015988C(void);
    extern void fn_80159964(void);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_80209A84[], lbl_80209A88[], lbl_80209A8C[], lbl_80209A90[];
    extern const float lbl_80209A94[], lbl_80209A98[], lbl_80209A9C[], lbl_80209AA0[];
    extern const float lbl_80209AA4[], lbl_80209AA8[], lbl_80209AAC[], lbl_80209AB0[];
    extern const float lbl_80209AB4[], lbl_80209AB8[], lbl_80209ABC[];
    unsigned char* p = actor;
    unsigned char* object = *(unsigned char**)(p + 0xd8);
    unsigned char* player = lbl_802C6280;
    switch (p[0x92]) {
    case 0:
        p[0x92]++;
        /* Fall through. */
    case 1:
        *(float*)(player + 0x18c) = lbl_80209A84[0];
        *(short*)(p + 0x1a0) = 0;
        fn_800E348C(object, 0x19, 0, 0, 15);
        *(unsigned int*)(object + 0x17c) &= ~0x00100000u;
        *(unsigned int*)(object + 0x17c) |= 0x000c0000;
        *(unsigned int*)(object + 0x17c) &= ~0x00020000u;
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        break;
    case 2:
        if (*(short*)(p + 0x9c) == 0x205) {
            unsigned char* context;
            fn_80004FF8(lbl_80209A88[0], lbl_80209A8C[0], lbl_80209A90[0],
                        lbl_80209A94[0], lbl_80209A98[0], lbl_80209A9C[0]);
            context = lbl_803381B0;
            *(float*)(context + 0x1c00) = *(float*)(context + 0x1bfc) = lbl_80209AA0[0];
            *(unsigned int*)(context + 0xa78) |= 0x08000000;
        }
        if (*(short*)(p + 0x9c) == 0x355) {
            unsigned char* context;
            fn_80004FF8(lbl_80209A88[0], lbl_80209A8C[0], lbl_80209A90[0],
                        lbl_80209A94[0], lbl_80209A98[0], lbl_80209A9C[0]);
            context = lbl_803381B0;
            *(float*)(context + 0x1c00) = *(float*)(context + 0x1bfc) = lbl_80209AA4[0];
            *(unsigned int*)(context + 0xa78) |= 0x08000000;
        }
        if (++*(short*)(p + 0x9c) == 0x4a4) p[0x92]++;
        break;
    case 3:
        fn_800D8464((struct StageCueActor*)player, fn_8011825C(8));
        do {
            fn_800050EC(0, 0, 0);
            fn_800F93A4(player, 0x88, 0, 0, 5);
        } while (0);
        *(unsigned int*)(player + 0x17c) &= ~0x01000000u;
        *(unsigned int*)(player + 0x17c) |= 0x00800000;
        *(unsigned int*)(player + 0x17c) &= ~0x00600000u;
        *(unsigned int*)(player + 0x17c) |= 0x00100000;
        *(unsigned int*)(player + 0x17c) &= ~0x00080000u;
        fn_8015988C();
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        break;
    case 4:
        if (*(short*)(p + 0x9c) == 0x40) {
            unsigned char* context;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_80209AA8[0], lbl_80209AAC[0], lbl_80209AB0[0],
                        lbl_80209AB4[0], lbl_80209AB8[0], lbl_80209ABC[0]);
            context = lbl_803381B0;
            *(float*)(context + 0x1c00) = *(float*)(context + 0x1bfc) = lbl_80209AA0[0];
            *(unsigned int*)(context + 0xa78) |= 0x08000000;
        }
        if (++*(short*)(p + 0x9c) == 0xc8) p[0x92]++;
        break;
    case 5:
        fn_800050EC(0, 0, 0);
        fn_800E348C(object, 0x1a, 0, 0, 5);
        *(unsigned int*)(object + 0x17c) &= ~0x00180000u;
        *(unsigned int*)(object + 0x17c) |= 0x00060000;
        fn_80159964();
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        break;
    case 6:
        ++*(short*)(p + 0x9c);
        if (*(unsigned int*)(object + 0x174) & 0x10000) {
            fn_800FE8C0(actor, p[0x90], ++p[0x91]);
        }
        break;
    }
}

void fn_8015A3F8(void* actor)
{
    struct Position { float x, y, z; };
    extern void fn_800050EC(int, int, int);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void*, int, int);
    extern void fn_801599D0(void);
    extern const float lbl_80209AC0[], lbl_80209AC4[], lbl_80209AC8[], lbl_80209ACC[];
    extern const float lbl_80209AD0[], lbl_80209AD4[], lbl_80209AD8[], lbl_80209ADC[];
    extern const float lbl_80209AE0[], lbl_80209AE4[], lbl_80209AE8[], lbl_80209AEC[];
    extern const float lbl_80209AF0[], lbl_80209AF4[], lbl_80209AF8[], lbl_80209AFC[];
    extern const float lbl_80209B00[], lbl_80209B04[], lbl_80209B08[], lbl_80209B0C[], lbl_80209B10[];
    unsigned char* p = actor;
    float step = *(float*)(lbl_803381B0 + 0x52484);
    unsigned char* object = *(unsigned char**)(p + 0xd8);
    unsigned char* player = lbl_802C6280;
    switch (p[0x92]) {
    case 0:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_80209AC0[0], lbl_80209AC4[0], lbl_80209AC8[0],
                    lbl_80209ACC[0], lbl_80209AD0[0], lbl_80209AD4[0]);
        fn_800E348C(object, 4, 0, 0, 6);
        *(float*)(player + 0x18c) = lbl_80209AD8[0];
        *(float*)(object + 0x7ec) = lbl_80209ADC[0];
        p[0x92]++;
        break;
    case 1:
        if (*(float*)(object + 0x188) < lbl_80209AE0[0]) {
            if (*(float*)(object + 0x7ec) < lbl_80209AE4[0]) {
                fn_800050EC(0, 0, 0);
                fn_80004FF8(lbl_80209AE8[0], lbl_80209AEC[0], lbl_80209AF0[0],
                            lbl_80209AF4[0], lbl_80209AF8[0], lbl_80209AFC[0]);
                fn_800E348C(object, 5, 0, 0, 6);
                *(float*)(object + 0x194) = lbl_80209B00[0];
                p[0x92]++;
            }
        } else {
            fn_800050EC(0, 0, 1);
            *(struct Position*)(lbl_803381B0 + 0x1af4) = *(struct Position*)(object + 0x60);
            *(float*)(lbl_803381B0 + 0x1af8) += lbl_80209B04[0];
        }
        /* Fall through: update the linked object in both states. */
    case 2:
        ++*(short*)(p + 0x9c);
        *(float*)(object + 0x7ec) += step * lbl_80209B08[0];
        *(float*)(object + 0x18c) -= lbl_80209B0C[0];
        if (*(float*)(object + 0x188) == *(float*)(object + 0x2d4)) p[0x92]++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_801599D0();
        {
            unsigned char* context = lbl_803381B0;
            *(float*)(context + 0x1bfc) = lbl_80209B10[0];
            *(float*)(context + 0x1c00) = lbl_80209B10[0];
            *(unsigned int*)(context + 0xa78) |= 0x08000000;
        }
        fn_800E348C(object, 0x1b, 0, 0, 5);
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        break;
    case 4:
        if (*(unsigned int*)(object + 0x174) & 0x10000) {
            fn_800E348C(object, 0x1c, 0, 0, 5);
            p[0x92]++;
        }
        break;
    case 5:
        if (++*(short*)(p + 0x9c) == 0x273) {
            fn_800FE8C0(actor, p[0x90], ++p[0x91]);
        }
        break;
    }
}

void fn_8015A6E8(void* actor)
{
    struct StageCueActor;
    extern void fn_800D8464(struct StageCueActor*, int*);
    extern void* fn_8011825C(unsigned int);
    extern void fn_800050EC(int,int,int);
    extern int fn_800F93A4(unsigned char*,unsigned int,unsigned int,int,unsigned int);
    extern int fn_800E348C(unsigned char*,unsigned int,unsigned int,int,unsigned int);
    extern void fn_8018B2E8(int,int);
    extern void fn_801599D0(void);
    extern void fn_801598F8(void);
    extern void fn_800FE8C0(void*,int,int);
    unsigned char* p = actor;
    unsigned char* object = *(unsigned char**)(p + 0xd8);
    unsigned char* player = lbl_802C6280;
    switch (p[0x92]) {
    case 0: p[0x92]++;
    case 1:
        do {
        fn_800D8464((struct StageCueActor*)lbl_802C6280,fn_8011825C(10));
        fn_800050EC(0,0,0);
        fn_800F93A4(player,0x89,0,0,5);
        fn_8018B2E8(0x40e,0xe0);
        } while (0);
        fn_801598F8();
        *(short*)(p + 0x9c)=0;
        p[0x92]++;
        break;
    case 2:
        ++*(short*)(p + 0x9c);
        if (*(unsigned int*)(player+0x174)&0x10000) p[0x92]++;
        break;
    case 3:
        fn_800E348C(object,0x1d,0,0,5);
        fn_800050EC(0,0,0);
        fn_801599D0();
        *(short*)(p + 0x9c)=0;
        p[0x92]++;
        break;
    case 4:
        if (++*(short*)(p+0x9c)==0xd5) p[0x92]++;
        break;
    case 5:
        fn_800D8464((struct StageCueActor*)player,fn_8011825C(12));
        do {
            fn_8018B2E8(0x40f,0x7f);
            fn_800F93A4(player,0x8a,0,0,0);
        } while (0);
        fn_801598F8();
        *(short*)(p+0x9c)=0;
        p[0x92]++;
        break;
    case 6:
        ++*(short*)(p+0x9c);
        if (*(unsigned int*)(player+0x174)&0x10000) fn_800FE8C0(actor,p[0x90],++p[0x91]);
        break;
    }
}

void fn_8015A8AC(void* actor)
{
    struct StageCueActor;
    extern void fn_8018B2E8(int, int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_801599D0(void);
    extern void* fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor*, int*);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_80209B14[], lbl_80209B18[], lbl_80209B1C[], lbl_80209B20[];
    extern const float lbl_80209B24[], lbl_80209B28[], lbl_80209B2C[], lbl_80209B30[];
    extern const float lbl_80209B34[], lbl_80209B38[], lbl_80209B3C[], lbl_80209B40[];
    extern const float lbl_80209B44[], lbl_80209B48[], lbl_80209B4C[], lbl_80209B50[];
    extern const float lbl_80209B54[], lbl_80209B58[], lbl_80209B5C[], lbl_80209B60[];
    extern const float lbl_80209B64[], lbl_80209B68[], lbl_80209B6C[], lbl_80209B70[];
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* light = *(unsigned char**)(lbl_803381B0 + 0x18);
    unsigned char* object = *(unsigned char**)(p + 0xd8);
    unsigned char* motion = object + 0xcc;
    switch (p[0x92]) {
    case 0:
        p[0x92]++;
    case 1:
        do {
            fn_8018B2E8(0x410, 500);
            fn_800050EC(0, 0, 0);
        } while (0);
        fn_800F93A4(player, 0x82, 0, 1, 5);
        fn_800E348C(object, 0x1e, 0, 0, 5);
        *(float*)(object + 0x194) = lbl_80209B14[0];
        fn_801599D0();
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        *(float*)(light + 0x18) = lbl_80209B18[0];
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        if (*(short*)(p + 0x9c) == 187) {
            fn_8018B2E8(0x411, 500);
            fn_80004FF8(lbl_80209B1C[0], lbl_80209B20[0], lbl_80209B24[0],
                        lbl_80209B28[0], lbl_80209B2C[0], lbl_80209B30[0]);
            {
                unsigned char* context = lbl_803381B0;
                *(float*)(context + 0x1bfc) = lbl_80209B34[0];
                *(float*)(context + 0x1c00) = lbl_80209B34[0];
                *(unsigned int*)(context + 0xa78) |= 0x08000000;
            }
        }
        if (*(short*)(p + 0x9c) == 459) {
            do { fn_800F93A4(player, 0x94, 0, 1, 8); } while (0);
            fn_8018B2E8(0x412, 500);
        }
        if (*(short*)(p + 0x9c) == 720) fn_8018B2E8(0x413, 500);
        ++*(short*)(p + 0x9c);
        if (*(float*)(motion + 0x28) > *(float*)(motion + 0x30) - lbl_80209B38[0]) p[0x92]++;
        break;
    case 3:
        {
            do {
                fn_800D8464((struct StageCueActor*)player, fn_8011825C(14));
                fn_800F93A4(player, 0x8b, 0, 0, 5);
                fn_8018B2E8(0x414, 500);
                {
                    register int z asm("r3") = 0;
                    register int a0 asm("r4") = 0;
                    register int a1 asm("r5") = 0;
                    asm("" : "+r"(z) : "r"(a0), "r"(a1));
                    fn_800050EC(z, 0, 0);
                }
            } while (0);
            {
                unsigned char* context = lbl_803381B0;
                float blend = 0.2f;
                float* blends;
                asm("" : : "f"(blend));
                asm("" : "+r"(context));
                blends = (float*)(context + 0x1bfc);
                {
                    *(unsigned int*)(context + 0xa78) |= 0x08000000;
                    blends[0] = blend;
                    blends[1] = blend;
                    *(short*)(p + 0x9c) = 0;
                    fn_80004FF8(lbl_80209B40[0], lbl_80209B44[0], lbl_80209B48[0],
                                lbl_80209B4C[0], lbl_80209B50[0], lbl_80209B54[0]);
                    *(float*)(light + 0x18) = lbl_80209B58[0];
                }
            }
        }
        p[0x92]++;
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        *(float*)(lbl_803381B0 + 0x1b24) -= lbl_80209B5C[0];
        if (*(short*)(p + 0x9c) == 139) fn_8018B2E8(0x415, 500);
        ++*(short*)(p + 0x9c);
        if (*(unsigned int*)(player + 0x174) & 0x10000) p[0x92]++;
        break;
    case 5:
        fn_800E348C(object, 0x1f, 0, 0, 5);
        fn_8018B2E8(0x416, 500);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80209B60[0], lbl_80209B44[0], lbl_80209B64[0],
                    lbl_80209B28[0], lbl_80209B68[0], lbl_80209B6C[0]);
        *(float*)(light + 0x18) = lbl_80209B70[0];
        *(short*)(p + 0x9c) = 0;
        p[0x92]++;
        break;
    case 6:
        if (*(unsigned int*)(object + 0x174) & 0x10000) {
            fn_800E348C(object, 0, 0, 1, 20);
            *(short*)(p + 0x9c) = 0;
            p[0x92]++;
        }
        break;
    case 7:
        if (++*(short*)(p + 0x9c) > 35) fn_800FE8C0(actor, p[0x90], ++p[0x91]);
        break;
    }
}

void fn_8015ACC0(void* actor)
{
    extern int fn_8018ADAC(void*, int);
    extern int fn_80188E78(void*, int);
    extern int fn_8018AF60(void*, int);
    extern void fn_8019C7CC(void*);
    extern void fn_801894D8(int);
    unsigned char* p = actor;
    fn_8018ADAC(actor, 0);
    switch (p[0x90]) {
    case 0:
        *(unsigned int*)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
        p[0x90]++;
    case 1:
        if (fn_80188E78(actor, 2)) {
            p[0x90] = 100;
        }
        break;
    case 100:
        p[0x90]++;
        break;
    case 101:
        if (!fn_8018AF60(actor, 4)) {
            fn_8019C7CC(*(void**)(p + 0xd8));
            fn_8019C7CC(*(void**)(p + 0xdc));
            fn_801894D8(1);
            fn_8018A744(actor, 0);
            fn_8019CF9C(actor);
        }
        break;
    }
}

extern int fn_8009F7C4(int id);

extern int fn_80190A04(void* actor, int, int, int, int);

void fn_8015ADAC(void* actor)
{
    unsigned char* p = actor;
    switch (p[0x90]) {
    case 0:
        if (fn_8009F7C4(3)) {
            p[0x91] = 0;
            p[0x92] = 0;
            p[0x90]++;
        }
        break;
    case 1:
        fn_80190A04(actor, 3, 0, 3, 0);
        break;
    }
}

extern void* fn_8009F844(int id);
extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);

void fn_8015AE2C(void* actor)
{
    if (((unsigned char*)actor)[0x90] == 0 &&
        (*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x08000000u) == 0 &&
        fn_8009F844(0xc7) == 0) {
        fn_800F47C8(-1, 0x40007, 0xda, 0, 0.0f, 255,
                      1100.0f, 1020.0f, 1570.0f, 2, 0);
    }
}

void fn_8015AEB8(void* actor)
{
    typedef struct EntityLookupRecord {
        unsigned char before_flags[0x8c];
        unsigned int flags;
        unsigned char before_id[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    } EntityLookupRecord;
    extern EntityLookupRecord* findActiveEntityById(int id);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float,
                           unsigned int, int, int);
    extern void fn_800EA618(void*, void*, int);
    extern void fn_8018E4FC(int, int);
    extern void fn_8018D764(float, int);
    unsigned char* p = actor;
    unsigned char* object;
    unsigned char* parent;
    EntityLookupRecord* found;
    float step = *(float*)(lbl_803381B0 + 0x52484);

    switch (p[0x90]) {
    case 0:
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 8) {
            unsigned char* context = lbl_803381B0;
            context[0x57c] = 0;
            *(unsigned int*)(context + 0x144) |= 0x80000000u;
        }
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 0x40) {
            unsigned char* context = lbl_803381B0;
            context[0x57c] = 1;
            *(unsigned int*)(context + 0x144) |= 0x40000000;
        }
        object = fn_800F47C8(-1, 0x40047, 0x5c, 0, 0.0f, 255,
                            748.0f, -110.0f, 10202.0f, 0x1000202, 0);
        if (object) {
            *(float*)(object + 0x1b0) = 1.5707964f;
            *(float*)(object + 0x198) = 1.5707964f;
            *(float*)(object + 0x74) = 1.5707964f;
        }
        object = fn_800F47C8(-1, 0x40007, 0xd1, 2, 0.0f, 255,
                            0.0f, 0.0f, 4480.0f, 0x202, 0);
        if (object) {
            *(float*)(object + 0xa4) = 500.0f;
            *(float*)(object + 0xa8) = 800.0f;
        }
        if (!(*(unsigned int*)(lbl_803381B0 + 0x124) & 8))
            *(unsigned int*)(lbl_803381B0 + 0x124) &= ~7u;
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 4)
            *(unsigned int*)(lbl_803381B0 + 0xa90) |= 0x10000000;
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 2)
            *(unsigned int*)(lbl_803381B0 + 0xa90) |= 0x08000000;
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 1)
            *(unsigned int*)(lbl_803381B0 + 0xa90) |= 0x04000000;
        if (!(*(unsigned int*)(lbl_803381B0 + 0x124) & 4)) {
            parent = fn_8009F3C4(-1, 0x10160007, 0xb6, 3, 0.0f, 255,
                                 100.0f, 116.0f, 7536.0f, 0x1000202, 255, 0);
            if (parent) {
                *(short*)(parent + 0xa2) = 3;
                *(float*)(parent + 0x1a8) = 3.1415927f;
                *(float*)(parent + 0x190) = 3.1415927f;
                *(float*)(parent + 0x6c) = 3.1415927f;
            }
            object = fn_800F47C8(-1, 7, 0x16, 0, 0.0f, 255,
                                -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (object) {
                fn_800EA618(object + 0x250, parent, -1);
                object[0x277] = 0x80;
                *(unsigned int*)(object + 0x8c) |= 0x10;
            }
        }
        if (!(*(unsigned int*)(lbl_803381B0 + 0x124) & 2)) {
            parent = fn_8009F3C4(-1, 0x10160007, 0xb6, 2, 0.0f, 255,
                                 100.0f, -325.0f, 6455.0f, 0x1000202, 255, 0);
            if (parent) *(short*)(parent + 0xa2) = 4;
            object = fn_800F47C8(-1, 7, 0x16, 0, 0.0f, 255,
                                -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (object) {
                fn_800EA618(object + 0x250, parent, -1);
                object[0x277] = 0x80;
                *(unsigned int*)(object + 0x8c) |= 0x10;
            }
        }
        if (!(*(unsigned int*)(lbl_803381B0 + 0x124) & 1)) {
            parent = fn_8009F3C4(-1, 0x10160007, 0xb6, 2, 0.0f, 255,
                                 100.0f, -325.0f, 9051.0f, 0x1000202, 255, 0);
            if (parent) *(short*)(parent + 0xa2) = 5;
            object = fn_800F47C8(-1, 7, 0x16, 0, 0.0f, 255,
                                -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (object) {
                fn_800EA618(object + 0x250, parent, -1);
                object[0x277] = 0x80;
                *(unsigned int*)(object + 0x8c) |= 0x10;
            }
        }
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 0x40) step = 11785.0f;
        else step = 12900.0f;
        fn_8009F3C4(-1, 0x10140007, 0x5d, 3, 0.0f, 255,
                    0.0f, 1700.0f, 12900.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5d, 2, 0.0f, 255,
                    0.0f, 1100.0f, 12900.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5d, 1, 0.0f, 255,
                    0.0f, 500.0f, 12900.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5d, 0, 0.0f, 255,
                    0.0f, -100.0f, step, 0x202, 255, 0);
        object = fn_800F47C8(-1, 0x40007, 0x5c, 2, 0.0f, 255,
                            0.0f, 2450.0f, 16815.0f, 0x1000202, 0);
        if (object) {
            *(float*)(object + 0x1b0) = 3.1415927f;
            *(float*)(object + 0x198) = 3.1415927f;
            *(float*)(object + 0x74) = 3.1415927f;
        }
        *(float*)(p + 0xa4) = 0.0f;
        p[0x90]++;
        break;
    case 1:
        fn_8018E4FC(2, 1);
        if (*(int*)(lbl_803381B0 + 0x144) < 0)
            *(unsigned int*)(lbl_803381B0 + 0x124) |= 8;
        if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x10000000)
            *(unsigned int*)(lbl_803381B0 + 0x124) |= 4;
        if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x08000000)
            *(unsigned int*)(lbl_803381B0 + 0x124) |= 2;
        if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x04000000)
            *(unsigned int*)(lbl_803381B0 + 0x124) |= 1;
        found = findActiveEntityById(0x106);
        found->flags &= ~4u;
        found = findActiveEntityById(0x105);
        found->flags &= ~4u;
        found = findActiveEntityById(0x107);
        found->flags &= ~4u;
        *(float*)(p + 0xa4) += step;
        if (*(float*)(p + 0xa4) >= 30.0f) {
            do {
                if (!(*(unsigned int*)(lbl_803381B0 + 0x128) & 0x20000000))
                    found = findActiveEntityById(0x105);
                else
                    found = findActiveEntityById(0x106);
                found->flags |= 4;
            } while (0);
            found = findActiveEntityById(0x107);
            found->flags |= 4;
            if (*(float*)(p + 0xa4) >= 60.0f) *(float*)(p + 0xa4) = 0.0f;
        }
        fn_8018D764(900.0f, 5);
        break;
    }
}

void fn_8015B5E4(void* actor)
{
    struct Position { float x, y, z; };
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern unsigned char* lbl_80338248;
    extern unsigned int lbl_8026E954[];
    extern void fn_8019D768(float*, float*);
    extern void fn_8018A744(void*, int);
    extern const float lbl_80209BF0[],lbl_80209BF4[],lbl_80209BF8[],lbl_80209BFC[],lbl_80209C00[],lbl_80209C04[],lbl_80209C08[],lbl_80209C0C[],lbl_80209C10[],lbl_80209C14[];
    unsigned char* p = actor;
    switch (p[0x90]) {
    case 0:
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 0x80) {
            fn_8019CF9C(actor);
        } else if (*(unsigned int*)(lbl_803381B0 + 0xab0) & 0x00800000) {
            *(unsigned int*)(lbl_803381B0 + 0x124) |= 0x80;
            fn_8018A344(3,3);
            *(unsigned int*)(lbl_803381B0 + 0xa80) |= 0xc0000;
            fn_800050EC(0,0,1);
            fn_80004FF8(lbl_80209BF0[0],lbl_80209BF4[0],lbl_80209BF8[0],lbl_80209BFC[0],lbl_80209C00[0],lbl_80209C04[0]);
            *(float*)(lbl_803381B0 + 0x1c00) = *(float*)(lbl_803381B0 + 0x1bfc) = lbl_80209C08[0];
            *(short*)(p + 0x9c) = 0;
            p[0x90]++;
        }
        break;
    case 1: {
        struct Position position, copy;
        unsigned char* effect;
        position.x = lbl_80209C0C[0];
        position.y = lbl_80209C10[0];
        position.z = lbl_80209C14[0];
        effect = lbl_80338248;
        *(unsigned int*)effect |= 1;
        copy = position;
        fn_8019D768((float*)&copy, (float*)(effect + 4));
        *(unsigned int*)(lbl_803381B0 + 0xa98) |= 0x100;
        if (*(short*)(p + 0x9c) >= 60 || ++*(short*)(p + 0x9c) >= 60) {
            if (lbl_8026E954[0] & 0xf10) {
                fn_8018A744(actor,0);
                fn_8019CF9C(actor);
            }
        }
        break;
    }
    }
}

extern unsigned char* lbl_803381B0;
extern void fn_8015B7CC(void* actor);
extern void fn_8015BA88(void* actor);

void fn_8015B794(void* actor)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0x124) & 8) == 0) {
        fn_8015B7CC(actor);
    } else {
        fn_8015BA88(actor);
    }
}

void fn_8015B7CC(void* actor)
{
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void* fn_800C503C(int, int, void*, int);
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* object;
    unsigned char* linked;
    switch (p[0x90]) {
    case 0:
        object = fn_8009F3C4(-1, 0x6b007, 0xb1, 0, 0.0f, 255,
            0.0f, -540.0f, 9043.0f, 0x202, 255, 0);
        if (object) {
            *(unsigned int*)(object + 0x7a8) |= 0x20;
            *(unsigned int*)(object + 0xa14) |= 0x90000000u;
        }
        fn_8009F3C4(-1, 0x6b707, 0xa8, 0, 3.1415927f, 255,
            0.0f, 700.0f, 9905.0f, 0x100201, 255, 0);
        p[0x90]++;
        break;
    case 1:
        object = fn_8009F844(0xb7);
        if (!object) {
            object = fn_8009F3C4(-1, 0x6b707, 0xb7, 0, 0.0f, 255,
                250.0f, 540.0f, 6250.0f, 0x202, 255, 0);
            if (object) {
                *(unsigned int*)(object + 0xa14) |= 0x0a000000;
                *(float*)(object + 0x9fc) = -100.0f;
                *(unsigned int*)(object + 0x8c) |= 0x20000;
                linked = *(unsigned char**)(player + 0xfb4);
                if (linked && (*(unsigned int*)(lbl_803381B0 + 0xa8c) & 0x2000) && linked[0x94] == 0xb1) {
                    object = fn_800C503C(0x2c7, 4, *(void**)(object + 0x84), 0);
                    if (object) {
                        *(short*)(object + 0xd4) = -1;
                        *(float*)(object + 0x40) = 38.0f;
                        *(float*)(object + 0x44) = 110.0f;
                        *(float*)(object + 0x48) = 32.0f;
                        *(float*)(object + 0x98) = 1.25f;
                    }
                }
            }
        } else {
            if (*(unsigned int*)(object + 0xa14) & 0x08000000) {
                if (*(float*)(object + 0x18c) >= 10149.0f) {
                    *(float*)(object + 0x18c) = 10149.0f;
                    *(unsigned int*)(object + 0xa14) &= ~0x08000000u;
                    *(float*)(object + 0x9ec) = 10149.0f;
                }
            } else {
                *(float*)(object + 0x184) -= 10.0f;
                if (*(float*)(object + 0x184) <= 0.0f) {
                    *(float*)(object + 0x184) = 0.0f;
                }
            }
        }
        object = fn_8009F844(0xb1);
        if (object && (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x04000000)) {
            *(unsigned int*)(object + 0xa14) &= ~0x80000000u;
        }
        if ((*(unsigned int*)(lbl_803381B0 + 0xab0) & 0x02000000) && *(int*)(lbl_803381B0 + 0xc5c) >= 0) {
            *(unsigned int*)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
        }
        break;
    }
}

extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);

void fn_8015BA88(void* actor)
{
    unsigned char* p = actor;
    unsigned char* object;
    switch (p[0x90]) {
    case 0:
        fn_8009F3C4(-1, 0x6b707, 0xa8, 0, 3.1415927f, 255,
                    0.0f, 700.0f, 9905.0f,
                    0x100201, 255, 0);
        p[0x90]++;
        break;
    case 1:
        object = fn_8009F844(0xb7);
        if (!object) {
            object = fn_8009F3C4(-1, 0x6b707, 0xb7, 0, 0.0f, 255,
                                250.0f, 400.0f, 10149.0f,
                                0x202, 255, 0);
            if (object) {
                *(unsigned int*)(object + 0xa14) |= 0x10000000;
                *(float*)(object + 0x9f4) = 200.0f;
            }
        } else {
            *(float*)(object + 0x184) -= 10.0f;
            if (*(float*)(object + 0x184) <= 0.0f) {
                *(float*)(object + 0x184) = 0.0f;
            }
        }
        object = fn_8009F844(0xb1);
        if (object && *(int*)(lbl_803381B0 + 0x144) < 0) {
            *(unsigned int*)(object + 0x7a8) |= 0x80000000;
        }
        break;
    }
}

void fn_8015BBF8(void* actor)
{
    extern void* fn_8015BD7C(int);
    extern void fn_800FE8D8(void*, int, int, int, int);
    unsigned char* p = actor;
    unsigned char* other;
    int waiting;

    if (*(unsigned int*)(lbl_803381B0 + 0x124) & 0x40) {
        fn_8019CF9C(actor);
        return;
    }
    other = fn_8015BD7C(9);
    if (!other) {
        other = fn_8015BD7C(8);
        if (other) {
            fn_800FE8D8(other, other[0x90], 9, 0, 0);
            *(short*)(p + 0x9c) = 0;
        }
    }
    waiting = 0;
    if (fn_8015BD7C(9)) {
        waiting = ++*(short*)(p + 0x9c) <= 179;
    }
    if (!waiting && !fn_8015BD7C(8)) {
        other = fn_8015BD7C(6);
        if (other) fn_800FE8D8(other, other[0x90], 7, 0, 0);
    }
    if (!fn_8015BD7C(6)) {
        other = fn_8015BD7C(4);
        if (other) fn_800FE8D8(other, other[0x90], 5, 0, 0);
    }
    if (!fn_8015BD7C(4)) {
        other = fn_8015BD7C(2);
        if (other) fn_800FE8D8(other, other[0x90], 3, 0, 0);
    }
    if (!fn_8015BD7C(2)) {
        other = fn_8015BD7C(0);
        if (other) fn_800FE8D8(other, other[0x90], 1, 0, 0);
    }
}

void* fn_8015BD7C(int id)
{
    short i;
    for (i = 0; (unsigned int)i < *(unsigned int*)(lbl_803381B0 + 0x38); i++) {
        unsigned char* actor = *(unsigned char**)(lbl_803381B0 + 4) + i * 0x1270;
        if ((*(unsigned int*)(actor + 0x8c) & 3) == 3 &&
            actor[0x94] == 0x5d && actor[0x90] == 1 && actor[0x91] == id) {
            return actor;
        }
    }
    return 0;
}

void fn_8015BDF8(void* actor)
{
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80192CE4(int);
    extern const float lbl_80209C7C[], lbl_80209C80[], lbl_80209C84[];
    extern const float lbl_80209C88[], lbl_80209C8C[], lbl_80209C90[], lbl_80209C94[];
    extern const float lbl_80209C98[], lbl_80209C9C[];
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* context = lbl_803381B0;
    short i;
    if (*(unsigned int*)(context + 0x124) & 0x40) {
        fn_8019CF9C(actor);
    } else {
        switch (p[0x90]) {
        case 0:
            if (*(float*)(player + 0x18c) <= lbl_80209C7C[0] &&
                *(float*)(player + 0x188) < lbl_80209C80[0]) {
                for (i = 0; (unsigned int)i < *(unsigned int*)(context + 0x38); i++) {
                    unsigned char* other = *(unsigned char**)(context + 4) + i * 0x1270;
                    if ((*(unsigned int*)(other + 0x8c) & 3) == 3 &&
                        other[0x94] == 0x5d &&
                        *(float*)(player + 0x18c) <= *(float*)(other + 0x18c) &&
                        *(float*)(other + 0x18c) <= lbl_80209C84[0]) {
                        p[0x90]++;
                        return;
                    }
                }
            }
            break;
        case 1:
            fn_8018A344(1, 0);
            *(float*)(player + 0x2e0) = lbl_80209C88[0];
            *(unsigned int*)(player + 0x8c) &= 0xffff2fff;
            *(float*)(player + 0x188) = lbl_80209C90[0];
            *(float*)(player + 0x18c) = lbl_80209C94[0];
            *(float*)(player + 0x70) = *(float*)(player + 0x184) = lbl_80209C8C[0];
            fn_800F93A4(player, 6, 0, 0, 6);
            *(float*)(player + 0x7ec) = lbl_80209C98[0];
            *(short*)(p + 0x9c) = 0;
            p[0x90]++;
            break;
        case 2:
            *(float*)(player + 0x18c) += lbl_80209C9C[0];
            if (++*(short*)(p + 0x9c) > 39) {
                p[0x90]++;
            }
            break;
        case 3:
            fn_80192CE4(120);
            fn_8018A744(actor, 0);
            p[0x90] = 0;
            break;
        }
    }
}

void fn_8015BFFC(void* actor)
{
    struct Position { float x, y, z; };
    extern int fn_8018ADAC(void*, int);
    extern int fn_8018AF60(void*, int);
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800D7A54(void*);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_8012A4FC(int, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8012A5D0(int, float);
    extern void fn_8012A368(int);
    extern void* fn_8019D610(void*, int);
    extern void fn_8019D768(float*, float*);
    extern void fn_8018996C(void*, int);
    extern void fn_80005078(float, float, float, float, float, float);
    extern int fn_8012A650(void);
    extern void fn_8012A548(int, int);
    extern int fn_8012A584(int, int);
    extern void fn_8018AB50(void*, int, float, float, float);
    extern int fn_8012A4B0(void);
    extern unsigned char* lbl_80338248;
    extern const float lbl_80209CA0[], lbl_80209CA4[], lbl_80209CA8[], lbl_80209CAC[], lbl_80209CB0[], lbl_80209CB4[];
    extern const float lbl_80209CB8[], lbl_80209CBC[], lbl_80209CC0[], lbl_80209CC4[], lbl_80209CC8[], lbl_80209CCC[], lbl_80209CD0[], lbl_80209CD4[], lbl_80209CD8[], lbl_80209CDC[], lbl_80209CE0[], lbl_80209CE4[], lbl_80209CE8[];
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* object;
    unsigned char* context;
    unsigned char* screen;
    struct Position position __attribute__((aligned(8)));
    fn_8018ADAC(actor, 0);
    switch (p[0x90]) {
    case 0:
        if (*(unsigned int*)(lbl_803381B0 + 0x124) & 0x10) {
            fn_8012A4FC(0, 0);
            fn_8019CF9C(actor);
            break;
        }
        *(unsigned int*)(lbl_803381B0 + 0x124) |= 0x10;
        fn_8018A344(1, 3);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80209CA0[0], lbl_80209CA4[0], lbl_80209CA8[0], lbl_80209CAC[0], lbl_80209CB0[0], lbl_80209CB4[0]);
        p[0x90]++;
    case 1:
        if (fn_800D7A54(actor)) {
            do {
*(float*)(player + 0x70) = *(float*)(player + 0x184) = lbl_80209CB8[0];
            *(float*)(player + 0x188) = lbl_80209CBC[0];
            *(float*)(player + 0x18c) = lbl_80209CC0[0];
            fn_800F93A4(player, 6, 0, 0, 6);
            *(float*)(player + 0x7ec) = lbl_80209CC4[0];
            *(unsigned int*)(player + 0x7a8) |= 0x20;
            *(unsigned int*)(lbl_803381B0 + 0xa80) |= 0xc0000;
            *(unsigned int*)(player + 0x8c) &= ~0x1000u;
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_8012A1C0(0);
} while (0);
            asm("" : "+m"(p[0x90]));
            *(short*)(p + 0x9c) = 0;
            p[0x90]++;
        }
        break;
    case 2:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            *(short*)(p + 0x9c) = 0;
            p[0x90]++;
        }
        break;
    case 3:
        if (++*(short*)(p + 0x9c) > 30) {
            fn_8012A5D0(0, lbl_80209CC8[0]);
            fn_8012A368(0);
            *(unsigned int*)(player + 0x7a8) &= ~0x20u;
            *(unsigned int*)(lbl_803381B0 + 0xa80) &= ~0xc0000u;
            object = fn_8019D610(*(void**)(player + 0x84), 4);
            screen = lbl_80338248;
            *(unsigned int*)screen |= 1;
            position = *(struct Position*)(object + 0xa0);
            fn_8019D768((float*)&position, (float*)(screen + 4));
            *(unsigned int*)(lbl_803381B0 + 0xa98) |= 0x40;
            p[0x90]++;
            *(short*)(p + 0x9c) = 0;
        }
        break;
    case 4:
        if (*(float*)(player + 0x7ec) > lbl_80209CB8[0])
            *(float*)(player + 0x7ec) += lbl_80209CCC[0];
        else
            *(float*)(player + 0x7ec) += lbl_80209CD0[0];
        *(float*)(player + 0x18c) += lbl_80209CD4[0];
        if (*(float*)(player + 0x188) <= lbl_80209CD8[0]) {
            fn_800F93A4(player, 1, 0, 0, 6);
            *(short*)(p + 0x9c) = 0;
            p[0x90]++;
        }
        break;
    case 5:
        if ((*(short*)(p + 0x9c))++ > 2) {
            register unsigned char* context asm("r11");
            {
                unsigned char* action_player = player;
                register int arg5 asm("r5") = 0;
                register int arg6 asm("r6") = 1;
                register int arg7 asm("r7") = 10;
                asm("" : "+r"(action_player) : "r"(arg5), "r"(arg6), "r"(arg7));
                fn_800F93A4(action_player, 0x51, 0, 1, 10);
            }
            {
fn_8018996C(player, 0);
            context = lbl_803381B0;
            *(unsigned int*)lbl_80338248 &= ~1u;
            *(unsigned int*)(context + 0xa98) |= 0x100;
            *(unsigned int*)(player + 0x8c) |= 0x1000;
            *(unsigned int*)(context + 0xa98) &= ~0x40u;
            object = fn_8019D610(*(void**)(player + 0x84), 2);
            fn_800050EC(0, 0, 0);
            fn_80005078(*(float*)(object + 0xa0), *(float*)(object + 0xa4), *(float*)(object + 0xa8),
                *(float*)(lbl_803381B0 + 0x19e8), *(float*)(lbl_803381B0 + 0x19ec), *(float*)(lbl_803381B0 + 0x19f0));
            context = lbl_803381B0;
            *(float*)(context + 0x1bfc) = lbl_80209CDC[0];
            *(float*)(context + 0x1c00) = lbl_80209CDC[0];
            p[0x90]++;
            *(short*)(p + 0x9c) = 0;
}
        }
        break;
    case 6:
        object = fn_8019D610(*(void**)(player + 0x84), 2);
        context = lbl_803381B0;
        *(float*)(context + 0x1af4) = *(float*)(object + 0xa0);
        *(float*)(context + 0x1af8) = *(float*)(object + 0xa4);
        *(float*)(context + 0x1afc) = *(float*)(object + 0xa8);
        *(float*)(context + 0x1b28) -= lbl_80209CE0[0];
        if (*(float*)(context + 0x1b28) <= lbl_80209CC4[0])
            *(float*)(context + 0x1b28) = lbl_80209CC4[0];
        if (++*(short*)(p + 0x9c) > 60) {
            p[0x90]++;
            *(short*)(p + 0x9c) = 0;
        }
    case 7:
        if (fn_8012A650()) p[0x90] = 100;
        break;
    case 100:
        fn_8012A548(0, 0);
        p[0x90]++;
        break;
    case 101:
        if (fn_8012A584(0, 0) && !fn_8018AF60(actor, 4)) {
            fn_8012A4FC(0, 0);
            fn_8018AB50(player, 1, lbl_80209CE4[0], lbl_80209CE8[0], lbl_80209CB8[0]);
            fn_8018A744(actor, 4);
            p[0x90]++;
        }
        break;
    case 102:
        if (fn_8012A4B0()) fn_8019CF9C(actor);
        break;
    }
}

extern void fn_8018A220(int, int, int, float, float, float);

void fn_8015C558(void* actor)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x08000000) == 0 &&
        *(int*)(lbl_803381B0 + 0xab0) < 0) {
        fn_8018A220(3, 1, 1, 0.0f, -941.0f, 4000.0f);
    }
}

extern void fn_8018A220(int, int, int, float, float, float);

void fn_8015C5B8(void* actor)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x08000000) == 0) {
        fn_8018A220(3, 2, 1, 3.1415927f, 1300.0f, 200.0f);
    }
}

extern double func_801B5398(double);

void fn_8015C60C(void* actor)
{
    unsigned char* p = actor;
    unsigned char* state;
    switch (p[0x90]) {
    case 0:
        p[0x90]++;
        break;
    case 1:
        *(float*)(p + 0xa4) += 0.01f;
        if (*(float*)(p + 0xa4) > 6.2831855f) {
            *(float*)(p + 0xa4) -= 6.2831855f;
        }
        state = lbl_803381B0;
        *(float*)(state + 0x1b20) = func_801B5398(*(float*)(p + 0xa4)) / 20.0;
        break;
    }
}

void fn_8015C6A4(void* actor)
{
    unsigned char* p = actor;
    switch (p[0x90]) {
    case 0:
        p[0x90]++;
        break;
    case 1:
        if (*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x08000000) {
            break;
        }
        if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x08000000) {
            break;
        }
        if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x10000000) {
            *(float*)(p + 0xa4) += 0.01f;
            if (*(float*)(p + 0xa4) > 6.2831855f) {
                *(float*)(p + 0xa4) -= 6.2831855f;
            }
            {
                unsigned char* state = lbl_803381B0;
                *(float*)(state + 0x1b20) = func_801B5398(*(float*)(p + 0xa4)) / 5.0;
            }
        } else {
            *(float*)(p + 0xa4) += 0.01f;
            if (*(float*)(p + 0xa4) > 6.2831855f) {
                *(float*)(p + 0xa4) -= 6.2831855f;
            }
            {
                unsigned char* state = lbl_803381B0;
                *(float*)(state + 0x1b20) = func_801B5398(*(float*)(p + 0xa4)) / 20.0;
            }
        }
        break;
    }
}

void fn_8015C7A4(void* actor)
{
    extern int fn_80005378(int, int, float);
    unsigned char* p = actor;
    unsigned char* state;
    switch (p[0x90]) {
    case 0:
        fn_80005378(1, -1, 2.0f);
        p[0x90]++;
        break;
    case 1:
        *(float*)(p + 0xa4) += 0.01f;
        if (*(float*)(p + 0xa4) > 6.2831855f) {
            *(float*)(p + 0xa4) -= 6.2831855f;
        }
        state = lbl_803381B0;
        *(float*)(state + 0x1b20) = func_801B5398(*(float*)(p + 0xa4)) / 5.0;
        break;
    }
}

void fn_8015C854(void* actor)
{
}

extern void (*lbl_802438D4[])(void* actor);

void fn_8015C858(void* actor)
{
    lbl_802438D4[((unsigned char*)actor)[0x90]](actor);
}

void fn_8015C890(void* actor)
{
    extern void* fn_8000583C(unsigned int, float, float, float, float, float);
    unsigned char* event = actor;
    unsigned char* object;
    unsigned int* camera;
    if (event[0x91] == 0) {
        object = fn_800F47C8(-1, 0x40007, 0xd3, 0, 0.0f, 255,
                            100.0f, 955.0f, 9790.0f, 0x1000202, 0);
        *(void**)(event + 0xd8) = object;
        camera = fn_8000583C(0, *(float*)(object + 0x18c), 1000.0f, 1000.0f,
                            *(float*)(object + 0x188) + 500.0f,
                            *(float*)(object + 0x188) - 500.0f);
        *(void**)(object + 0x780) = camera;
        *(float*)(object + 0xa4) = *(float*)(object + 0x188);
        fn_800F47C8(-1, 0x40007, 0x94, 0, 0.0f, 255,
                    100.0f, 955.0f, 9790.0f, 0x1000202, 0);
        if (*(int*)(lbl_803381B0 + 0x144) < 0) {
            *(float*)(object + 0x188) += 450.0f;
            **(unsigned int**)(object + 0x780) &= ~2u;
        }
        event[0x91] = 0;
        event[0x90]++;
    }
    if (*(int*)(lbl_803381B0 + 0x144) < 0) {
        fn_8019CF9C(actor);
    }
}

void fn_8015C9E0(void* actor)
{
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void*, int, int);
    extern const float lbl_80209D64[], lbl_80209D68[], lbl_80209D6C[];
    extern const float lbl_80209D70[], lbl_80209D74[], lbl_80209D78[], lbl_80209D7C[];
    extern const float lbl_80209D80[], lbl_80209D84[], lbl_80209D88[];
    extern const float lbl_80209D8C[], lbl_80209D90[];
    unsigned char* event = actor;
    unsigned char* object = *(unsigned char**)(event + 0xd8);
    switch (event[0x91]) {
    case 0:
        if (*(int*)(lbl_803381B0 + 0x144) < 0 &&
            (*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x400)) {
            *(float*)(event + 0xa4) = lbl_80209D64[0];
            event[0x91]++;
        }
        break;
    case 1:
        fn_8018A344(3, 3);
        fn_8009FEC0(0xd3, 4, 6);
        fn_8009FEC0(0x94, 4, 6);
        fn_8009FEC0(0xb8, 3, 6);
        *(unsigned int*)(lbl_803381B0 + 0xa80) |= 0xc0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80209D68[0], lbl_80209D6C[0], lbl_80209D70[0],
                    lbl_80209D74[0], lbl_80209D78[0], lbl_80209D7C[0]);
        fn_80129E1C(object, 0, 5);
        *(float*)(event + 0xa4) = lbl_80209D64[0];
        event[0x91]++;
        break;
    case 2:
        *(float*)(object + 0x188) += lbl_80209D80[0];
        if (*(float*)(object + 0x188) >= *(float*)(object + 0xa4) + lbl_80209D84[0]) {
            *(float*)(object + 0x188) = *(float*)(object + 0xa4) + lbl_80209D84[0];
            fn_80005378(2, 20, lbl_80209D88[0]);
            fn_80129E1C(object, 2, 5);
            *(float*)(event + 0xa4) = lbl_80209D64[0];
            event[0x91]++;
        }
        break;
    case 3:
        *(float*)(event + 0xa4) += lbl_80209D8C[0];
        if (*(float*)(event + 0xa4) >= lbl_80209D90[0]) {
            **(unsigned int**)(object + 0x780) &= ~2u;
            fn_8018A744(actor, 0);
            fn_8019CF9C(actor);
        }
        break;
    }
}

void fn_8015CBD0(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void* fn_800E99CC(void*, void*, int);
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern int fn_80129E1C(void*, int, int);
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    float step = *(float*)(lbl_803381B0 + 0x52484);
    unsigned char* platform = *(unsigned char**)(p + 0xe0);
    unsigned char* gate = *(unsigned char**)(p + 0xd8);
    unsigned char* other = *(unsigned char**)(p + 0xdc);
    int state = p[0x91];
    int contact;
    float t, target;
    switch (state) {
    case 0:
        gate = fn_800F47C8(-1, 0x40007, 0xd3, 0, 0.0f, 255,
            100.0f, 955.0f, 9510.0f, 0x1000202, 0);
        *(void**)(p + 0xd8) = gate;
        if (gate) {
            *(float*)(gate + 0xa4) = *(float*)(gate + 0x188);
        }
        fn_800F47C8(-1, 0x40007, 0x94, 0, 0.0f, 255,
            100.0f, 955.0f, 9510.0f, 0x1000202, 0);
        other = fn_8009F3C4(-1, 0x6b707, 0x8a, 0, 0.0f, 255,
            0.0f, 880.0f, 9228.0f, 0x202, 255, 0);
        *(void**)(p + 0xdc) = other;
        *(unsigned int*)(other + 0x8c) &= ~0x1000u;
        platform = fn_8009F3C4(-1, 0x6b707, 0xb8, 0, 0.0f, 255,
            0.0f, 720.0f, 9320.0f, 0x202, 255, 0);
        *(void**)(p + 0xe0) = platform;
        *(short*)(p + 0x9c) = 0;
        p[0x91]++;
        break;
    case 1:
        if (*(float*)(other + 0x188) >= 1000.0f) {
            *(float*)(other + 0x18c) = *(float*)(other + 0x9ec) = 9150.0f;
            *(float*)(other + 0x9e0) = 0.0f;
        }
        if (*(float*)(other + 0x188) < 1000.0f && *(float*)(other + 0x188) > 900.0f) {
            t = (*(float*)(other + 0x188) - 900.0f) / 100.0f;
            *(float*)(other + 0x9ec) = t * -78.0f + 9228.0f;
            *(float*)(other + 0x9e0) = t * -100.0f + 100.0f;
        }
        if (*(float*)(other + 0x188) <= 900.0f) {
            *(float*)(other + 0x9ec) = 9228.0f;
            *(float*)(other + 0x9e0) = 100.0f;
        }
        contact = 0;
        if ((*(unsigned int*)(other + 0x174) & 0x100000) &&
            fn_800E99CC(*(void**)(platform + 0x304), other, 0)) contact = 1;
        if ((*(unsigned int*)(player + 0x174) & 0x100000) &&
            fn_800E99CC(*(void**)(platform + 0x304), player, 0)) contact = 1;
        if (contact) {
            *(float*)(platform + 0x188) -= step * 0.4f;
        } else {
            *(float*)(platform + 0x188) += step * 0.4f;
        }
        if (*(float*)(platform + 0x188) < 710.0f) {
            unsigned char* context = lbl_803381B0;
            *(float*)(platform + 0x188) = 710.0f;
            if (!(*(unsigned int*)(context + 0xa90) & 0x20000000)) {
                fn_80005378(2, 10, 10.0f);
                fn_80129D10(1, 5);
            }
            *(unsigned int*)(lbl_803381B0 + 0xa90) |= 0x20000000;
        } else *(unsigned int*)(lbl_803381B0 + 0xa90) &= ~0x20000000u;
        if (*(float*)(platform + 0x188) > 720.0f) *(float*)(platform + 0x188) = 720.0f;
        if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x20000000) {
            target = *(float*)(gate + 0xa4) + 450.0f;
            if (*(float*)(gate + 0x188) != target) {
                *(float*)(gate + 0x188) += step * 10.0f;
                if (*(float*)(gate + 0x188) >= target) {
                    *(float*)(gate + 0x188) = target;
                    fn_80005378(2, 20, 20.0f);
                    fn_80129E1C(gate, 2, 5);
                }
            }
            if (*(short*)(p + 0x9c) != 1) fn_80129E1C(gate, 0, 5);
            *(short*)(p + 0x9c) = 1;
        } else {
            float current = *(float*)(gate + 0x188);
            target = *(float*)(gate + 0xa4);
            if (current != target) {
                *(float*)(gate + 0x188) = current - step * 30.0f;
                if (*(float*)(gate + 0x188) <= target) {
                    *(float*)(gate + 0x188) = target;
                    fn_80005378(2, 20, 20.0f);
                    fn_80129E1C(gate, 2, 5);
                }
            }
            if (*(short*)(p + 0x9c) != 0) fn_80129E1C(gate, 0, 5);
            *(short*)(p + 0x9c) = 0;
        }
        break;
    }
}

extern unsigned char lbl_80243FE0[];
extern unsigned char lbl_80243FB0[];
extern unsigned char lbl_80243D2C[];
extern unsigned char lbl_80243CFC[];

void fn_8015D050(void* actor)
{
    if (*(unsigned int*)(lbl_803381B0 + 0x124) & 0x40) {
        fn_8018D1FC(actor, 6, lbl_80243FE0, lbl_80243FB0, 0);
    } else {
        fn_8018D1FC(actor, 6, lbl_80243D2C, lbl_80243CFC, 0);
    }
}

extern unsigned char lbl_80244030[];
extern unsigned char lbl_80244028[];

void fn_8015D0B8(void* actor)
{
    fn_8018D1FC(actor, 1, lbl_80244030, lbl_80244028, 1);
}

extern void fn_8019CE70(void* entry);
extern void* fn_800DF83C(void* data, void* object, int index);
extern void fn_801C85D8(float* matrix, char axis, float angle);

void fn_8015D0F0(void* actor)
{
    unsigned char* p = actor;
    unsigned char* state;
    void* entry;
    switch (p[0x90]) {
    case 0:
        if (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x20000000u) {
            *(unsigned int*)(lbl_803381B0 + 0x144) |= 0x80000000u;
        }
        if (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x40000000u) {
            fn_8019CE70(*(void**)(lbl_803381B0 + 0x1dd4));
            entry = fn_800DF83C(*(void**)(lbl_803381B0 + 0x1e30), 0, -2);
            state = lbl_803381B0;
            *(void**)(state + 0x1dd4) = entry;
            fn_801C85D8((float*)(state + 0x1dfc), 'z', 3.1415927f);
        }
        p[0x90]++;
        break;
    case 1:
        if (*(int*)(lbl_803381B0 + 0x144) < 0) {
            *(unsigned int*)(lbl_803381B0 + 0x128) |= 0x20000000u;
        }
        break;
    }
}

void fn_8015D1C0(void* actor)
{
    extern void fn_800D75D4(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* other = *(unsigned char**)(lbl_803381B0 + 4);
    unsigned char* end = *(unsigned char**)(lbl_803381B0 + 4) +
                         *(unsigned int*)(lbl_803381B0 + 0x38) * 0x1270;
    void* entry;
    for (; other < end; other += 0x1270) {
        if (other[0x94] == 0x51) break;
    }
    switch (p[0x90]) {
    case 0:
        if (other && *(int*)(lbl_803381B0 + 0xa90) < 0) {
            *(unsigned int*)(other + 0xa14) &= ~0x400000u;
            fn_800D75D4(13);
            fn_80129D10(1, 7);
            fn_8018A344(1, 3);
            fn_8009FEC0(0x51, 3, 6);
            fn_8009FEC0(0x6b, 4, 6);
            fn_80004FF8(0.0f, 0.0f, -750.0f,
                        0.148353f, -0.7853982f, 540.0f);
            fn_800050EC(0, 0, 0);
            *(unsigned int*)(player + 0x7a8) |= 0x20;
            *(float*)(player + 0x188) = -60.0f;
            *(float*)(player + 0x18c) = 3350.0f;
            fn_800F93A4(player, 5, 0, 0, 0);
            if (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x40000000u) {
                *(float*)(p + 0xa8) = 3.1415927f;
            } else {
                *(float*)(p + 0xa8) = 0.0f;
            }
            p[0x90]++;
        }
        break;
    case 1:
        if (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x40000000u) {
            *(float*)(p + 0xa8) -= 0.017453292f;
            *(float*)(other + 0x74) -= 0.034906585f;
            *(float*)(other + 0x198) -= 0.034906585f;
            if (*(float*)(p + 0xa8) <= 0.0f) {
                *(float*)(p + 0xa8) = 0.0f;
                p[0x90]++;
            }
        } else {
            *(float*)(p + 0xa8) += 0.017453292f;
            *(float*)(other + 0x74) += 0.034906585f;
            *(float*)(other + 0x198) += 0.034906585f;
            if (*(float*)(p + 0xa8) >= 3.1415927f) {
                *(float*)(p + 0xa8) = 3.1415927f;
                p[0x90]++;
            }
        }
        fn_801C85D8((float*)(lbl_803381B0 + 0x1dfc), 'z', *(float*)(p + 0xa8));
        break;
    case 2:
        if (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x40000000u) {
            fn_8019CE70(*(void**)(lbl_803381B0 + 0x1dd4));
            entry = fn_800DF83C(*(void**)(lbl_803381B0 + 0x1e2c), 0, -2);
            {
                unsigned char* state = lbl_803381B0;
                *(void**)(state + 0x1dd4) = entry;
                fn_801C85D8((float*)(state + 0x1dfc), 'z', 0.0f);
            }
            *(float*)(player + 0x18c) = 3350.0f;
            *(float*)(player + 0x2d4) = *(float*)(player + 0x188) = -141.0f;
        } else {
            fn_8019CE70(*(void**)(lbl_803381B0 + 0x1dd4));
            entry = fn_800DF83C(*(void**)(lbl_803381B0 + 0x1e30), 0, -2);
            {
                unsigned char* state = lbl_803381B0;
                *(void**)(state + 0x1dd4) = entry;
                fn_801C85D8((float*)(state + 0x1dfc), 'z', 3.1415927f);
            }
            *(float*)(player + 0x18c) = 3340.0f;
            *(float*)(player + 0x2d4) = *(float*)(player + 0x188) = -461.0f;
        }
        fn_800067D0(*(signed char*)(player + 0x794), *(unsigned int*)(player + 0x8c) & 0x80000u,
                    player + 0x184, player + 0x190, 0, player + 0x60, 0, 0);
        fn_800FE8C0(player, 1, 0);
        fn_80129D10(1, 8);
        fn_8018A744(actor, 0);
        {
            unsigned char* state = lbl_803381B0;
            *(unsigned int*)(state + 0x128) ^= 0x40000000u;
            *(unsigned int*)(state + 0xa90) &= 0x7fffffffu;
            p[0x90] = 0;
        }
        break;
    }
}

extern void fn_8018A220(int, int, int, float, float, float);

void fn_8015D554(void* actor)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0xA70) & 0x08000000) == 0) {
        fn_8018A220(3, 0, 1, 3.1415927f, 2200.0f, 9810.0f);
    }
}

extern void fn_8018A220(int, int, int, float, float, float);

void fn_8015D5A8(void* actor)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0xa70) & 0x08000000) == 0) {
        fn_8018A220(3, 3, 1, 3.1415927f, -2399.0f, 9550.0f);
    }
}

extern void* fn_8009F844(int id);
extern unsigned char lbl_8024409C[];
extern unsigned char lbl_80244094[];

void fn_8015D5FC(void* actor)
{
    if (fn_8009F844(0x51) == 0 &&
        (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x10000000u)) {
        fn_8018D1FC(actor, 1, lbl_8024409C, lbl_80244094, 0);
    }
}

extern unsigned char lbl_802440DC[];
extern unsigned char lbl_802440D4[];

void fn_8015D664(void* actor)
{
    fn_8018D1FC(actor, 1, lbl_802440DC, lbl_802440D4, 1);
}

void fn_8015D69C(void* actor)
{
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_8009F65C(int);
    extern void fn_800FE8D8(void*, int, int, int, int);
    unsigned char* p = actor;
    unsigned char* other;
    unsigned char* context;
    switch (p[0x90]) {
    case 0:
        if (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x20000000u) {
            fn_8019CF9C(actor);
            break;
        }
        if (*(unsigned int*)(lbl_803381B0 + 0xab0) & 0x20000000u) {
            fn_8018A344(3, 3);
            fn_8009FEC0(8, 3, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(-3.54f, -31.38f, 272.93f,
                        -0.06f, 3.8f, 490.0f);
            fn_8009F65C(1);
            fn_8009F3C4(-1, 0x6b707, 8, 0, 3.1415927f, 255,
                        0.0f, -141.0f, 4300.0f, 0x202, 255, 0);
            fn_8009F3C4(-1, 0x6b707, 8, 0, 3.1415927f, 255,
                        0.0f, -141.0f, 4500.0f, 0x202, 255, 0);
            for (other = *(unsigned char**)(lbl_803381B0 + 4);
                 other < *(unsigned char**)(lbl_803381B0 + 4) + *(unsigned int*)(lbl_803381B0 + 0x38) * 0x1270;
                 other += 0x1270) {
                if (other[0x94] == 8) fn_800FE8D8(other, 6, 0, 0, 0);
            }
            *(short*)(p + 0x9c) = 0;
            p[0x90]++;
        }
        break;
    case 1:
        if ((*(short*)(p + 0x9c))++ > 20) {
            context = lbl_803381B0;
            *(unsigned int*)(context + 0xc5c) |= 0x80000000u;
            other = *(unsigned char**)(context + 4);
            if (other < *(unsigned char**)(context + 4) + *(unsigned int*)(context + 0x38) * 0x1270) {
                do {
                    if (other[0x94] == 8) fn_800FE8D8(other, 1, 12, 2, 0);
                    other += 0x1270;
                } while (other < *(unsigned char**)(lbl_803381B0 + 4) + *(unsigned int*)(lbl_803381B0 + 0x38) * 0x1270);
            }
            *(short*)(p + 0x9c) = 0;
            p[0x90]++;
        }
        break;
    case 2:
        if ((*(short*)(p + 0x9c))++ > 60) {
            fn_8018A744(actor, 0);
            fn_8019CF9C(actor);
        }
        break;
    }
}

extern void fn_8019CF9C(void* actor);
extern void (*lbl_802440E8[])(void* actor);

void fn_8015D92C(void* actor)
{
    if (*(unsigned int*)(lbl_803381B0 + 0x128) & 0x10000000) {
        fn_8019CF9C(actor);
    } else {
        lbl_802440E8[((unsigned char*)actor)[0x90]](actor);
    }
}

extern void fn_8018A344(int, int);
extern int fn_80129D10(int, int);

void fn_8015D97C(void* actor)
{
    fn_8018A344(1, 0);
    fn_80129D10(1, 12);
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_8015D9C4(void* actor)
{
    struct Position { float x,y,z; };
    extern const struct Position lbl_80209E5C[],lbl_80209E68[];
    extern const float lbl_80209E74[],lbl_80209E78[];
    extern void fn_800FE8C0(void*,int,int);
    extern void fn_8018A744(void*,int);
    extern void fn_800D7704(void*,void*,int,int);
    extern void* fn_8009F844(int);
    extern void fn_800D79D8(void);
    struct Position first = lbl_80209E5C[0];
    struct Position second = lbl_80209E68[0];
    unsigned char* p=actor;
    unsigned char* object;
    switch (p[0x91]) {
    case 0:
        fn_800FE8C0(*(void**)(p+0xd8),1,0);
        fn_8018A744(actor,1);
        p[0x91]++;
        break;
    case 1: {
        struct Position a=second,b=first;
        fn_800D7704(&a,&b,1,1);
        p[0x91]++;
        break;
    }
    case 2:
        if (!fn_8009F844(0xb)) p[0x91]++;
        break;
    case 3:
        object=fn_8009F844(0x51);
        if (object) {
            *(float*)(object+0x9d4)=lbl_80209E74[0];
            *(float*)(object+0x9d8)=lbl_80209E78[0];
        }
        fn_800D79D8();
        p[0x91]++;
        break;
    case 4:
        if (*(unsigned int*)(lbl_803381B0+0x128)&0x40000000) {
            object=fn_8009F844(0x51);
            if (object) {
                *(unsigned int*)(lbl_803381B0+0x128)|=0x10000000;
                fn_800FE8C0(object,1,0);
                object[0x9a]=0x51;
                fn_8019CF9C(actor);
            }
        }
        break;
    }
}

void fn_8015DB74(void* actor)
{
    struct Vector { float x, y, z; };
    extern const struct Vector lbl_80209E7C, lbl_80209E88;
    extern const float lbl_80209E94[], lbl_80209E98[], lbl_80209E9C[];
    extern const float lbl_80209EA0[], lbl_80209EA4[], lbl_80209EA8[];
    extern const float lbl_80209EAC[], lbl_80209EB0[], lbl_80209EB4[];
    extern const float lbl_80209EB8[], lbl_80209EBC[], lbl_80209EC0[];
    extern const float lbl_80209EC4[], lbl_80209EC8[], lbl_80209ECC[];
    extern const float lbl_80209ED0[], lbl_80209ED4[], lbl_80209ED8[];
    extern const float lbl_80209EDC[], lbl_80209EE0[];
    extern void fn_800050EC(int, int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern void fn_800FE8D8(void*, int, int, int, int);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    struct Vector first = lbl_80209E7C;
    struct Vector second = lbl_80209E88;
    unsigned char* p = actor;
    unsigned char* light = *(unsigned char**)(lbl_803381B0 + 0x18);
    unsigned char* object = *(unsigned char**)(p + 0xd8);
    unsigned char* other;
    switch (p[0x91]) {
    case 0:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_80209E94[0], lbl_80209E98[0], lbl_80209E9C[0],
                    lbl_80209EA0[0], lbl_80209EA4[0], lbl_80209EA8[0]);
        *(float*)(p + 0xa4) = lbl_80209EAC[0];
        p[0x91]++;
        break;
    case 1:
        *(float*)(p + 0xa4) -= lbl_80209EB0[0];
        if (*(float*)(p + 0xa4) < lbl_80209EB4[0] && !object) {
            *(void**)(p + 0xd8) = fn_8009F3C4(-1, 0x6b707, 0xb, 0, lbl_80209EB8[0], 255,
                         lbl_80209EB4[0], lbl_80209EBC[0], lbl_80209EC0[0], 0x2100201, 255, 0);
            if (*(void**)(p + 0xd8)) {
                other = fn_8009F844(0x51);
                if (other) {
                    *(float*)(other + 0x78) = *(float*)(other + 0x7c) = *(float*)(other + 0x80) = lbl_80209EC4[0];
                    *(float*)(other + 0x9d4) = lbl_80209EC8[0];
                    *(float*)(other + 0x9d8) = lbl_80209ECC[0];
                    *(float*)(other + 0x9e0) = lbl_80209ED0[0];
                    *(float*)(other + 0xa4) = lbl_80209EB0[0];
                    *(short*)(other + 0x9c) = 0;
                    *(short*)(other + 0x9e) = -1;
                    *(struct Vector*)(other + 0x7ac) = first;
                    *(struct Vector*)(other + 0x7b8) = second;
                    *(unsigned int*)(other + 0xa14) |= 0x800000;
                }
                object = *(unsigned char**)(p + 0xd8);
                p[0x91]++;
                *(float*)(p + 0xa4) = lbl_80209ED4[0];
                fn_800FE8D8(object, 1, 2, 4, 0);
                *(float*)(light + 0x18) = lbl_80209ED8[0];
            }
        }
        break;
    case 2:
        *(float*)(object + 0x7ec) = lbl_80209EDC[0];
        *(float*)(object + 0x7f0) = lbl_80209EE0[0];
        p[0x91]++;
        break;
    case 3:
        if (*(float*)(object + 0x188) == *(float*)(object + 0x2d4)) {
            fn_800FE8C0(object, 6, 0);
            p[0x91]++;
        }
        break;
    case 4:
        fn_800E348C(object, 0x27, 0, 0, 6);
        p[0x91]++;
        break;
    case 5:
        if (*(unsigned int*)(object + 0x174) & 0x10000) {
            p[0x91]++;
            fn_800FE8C0(p, 2, 0);
        }
        break;
    }
}

void fn_8015DE80(void* actor)
{
    typedef struct EntityLookupRecord {
        unsigned char before_flags[0x8c];
        unsigned int flags;
        unsigned char before_id[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    } EntityLookupRecord;
    extern EntityLookupRecord* findActiveEntityById(int id);
    extern void fn_8015E410(float* position);
    unsigned char* p = actor;
    unsigned char* context = lbl_803381B0;
    EntityLookupRecord *a, *b;
    float position[3];
    if (*(unsigned int*)(context + 0xa90) & 0x20000000u) return;
    switch (p[0x90]) {
    case 0:
        a = findActiveEntityById(1);
        b = findActiveEntityById(0x1af);
        if (a) {
            a->flags &= ~4u;
            *(unsigned int*)((unsigned char*)a + 0x7a8) &= ~0x40u;
        }
        if (b) {
            b->flags &= ~4u;
            *(unsigned int*)((unsigned char*)b + 0x7a8) &= ~0x40u;
        }
        a = findActiveEntityById(0x18e);
        b = findActiveEntityById(0x18f);
        if (a) *(float*)((unsigned char*)a + 0x7bc) = 180.0f;
        if (b) *(float*)((unsigned char*)b + 0x7bc) = 180.0f;
        *(unsigned int*)(lbl_803381B0 + 0xa90) &= ~0xc0000000u;
        p[0x90]++;
        break;
    case 1:
        if (*(unsigned int*)(context + 0xb4) % (unsigned int)(10.0f / *(float*)(context + 0x52478)) == 0) {
            position[0] = 600.0f;
            position[1] = -50.0f;
            position[2] = 1300.0f;
            fn_8015E410(position);
            position[0] = 1600.0f;
            position[1] = -50.0f;
            position[2] = 1300.0f;
            fn_8015E410(position);
        }
        break;
    }
}

void fn_8015E03C(void* actor)
{
    typedef struct EntityLookupRecord {
        unsigned char before_flags[0x8c];
        unsigned int flags;
        unsigned char before_id[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    } EntityLookupRecord;
    extern EntityLookupRecord* findActiveEntityById(int id);
    extern int fn_8018A114(float*, int);
    extern void fn_8015E5D8(void*);
    extern void fn_8018E1F4(void*, int);
    extern void fn_8015E410(float*);
    extern void fn_8012A710(int*, int, int, int, int);
    extern const float lbl_80209F08[], lbl_80209F18[], lbl_80209F1C[], lbl_80209F20[], lbl_80209F24[];
    unsigned char* p = actor;
    float position[3];
    void* objects[256];
    int first, second;
    int count;
    short i;
    EntityLookupRecord *a, *b;
    if (*(unsigned int*)(lbl_803381B0 + 0xa90) & 0x20000000u) return;
    switch (p[0x90]) {
    case 0:
        p[0x90]++;
        break;
    case 1:
        second = 0;
        count = fn_800EA708(objects, 0x20003, 0x80);
        first = 0;
        for (i = 0; i < count; i++) {
            unsigned char* object = objects[i];
            if (object[0x97] == 1 || object[0x97] == 3) {
                if (fn_8018A114((float*)(object + 0x19c), 1)) first = 1;
                if (fn_8018A114((float*)(object + 0x19c), 2)) second = 1;
                if (fn_8018A114((float*)(object + 0x19c), 1) ||
                    fn_8018A114((float*)(object + 0x19c), 2)) {
                    fn_8015E5D8(object);
                    if (object[0x97] == 1) fn_8018E1F4(object, 3);
                    if ((*(unsigned int*)(object + 0x94) & 0xff0000ffu) == 0x04000003u) fn_8018E1F4(object, 3);
                    if ((*(unsigned int*)(object + 0x94) & 0xff0000ffu) == 0xb5000003u) fn_8018E1F4(object, 3);
                }
            }
        }
        if (*(unsigned int*)(lbl_803381B0 + 0xb4) % (unsigned int)(lbl_80209F08[0] / *(float*)(lbl_803381B0 + 0x52478)) == 0) {
            if (first) {
                position[0] = lbl_80209F18[0];
                position[1] = lbl_80209F1C[0];
                position[2] = lbl_80209F20[0];
                fn_8015E410(position);
                fn_8012A710((int*)(p + 0x1c4), 1, 16, 0, 0);
            }
            if (second) {
                position[0] = lbl_80209F24[0];
                position[1] = lbl_80209F1C[0];
                position[2] = lbl_80209F20[0];
                fn_8015E410(position);
                fn_8012A710((int*)(p + 0x1c4), 1, 16, 0, 0);
            }
        }
        a = findActiveEntityById(1);
        b = findActiveEntityById(0x1af);
        if (a) ((unsigned char*)a)[0x277] = first ? 255 : 96;
        if (b) ((unsigned char*)b)[0x277] = second ? 255 : 96;
        if (*(unsigned int*)(lbl_803381B0 + 0xb4) % (unsigned int)(lbl_80209F08[0] / *(float*)(lbl_803381B0 + 0x52478)) >=
            (unsigned int)(lbl_80209F08[0] / *(float*)(lbl_803381B0 + 0x52478)) / 2) {
            if (a) a->flags |= 4;
            if (b) b->flags |= 4;
        } else {
            if (a) a->flags &= ~4u;
            if (b) b->flags &= ~4u;
        }
        break;
    }
}

void fn_8015E410(float* input)
{
    extern int fn_8019D630(void);
    extern void* fn_800C513C(int, int, float*);
    extern void fn_800C52FC(void*, unsigned int, unsigned int, int, float, int, float, float, float);
    float position[3];
    unsigned char* effect;
    position[0] = input[0] + ((signed char)fn_8019D630() * 2) % 400;
    position[1] = input[1];
    position[2] = input[2] + ((signed char)fn_8019D630() * 2) % 400;
    effect = fn_800C513C(0x248, 0, position);
    if (effect) {
        fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.96f, 0, 9.0f, 0.0f, 0.0f);
        *(unsigned int*)(effect + 0x10c) = 0x01040100;
        *(unsigned int*)(effect + 0xd0) |= 0x80;
        *(float*)(effect + 0x74) = 1.5707964f;
        *(float*)(effect + 0x78) = (fn_8019D630() * 2 % 360) * 3.1415927f / 180.0f;
        if (fn_8019D630() & 1) {
            *(unsigned int*)(effect + 0xd0) |= 4;
        }
    }
}

void fn_8015E5D8(void* actor)
{
    struct Position { float x, y, z; } position;
    extern int fn_8019D630(void);
    extern void* fn_800C513C(int, int, float*);
    extern void fn_800C52FC(void*, unsigned int, unsigned int, int, float, int, float, float, float);
    unsigned char* context = lbl_803381B0;
    unsigned char* effect;
    if (*(unsigned int*)(context + 0xb4) % (unsigned int)(3.0f / *(float*)(context + 0x52478)) == 0) {
        position = *(struct Position*)(*(unsigned char**)((unsigned char*)actor + 0x84) + 0xa0);
        position.x += (signed char)((signed char)fn_8019D630() % 60);
        position.y += (signed char)((signed char)fn_8019D630() % 60);
        position.z += (signed char)((signed char)fn_8019D630() % 60);
        effect = fn_800C513C(0x248, 0, (float*)&position);
        if (effect) {
            fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.96f, 0, (unsigned char)((unsigned int)fn_8019D630() % 6) + 3.0f, 0.0f, 0.0f);
            *(unsigned int*)(effect + 0x10c) = 0x01040100;
            *(float*)(effect + 0x78) = (fn_8019D630() * 2 % 360) * 3.1415927f / 180.0f;
            if (fn_8019D630() & 1) {
                *(unsigned int*)(effect + 0xd0) |= 4;
            }
        }
    }
}

void fn_8015E89C(void* actor) {
}

extern unsigned char lbl_802440FC[];
extern unsigned char lbl_802440F4[];

void fn_8015E8A0(void* actor)
{
    fn_8018D1FC(actor, 1, lbl_802440FC, lbl_802440F4, 0);
}

extern unsigned char lbl_8024413C[];
extern unsigned char lbl_80244134[];

void fn_8015E8D8(void* actor)
{
    fn_8018D1FC(actor, 1, lbl_8024413C, lbl_80244134, 1);
}

void fn_8015E910(void* actor)
{
    struct StageCueActor;
    struct Position { float x, y, z; } position;
    extern int fn_8018ADAC(void*, int);
    extern int fn_8018AF60(void*, int);
    extern void fn_801894D8(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018A6A0(void*, int, float, float, float, float, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void* fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor*, int*);
    extern void fn_8012A368(int);
    extern void fn_8018996C(void*, int);
    extern void fn_80192640(float*, float);
    extern void* fn_8019D610(void*, int);
    extern void fn_8019D768(float*, float*);
    extern int fn_80005378(int, int, float);
    extern void fn_8018B3E4(int, int, int, int);
    extern void fn_8012A5D0(int, float);
    extern int fn_8012A650(void);
    extern void fn_801920D0(int, void*, unsigned int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void*, int, float, float, float);
    extern unsigned char lbl_80244148[], lbl_80244160[];
    extern const float lbl_80209F70[];
    extern const float lbl_80209F74[];
    extern const float lbl_80209F78[];
    extern const float lbl_80209F7C[];
    extern const float lbl_80209F80[];
    extern const float lbl_80209F84[];
    extern const float lbl_80209F88[];
    extern const float lbl_80209F8C[];
    extern const float lbl_80209F90[];
    extern const float lbl_80209F94[];
    extern const float lbl_80209F98[];
    extern const float lbl_80209F9C[];
    extern const float lbl_80209FA0[];
    extern const float lbl_80209FA4[];
    extern const float lbl_80209FA8[];
    extern const float lbl_80209FAC[];
    extern const float lbl_80209FB0[];
    extern const float lbl_80209FB4[];
    extern const float lbl_80209FB8[];
    extern const float lbl_80209FBC[];
    extern const float lbl_80209FC0[];
    extern const float lbl_80209FC4[];
    extern const float lbl_80209FC8[];
    extern const float lbl_80209FCC[];
    extern const float lbl_80209FD0[];
    extern const float lbl_80209FD4[];
    extern const float lbl_80209FD8[];
    extern const float lbl_80209FDC[];
    extern const float lbl_80209FE0[];
    extern const float lbl_80209FE4[];
    extern const float lbl_80209FE8[];
    extern const float lbl_80209FEC[];
    extern const float lbl_80209FF0[];
    extern const float lbl_80209FF4[];
    extern const float lbl_80209FF8[];
    extern const float lbl_80209FFC[];
    extern const float lbl_8020A000[];
    extern const float lbl_8020A010[];
    extern const float lbl_8020A014[];
    extern const float lbl_8020A018[];
    extern const float lbl_8020A01C[];
    extern const float lbl_8020A020[];
    extern const float lbl_8020A024[];
    extern const float lbl_8020A028[];
    extern const float lbl_8020A02C[];
    extern const float lbl_8020A030[];
    extern const float lbl_8020A034[];
    extern const float lbl_8020A038[];
    extern const float lbl_8020A03C[];
    extern const float lbl_8020A040[];
    extern const float lbl_8020A044[];
    extern const float lbl_8020A048[];
    extern const float lbl_8020A04C[];
    extern const float lbl_8020A050[];
    extern const float lbl_8020A054[];
    extern const float lbl_8020A058[];
    extern const float lbl_8020A05C[];
    extern const float lbl_8020A060[];
    extern const float lbl_8020A064[];
    extern const float lbl_8020A068[];
    extern const float lbl_8020A06C[];
    extern const float lbl_8020A070[];
    extern const float lbl_8020A074[];
    extern const float lbl_8020A078[];
    extern const float lbl_8020A07C[];
    extern const float lbl_8020A080[];
    extern const float lbl_8020A084[];
    extern const float lbl_8020A088[];
    extern const float lbl_8020A08C[];
    extern const float lbl_8020A090[];
    extern const float lbl_8020A094[];
    extern const float lbl_8020A098[];
    extern const float lbl_8020A09C[];
    extern const float lbl_8020A0A0[];
    extern const float lbl_8020A0A4[];
    extern const float lbl_8020A0A8[];
    extern const float lbl_8020A0AC[];
    extern const float lbl_8020A0B0[];
    extern const float lbl_8020A0B4[];
    extern const float lbl_8020A0B8[];
    extern const float lbl_8020A0BC[];
    extern const float lbl_8020A0C0[];
    extern const float lbl_8020A0C4[];
    extern const float lbl_8020A0C8[];
    extern const float lbl_8020A0CC[];
    extern const float lbl_8020A0D0[];
    extern const float lbl_8020A0D4[];
    extern const float lbl_8020A0D8[];
    extern const float lbl_8020A0DC[];
    extern const float lbl_8020A0E0[];
    extern const float lbl_8020A0E4[];
    extern const float lbl_8020A0E8[];
    extern const float lbl_8020A0EC[];
    extern const float lbl_8020A0F0[];
    extern const float lbl_8020A0F4[];
    extern const float lbl_8020A0F8[];
    extern const float lbl_8020A0FC[];
    extern const float lbl_8020A100[];
    extern const float lbl_8020A104[];
    extern const float lbl_8020A108[];
    extern const float lbl_8020A10C[];
    extern const float lbl_8020A110[];
    extern const float lbl_8020A114[];
    extern const float lbl_8020A118[];
    unsigned char* node;
    unsigned char* p = actor;
    unsigned char* context = lbl_803381B0;
    unsigned char* object = (*(unsigned char**)(p + 0xd8));
    unsigned char* light = (*(unsigned char**)(context + 0x18));
    unsigned char* state = context + 0xdf20;
    unsigned char* player = lbl_802C6280;
    fn_8018ADAC(actor, 0);
    switch (p[0x90]) {
    case 0: {
        unsigned char* spawned_context;
        object = fn_8009F3C4(-1, 0x6b707, 4, 0, 3.1415927410125732f, 255,
                0.0f, -30000.0f, 0.0f, 0x300201, 255, 0);
        spawned_context = lbl_803381B0;
        (*(unsigned char**)(p + 0xd8)) = object;
        if ((*(unsigned int*)(spawned_context + 0x128)) & 0x200) {
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_801894D8(1);
            p[0x90] = 110;
        } else {
            (*(unsigned int*)(spawned_context + 0x128)) |= 0x200;
            fn_8018A344(1, 3);
            fn_8009FEC0(4, 3, 6);
do {
            fn_8009FEC0(0x69, 4, 6);
            (*(unsigned int*)(lbl_803381B0 + 0xa70)) |= 0x2000;
            (*(float*)(player + 0x194)) = 0.0f;
            (*(unsigned int*)(player + 0x7a8)) &= ~1u;
            fn_800F93A4(player, 6, 0, 0, 6);
            (*(float*)(player + 0x7ec)) = 34.0f;
            fn_8018A6A0(object, 1, 0.0f, -30000.0f, 0.0f, 0.0f, 1.0f);
            (*(short*)(object + 0x9d2)) = 1;
            (*(unsigned int*)(object + 0x8c)) |= 0x40000;
            (*(unsigned int*)(object + 0x8c)) &= ~6u;
            fn_800050EC(0,0,0);
            fn_80004FF8(1055.0f,1070.0f,1990.0f,0.7799999713897705f,5.739999771118164f,1030.0f);
            fn_800D8464((struct StageCueActor*)lbl_802C6280, fn_8011825C(8));
            fn_8012A368(7);
            (*(float*)(light + 0x18)) = 0.3499999940395355f;

} while(0);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    }
    case 1:
        if ((*(float*)(player + 0x64)) <= (*(float*)(player + 0x2d4))) {
            fn_800F93A4(player,1,0,0,6);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 2:
        if ((*(short*)(p + 0x9c))++ > 30) {
        do {
            fn_800F93A4(player,0x74,0,1,30);
            fn_800050EC(0,0,0);
        } while(0);
            fn_80004FF8(812.0f,990.0f,2134.0f,-0.5099999904632568f,-0.30000007152557373f,1180.0f);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 3: {
        unsigned char* current = lbl_803381B0;
        (*(float*)(current + 0x1b10)) += 0.0034906587097793818f;
        (*(float*)(current + 0x1b00)) = (*(float*)(current + 0x1af4)) += 3.0f;
        if ((*(short*)(p + 0x9c))++ > 180) {
if (0) {} else {
            { {unsigned char* arg = player;register int a2 asm("r6") = 1;register int a3 asm("r7") = 6;asm("" : "+r"(arg) : "r"(a2),"r"(a3)); fn_800F93A4(arg,0,0,1,6);} }
            (*(float*)(player + 0x184)) = 0.0f;
            (*(float*)(player + 0x188)) = 800.0f;
}
            (*(float*)(player + 0x18c)) = 55.0f;
            (*(float*)(player + 0x194)) = 3.1415927410125732f;
            fn_800050EC(0,0,0);
            fn_80005078((*(float*)(player + 0x19c)), (*(float*)(player + 0x1a0))+(*(float*)((*(unsigned char**)(player + 0x84)) + 0x64)),(*(float*)(player + 0x1a4)),317.0f,92.0f,2394.0f);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    }
    case 4:
        fn_800050EC(0,0,1);
        fn_80005078((*(float*)(player + 0x19c)), (*(float*)(player + 0x1a0))+(*(float*)((*(unsigned char**)(player + 0x84)) + 0x64)),(*(float*)(player + 0x1a4)),317.0f,92.0f,2394.0f);
        if ((*(short*)(p + 0x9c))++ > 30) {
            fn_800F93A4(player,6,0,0,6);
            (*(float*)(player + 0x7ec)) = 34.0f;
            (*(float*)(player + 0x194)) = 3.1415927410125732f;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 5:
        (*(float*)(player + 0x18c)) -= 5.0f;
        fn_800050EC(0,0,1);
        fn_80005078((*(float*)(player + 0x19c)), (*(float*)(player + 0x1a0))+(*(float*)((*(unsigned char**)(player + 0x84)) + 0x64)),(*(float*)(player + 0x1a4)),317.0f,92.0f,2394.0f);
        if ((*(float*)(player + 0x64)) <= (*(float*)(player + 0x2d4))) {
            do { fn_800F93A4(player,1,0,0,6); } while (0);
            asm("" : : : "r3");
            fn_80192640((float*)(player+0x19c), 1.0f);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 6:
        if ((*(short*)(p + 0x9c))++ > 30) {
            fn_800050EC(0,0,0);
            fn_80004FF8(543.0f,120.0f,1840.8399658203125f,0.1899999976158142f,5.440000057220459f,380.0f);
            fn_800F93A4(player,0,0,1,60);

            (*(float*)(player + 0x184)) = -237.0f;

            (*(float*)(player + 0x188)) = 0.0f;

            (*(float*)(player + 0x18c)) = -300.0f;

            (*(float*)(player + 0x194)) = 0.0f;
            (*(short*)(p + 0x9c))=0;
            p[0x90]=20;
        }
        break;
    case 20:
        if ((*(short*)(p + 0x9c))++ > 70) {
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 21:
        if ((*(short*)(p + 0x9c))++ > 30) {
            fn_8018996C(player,12);
            fn_800F93A4(player,0x74,0,1,6);
            (*(float*)(player + 0x194)) = 0.0f;
            (*(unsigned int*)(player + 0x17c)) &= ~0x1000000u;
            (*(unsigned int*)(player + 0x17c)) |= 0x800000;
            (*(unsigned int*)(player + 0x17c)) &= ~0x600000u;
            (*(unsigned int*)(player + 0x17c)) |= 0x100000;
            (*(unsigned int*)(player + 0x17c)) &= ~0x80000u;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 22:
        if ((*(short*)(p + 0x9c))++ > 50) {
            fn_800F93A4(player,0x77,0,1,30);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 23:
        if ((*(short*)(p + 0x9c))++ > 2) {
            (*(unsigned int*)(object + 0x8c)) |= 6;
            (*(float*)(object + 0x184)) = 247.0f;
            (*(float*)(object + 0x188)) = 900.0f;
            (*(float*)(object + 0x18c)) = 100.0f;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 24: {
        unsigned char* current;
        fn_800050EC(0,0,1);
        current = lbl_803381B0;
        (*(float*)(current + 0x1b04)) = (*(float*)(current + 0x1af8)) = (*(short*)(p + 0x9c))*210.0f/120.0f+120.0f;
        (*(float*)(current + 0x1b0c)) = (*(short*)(p + 0x9c))*0.5199999809265137f/120.0f+0.1899999976158142f;
        (*(float*)(current + 0x1b24)) = (*(short*)(p + 0x9c))*100.0f/120.0f+380.0f;
        if ((*(short*)(p + 0x9c))++ > 120) {
            node = fn_8019D610((*(unsigned char**)(object + 0x84)),4);
            (*(unsigned int*)(state + 0)) |= 1;
            position = *(struct Position*)(node+0xa0);
            fn_8019D768((float*)&position,(float*)(state+4));
            (*(unsigned int*)(lbl_803381B0 + 0xa98)) |= 0x100;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    }
    case 25: {
        if ((*(short*)(p + 0x9c))++ > 120) {
            unsigned char* current = lbl_803381B0;
            (*(float*)(p + 0xa4)) = (*(float*)(current + 0x19e8));
            (*(float*)(p + 0xa8)) = (*(float*)(current + 0x19ec));
            (*(float*)(p + 0xac)) = (*(float*)(current + 0x19f0));
            fn_800050EC(0,0,0);
            fn_80004FF8(549.27001953125f,102.18000030517578f,1849.3199462890625f,-0.550000011920929f,8.520000457763672f,130.0f);
            (*(float*)(light + 0x18)) = 2.440000057220459f;
            fn_800F93A4(player,0x77,0,0,30);
            (*(float*)(player + 0x184)) = 0.0f;
            (*(float*)(player + 0x188)) = 0.0f;
            (*(float*)(player + 0x194)) = 0.0f;
            (*(float*)(player + 0x18c)) = -300.0f;
            (*(unsigned int*)(lbl_803381B0 + 0xa98)) &= ~0x100u;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    }
    case 26:
        (*(float*)(player + 0x194)) += 0.30000001192092896f;
        if ((*(float*)(player + 0x194)) > 2.619999885559082f) (*(float*)(player + 0x194)) = 2.619999885559082f;
        if ((*(short*)(p + 0x9c))++ > 50) {
            fn_800050EC(0,0,0);
            fn_80005078((*(float*)(object + 0x19c)), (*(float*)(object + 0x1a0))+(*(float*)((*(unsigned char**)(object + 0x84)) + 0x64)),(*(float*)(object + 0x1a4)),(*(float*)(p + 0xa4)),(*(float*)(p + 0xa8)),(*(float*)(p + 0xac)));
            (*(float*)(light + 0x18)) = -0.7300000190734863f;
            (*(float*)(player + 0x184)) = 0.0f;
            (*(float*)(player + 0x188)) = 0.0f;
            (*(float*)(player + 0x18c)) = -459.0f;
            (*(float*)(player + 0x194)) = 0.0f;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 27:
        {
            short timer = (*(short*)(p + 0x9c))++;
            if (timer > 80) {
                do {
                    {
                        register unsigned char* oa asm("r3") = object;
                        register unsigned int x asm("r4");
                        register unsigned int y asm("r5");
                        /* Keep these call arguments in their original setup order. */
                        asm("" : "+r"(oa) : : "r4", "r5", "r6", "r7");
                        x = 6;
                        y = 0;
                        asm("" : "+r"(x), "+r"(y) : : "r6", "r7");
                        fn_800F93A4(oa, x, y, 0, 6);
                    }
                    {
                        register float value asm("fr0") = 34.0f;
                        unsigned int flags = *(unsigned int*)(object + 0x7a8);
                        unsigned char* arg = player;
                        register unsigned int a0 asm("r4");
                        /* Separate scalar and store lifetimes preserve the schedule. */
                        asm("" : "+f"(value), "+r"(flags));
                        flags &= ~0x20u;
                        asm("" : "+f"(value), "+r"(flags) : : "r4", "r5", "r6", "r7");
                        a0 = 0;
                        asm("" : "+f"(value), "+r"(flags) : "r"(a0));
                        *(unsigned int*)(object + 0x7a8) = flags;
                        asm("" : "+m"(*(unsigned int*)(object + 0x7a8)) : : "r5", "r6", "r7");
                        asm("" : "+f"(value) : "m"(*(unsigned int*)(object + 0x7a8)));
                        *(float*)(object + 0x7ec) = value;
                        asm("" : "+m"(*(float*)(object + 0x7ec)) : : "r6", "r7");
                        fn_800F93A4(arg, a0, 0, 1, 100);
                    }
                } while (0);
                fn_8018996C(player, 11);
                (*(short*)(p + 0x9c)) = 0;
                p[0x90]++;
            }
        }
        break;
    case 28:
        (*(float*)(object + 0x184)) -= 3.5f;
        (*(float*)(object + 0x18c)) -= 3.0f;
        (*(float*)(object + 0x2d4)) = (*(float*)(player + 0x2d4));
        (*(float*)(player + 0x194)) = (100-(*(short*)(p + 0x9c)))*2.619999885559082f/100.0f;
        fn_800050EC(0,0,1);
        fn_80004FF8(726.969970703125f,130.75f,1933.739990234375f,0.20999999344348907f,-2.1700000762939453f,471.0f);
        (*(float*)(lbl_803381B0 + 0x1c00)) = (*(float*)(lbl_803381B0 + 0x1bfc)) = 1.0f;
        (*(short*)(p + 0x9c))++;
        if ((*(float*)(object + 0x64)) <= (*(float*)(object + 0x2d4))) {
            fn_800F93A4(object,1,0,0,6);
            fn_80192640((float*)(object+0x19c),1.0f);
            fn_80005378(2,30,10.0f);
            (*(float*)(object + 0x194)) = 3.1415927410125732f;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 29:
        if ((*(short*)(p + 0x9c))++ > 80) {
            fn_800050EC(0,0,0);
            fn_80004FF8(790.0f,0.0f,1991.0f,-0.4099999964237213f,3.930000066757202f,120.0f);
            (*(float*)(light + 0x18)) = -1.4500000476837158f;
            (*(float*)(player + 0x18c)) = -320.0f;
            (*(float*)(player + 0x184)) = 0.0f;
            (*(float*)(player + 0x188)) = 0.0f;
            (*(float*)(player + 0x194)) = 0.0f;
            fn_800F93A4(player,0,0,1,60);
            (*(float*)(object + 0x184)) = 0.0f;
            (*(float*)(object + 0x188)) = 0.0f;
            (*(float*)(object + 0x18c)) = 0.0f;
            (*(float*)(object + 0x194)) = 2.809999942779541f;
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 30:
        if ((*(short*)(p + 0x9c))++ > 80) {
            fn_800F93A4(object,0x91,0,2,30);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 31: {
        unsigned char* current;
        fn_800050EC(0,0,1);
        current = lbl_803381B0;
        (*(float*)(current + 0x1b04)) = (*(float*)(current + 0x1af8)) = (*(short*)(p + 0x9c))*100.0f/120.0f+0.0f;
        (*(float*)(current + 0x1b0c)) = (*(short*)(p + 0x9c))*0.5199999809265137f/120.0f+-0.4099999964237213f;
        (*(float*)(current + 0x1b20)) = (*(short*)(p + 0x9c))*-0.3490658700466156f/120.0f+0.0f;
        if ((*(short*)(p + 0x9c))++ > 120) {

            {
                unsigned char* arg = object;
                register int a1 asm("r5") = 0;
                register int a2 asm("r6") = 1;
                register int a3 asm("r7") = 10;
                asm("" : "+r"(arg) : "r"(a1), "r"(a2), "r"(a3));
                fn_800F93A4(arg,0x92,0,1,10);
            }
            node = fn_8019D610((*(unsigned char**)(object + 0x84)),4);
            (*(unsigned int*)(state + 0)) |= 1;
            position = *(struct Position*)(node+0xa0);
            fn_8019D768((float*)&position,(float*)(state+4));
            (*(unsigned int*)(lbl_803381B0 + 0xa98)) |= 0x100;
            fn_8018B3E4(0x483,120,0,0);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    }
    case 32: {
        unsigned char* current = lbl_803381B0;
        (*(float*)(current + 0x1b20)) = -0.3490658700466156f;
        if ((*(short*)(p + 0x9c))++ > 150) {
            (*(unsigned int*)(current + 0xa98)) &= ~0x100u;
            (*(short*)(p + 0x9c))=0;
            p[0x90]=40;
        }
        break;
    }
    case 40:
        fn_800050EC(0,0,0);
        fn_80004FF8(714.0f,80.0f,1976.0f,0.28999999165534973f,6.210000038146973f,230.0f);
        (*(float*)(light + 0x18)) = 0.699999988079071f;
        (*(float*)(player + 0x184)) = 0.0f;
        (*(float*)(player + 0x18c)) = 4530.0f;
        (*(float*)(player + 0x188)) = 0.0f;
        (*(float*)(player + 0x194)) = 0.20999999344348907f;
        (*(float*)(object + 0x184)) = 0.0f;
        (*(float*)(object + 0x188)) = 0.0f;
        (*(float*)(object + 0x18c)) = 0.0f;
        (*(float*)(object + 0x194)) = -2.759999990463257f;
        (*(unsigned int*)(object + 0x8c)) |= 6;
        fn_8012A5D0(1,6.22599983215332f);
        fn_801920D0(2,lbl_80244148,1);
        fn_800F93A4(player,0x8c,0,0,0);
        p[0x90]++;
        break;
    case 41:
        if (!((*(unsigned int*)(player + 0x174)) & 0x20000) && fn_8012A650()) {
            (*(short*)(p + 0x9c))=0;
            p[0x90]=60;
        }
        break;
    case 60:
        fn_800050EC(0,0,0);
        fn_80004FF8(841.7100219726562f,110.0f,1938.5799560546875f,0.1599999964237213f,4.860000133514404f,366.0f);
        (*(float*)(light + 0x18)) = -0.3499999940395355f;
        (*(float*)(player + 0x184)) = 0.0f;
        (*(float*)(player + 0x18c)) = -213.0f;
        (*(float*)(player + 0x188)) = 0.0f;
        (*(float*)(player + 0x194)) = -0.09000000357627869f;
        (*(float*)(object + 0x184)) = 0.0f;
        (*(float*)(object + 0x188)) = 0.0f;
        (*(float*)(object + 0x18c)) = 0.0f;
        (*(float*)(object + 0x194)) = -2.509999990463257f;
        (*(unsigned int*)(object + 0x8c)) |= 6;
        (*(short*)(p + 0x9c))=0;
        p[0x90]++;
        break;
    case 61:
        if ((*(short*)(p + 0x9c))++ > 60) {
        do {
            fn_800F93A4(object,0x93,0,0,5);
            fn_800050EC(0,0,1);
        } while(0);
            fn_80004FF8(783.8900146484375f,70.0f,2001.510009765625f,0.1599999964237213f,4.71999979019165f,150.0f);
            (*(short*)(p + 0x9c))=0;
            p[0x90]++;
        }
        break;
    case 62:
        if ((*(short*)(p + 0x9c))==70) fn_80005378(2,10,10.0f);
        if ((*(short*)(p + 0x9c))++ > 140) {
            (*(short*)(p + 0x9c))=0;
            p[0x90]=80;
        }
        break;
    case 80:
        fn_800050EC(0,0,0);
        fn_80004FF8(726.0f,100.0f,1963.0f,0.2199999988079071f,6.940000057220459f,170.0f);
        (*(float*)(light + 0x18)) = 0.699999988079071f;
        (*(float*)(player + 0x184)) = 0.0f;
        (*(float*)(player + 0x18c)) = -136.0f;
        (*(float*)(player + 0x188)) = 0.0f;
        (*(float*)(player + 0x194)) = 0.20999999344348907f;
        (*(float*)(object + 0x184)) = 0.0f;
        (*(float*)(object + 0x188)) = 0.0f;
        (*(float*)(object + 0x18c)) = 0.0f;
        (*(float*)(object + 0x194)) = -2.759999990463257f;
        (*(unsigned int*)(object + 0x8c)) |= 6;
        fn_8012A5D0(2,13.375f);
        fn_801920D0(3,lbl_80244160,1);
        fn_800F93A4(player,0x8d,0,0,0);
        (*(short*)(p + 0x9c))=0;
        p[0x90]++;
        break;
    case 81:
        (*(short*)(p + 0x9c))++;
        if (!((*(unsigned int*)(player + 0x174)) & 0x20000)) {
            fn_800F93A4(player,0x8e,0,0,10);
            (*(unsigned int*)(player + 0x17c)) &= ~0xc00000u;
            (*(unsigned int*)(player + 0x17c)) |= 0x1200000;
            (*(unsigned int*)(player + 0x17c)) &= ~0x180000u;
            p[0x90]++;
        }
        break;
    case 82:
        (*(short*)(p + 0x9c))++;
        if (!((*(unsigned int*)(player + 0x174)) & 0x20000)) {
            fn_800F93A4(player,0x8f,0,0,10);
            (*(unsigned int*)(player + 0x17c)) &= ~0x1000000u;
            (*(unsigned int*)(player + 0x17c)) |= 0x800000;
            (*(unsigned int*)(player + 0x17c)) &= ~0x600000u;
            (*(unsigned int*)(player + 0x17c)) |= 0x100000;
            (*(unsigned int*)(player + 0x17c)) &= ~0x80000u;
            p[0x90]++;
        }
        break;
    case 83:        (*(short*)(p + 0x9c))++;
        if (!((*(unsigned int*)(player + 0x174)) & 0x20000)) {
        do {
            (*(float*)(player + 0x184)) = 0.0f;
            (*(float*)(player + 0x18c)) = -225.0f;
            (*(float*)(player + 0x188)) = 0.0f;
            (*(float*)(player + 0x194)) = 0.20999999344348907f;
            fn_800F93A4(player,0x90,0,0,10);
            fn_800050EC(0,0,0);
        } while(0);
            fn_80004FF8(579.0f,110.0f,1921.0f,0.3499999940395355f,7.400000095367432f,140.0f);
            (*(float*)(light + 0x18)) = 1.059999942779541f;
            p[0x90]++;
        }
        break;
    case 84:
        if (!((*(unsigned int*)(player + 0x174)) & 0x20000) && fn_8012A650()) p[0x90]=100;
        break;
    case 100:
        fn_8012A1C0(0);
        p[0x90]++;
        break;
    case 101:
        if (!fn_8012A200(0)) break;
        if (fn_8018AF60(actor,0)) break;
        fn_8018B500(0x8e,3,1);
        p[0x90]=110;
        /* fall through */
    case 110:
        do {
        fn_8012A0E4(0,2);
        fn_8018AB50(player,1,0.0f,-320.0f,0.0f);
        fn_8018AB50(object,1,0.0f,0.0f,3.1415927410125732f);
        (*(unsigned int*)(lbl_803381B0 + 0xc5c)) |= 0x80000000u;
        fn_8018A744(actor,0);
        } while(0);
        fn_8019CF9C(actor);
        break;
    }
}

void fn_8015FDF4(void *event) {
    extern int fn_8018ADAC(void *, int);
    extern int fn_80188E78(void *, int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_801894D8(int);
    extern void fn_8018AB50(void *, int, float, float, float);
    unsigned char *p = event;
    void *player = lbl_802C6280;
    fn_8018ADAC(event, 0);
    switch (p[0x90]) {
    case 0:
        p[0x90]++;
    case 1:
        if (fn_80188E78(event,3)) p[0x90] = 100;
        break;
    case 100:
        p[0x90]++;
        break;
    case 101:
        if (fn_8018AF60(event,4)) break;
        p[0x90] = 110;
    case 110:
        fn_8019C7CC(*(void **)(p + 0xd8));
        fn_8019C7CC(*(void **)(p + 0xdc));
        fn_801894D8(1);
        fn_8018AB50(player,1,0.0f,-320.0f,0.0f);
        fn_8018A744(event,0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_8015FF04(void* actor)
{
    typedef struct EntityLookupRecord {
        unsigned char before_flags[0x8c];
        unsigned int flags;
        unsigned char before_id[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    } EntityLookupRecord;
    extern EntityLookupRecord* findActiveEntityById(int);
    extern int fn_8018ADAC(void*, int);
    extern int fn_80190B90(void*, int, int);
    extern void fn_800FE8D8(void*, int, int, int, int);
    extern void fn_800D75D4(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018A6A0(void*, int, float, float, float, float, float);
    extern void* fn_8019D610(void*, int);
    extern int fn_800A42C4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018996C(void*, int);
    extern void* fn_800F49B4(int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800F93A4(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80005378(int, int, float);
    extern void fn_80005490(short);
    extern void fn_800FE8C0(void*, int, int);
    extern float fn_800E90A4(float*, float*);
    extern float func_801B5900(float);
    extern int fn_8012A650(void);
    extern void fn_8012A5D0(int, float);
    extern void fn_801920D0(int, void*, unsigned int);
    extern void fn_8012A620(void);
    extern int fn_8018AF60(void*, int);
    extern void fn_8019C7CC(void*);
    extern unsigned char lbl_80244184[];
    unsigned char* p = actor;
    unsigned char* player = lbl_802C6280;
    unsigned char* a = (*(unsigned char**)(p + 0xd8));
    unsigned char* b = (*(unsigned char**)(p + 0xdc));
    unsigned char* c = (*(unsigned char**)(p + 0xe0));
    unsigned char* d = (*(unsigned char**)(p + 0xe4));
    unsigned char* e = (*(unsigned char**)(p + 0xe8));
    unsigned char* obj = fn_8009F844(4);
    unsigned char* f = (*(unsigned char**)(p + 0xec));
    unsigned char* camera = (*(unsigned char**)(lbl_803381B0 + 0x18));
    EntityLookupRecord *one, *two;
    unsigned char* bone;
    fn_8018ADAC(actor, 0);
    switch (p[0x90]) {
    case 0:
        if (fn_8009F7C4(4)) {
            fn_8018A344(3, 3);
            fn_800D75D4(11);
            p[0x92] = p[0x91] = 0;
            p[0x90]++;
        }
        break;
    case 1:
        if (fn_80190B90(actor, 4, 8)) {
            if (obj) fn_800FE8D8(obj, 6, 0, 0, 0);
            (*(unsigned int*)(lbl_803381B0 + 0xa98)) &= ~0x100000u;
            (*(unsigned int*)(obj + 0x8c)) |= 4;
            fn_800E28FC(0x14000000, -1, 0, 160, 0);
            p[0x90] = 20;
            p[0x92] = p[0x91] = 0;
        }
        break;
    case 20: {
        unsigned char* context;
        a = fn_8009F3C4(-1, 0x6b707, 0xa9, 0, -0.82f, 255, 0.0f, 0.0f, 0.0f, 0x100201, 255, 0);
        (*(unsigned char**)(p + 0xd8)) = a;
        b = fn_8009F3C4(-1, 0x20007, 0x79, 0, 3.1415927f, 255, 800.0f, 0.0f, -3000.0f, 0x202, 255, 0);
        (*(unsigned char**)(p + 0xdc)) = b;
        c = fn_8009F3C4(-1, 0x20007, 0x78, 0, 1.5707964f, 255, -1000.0f, 50.0f, -3050.0f, 0x202, 255, 0);
        (*(unsigned char**)(p + 0xe0)) = c;
        d = fn_8009F3C4(-1, 0x20007, 0x78, 0, 1.5707964f, 255, -1000.0f, -30.0f, -2980.0f, 0x202, 255, 0);
        (*(unsigned char**)(p + 0xe4)) = d;
        e = fn_8009F3C4(-1, 0x20007, 0x78, 0, 1.5707964f, 255, -1000.0f, 0.0f, -3000.0f, 0x202, 255, 0);
        (*(unsigned char**)(p + 0xe8)) = e;
        f = fn_800F47C8(-1, 7, 0x6b, 0, 0.0f, 255, 1110.0f, 0.0f, -4630.0f, 0x202, 0);
        (*(unsigned char**)(p + 0xec)) = f;
        fn_8018A744(actor, 4);
        fn_8018A344(1, 3);
        fn_8009FEC0(4, 3, 6);
        fn_8009FEC0(0xa9, 3, 6);
        fn_8009FEC0(0x49, 4, 6);
        fn_8009FEC0(0x4a, 4, 6);
        fn_8009FEC0(0x79, 3, 6);
        fn_8009FEC0(0x78, 3, 6);
        fn_8009FEC0(0x69, 4, 6);
        fn_8009FEC0(0x6b, 4, 6);
        (*(unsigned int*)(lbl_803381B0 + 0xa70)) |= 0x2000;
        (*(unsigned int*)(player + 0x7a8)) |= 0x20;
        fn_8018A6A0(a, 1, 0.0f, 0.0f, 0.0f, -0.82f, 1.0f);
        (*(unsigned int*)(a + 0x8c)) &= ~0xb000u;
        (*(unsigned char**)(a + 0x2cc)) = (unsigned char*)fn_8019D610((*(unsigned char**)(a + 0x84)), 4) + 0xa0;
        fn_800A42C4(a, 0x80000000, 0, 1, 6);
        fn_8018996C(a, 16);
        (*(unsigned int*)(a + 0x8c)) &= ~4u;
        fn_8018A6A0(obj, 1, 0.0f, 0.0f, 0.0f, -0.82f, 1.0f);
        (*(unsigned int*)(obj + 0x8c)) &= ~0xb000u;
        bone = fn_8019D610((*(unsigned char**)(obj + 0x84)), 4);
        context = lbl_803381B0;
        (*(unsigned char**)(obj + 0x2cc)) = bone + 0xa0;
        (*(unsigned int*)(b + 0x8c)) &= ~4u;
        (*(unsigned int*)(c + 0x8c)) &= ~4u;
        (*(unsigned int*)(d + 0x8c)) &= ~4u;
        (*(unsigned int*)(e + 0x8c)) &= ~4u;
        (*(unsigned int*)(f + 0x8c)) &= ~4u;
        (*(unsigned int*)(context + 0xa90)) &= ~0x40000000u;
        (*(unsigned int*)(context + 0xa80)) = ((*(unsigned int*)(context + 0xa80))|0xc8000)&~0x30000u;
        (*(float*)((unsigned char*)fn_800F49B4(0x69) + 0xa4)) = 0.0f;
        one = findActiveEntityById(1);
        two = findActiveEntityById(0x1af);
        if (one) {
            one->flags &= ~4u;
            (*(unsigned int*)((unsigned char*)one + 0x7a8)) &= ~0x40u;
        }
        if (two) {
            two->flags &= ~4u;
            (*(unsigned int*)((unsigned char*)two + 0x7a8)) &= ~0x40u;
        }
        (*(unsigned int*)(lbl_803381B0 + 0xa90)) |= 0x20000000;
        fn_8012A1C0(0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(20.0f, 100.0f, 0.0f, -0.46f, -0.98f, 111.0f);
        (*(short*)(p + 0x9c)) = 0;
        (*(float*)(p + 0xa4)) = 0.0f;
        p[0x90]++;
        break;
    }
    case 21: {
        unsigned char* context;
        if ((*(short*)(p + 0x9c)) == 10) fn_800E28FC(0x14000000, -1, 0, 10, 0);
        if ((*(short*)(p + 0x9c)) == 20) fn_800E28FC(0x14000000, -1, 0, 10, 0);
        if ((*(short*)(p + 0x9c)) == 40) fn_800E28FC(0x14000000, -1, 0, 30, 0);
        if ((*(short*)(p + 0x9c)) == 80) fn_800E28FC(0x14000000, -1, 0, 10, 0);
        if ((*(short*)(p + 0x9c)) == 90) fn_800E28FC(0x14000000, -1, 0, 10, 0);
        if ((*(short*)(p + 0x9c)) == 100) fn_800E28FC(0x14000000, -1, 0, 20, 0);
        if ((*(short*)(p + 0x9c))++>120) {
            fn_800E28FC(0x14000000, -1, 0, 210, 0);
            context = lbl_803381B0;
            (*(unsigned int*)(obj + 0x8c)) &= ~4u;
            (*(unsigned int*)(a + 0x8c)) |= 4;
            (*(unsigned int*)(context + 0xa98)) |= 0x100000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 110.0f, 0.0f, 0.31f, -1.57f, 90.0f);
            (*(float*)(p + 0xa4)) = 0.0f;
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    }
    case 22:
        if ((*(short*)(p + 0x9c))++>160) {
            (*(int*)(p + 0x198)) = fn_800E28FC(0x04000000, 0, 255, 120, 0);
            (*(short*)(p + 0x9c)) = 0;
            (*(float*)(p + 0xa4)) = 0.0f;
            p[0x90]++;
        }
        break;
    case 23: {
        unsigned char* context;
        double z;
        (*(float*)(a + 0x60)) += 10.0f;
        (*(float*)(a + 0x64)) += 5.0f;
        z = (*(float*)(a + 0x68));
        (*(float*)(a + 0x68)) = z + func_801B5398((*(float*)(p + 0xa4))*3.1415927f/180.0f)*5.0;
        (*(float*)(p + 0xa4)) += 4.0f;
        if ((*(float*)(p + 0xa4)) >= 360.0f) (*(float*)(p + 0xa4)) -= 360.0f;
        if (fn_800E2A20((*(int*)(p + 0x198)))) {
            fn_800E2A5C((*(int*)(p + 0x198)));
            (*(unsigned int*)(a + 0x7a8)) |= 0x80000000;
            (*(int*)(p + 0x198)) = fn_800E28FC(0x14000000, 255, 0, 120, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(812.0f, 990.0f, 2134.0f, -0.51f, -0.30000007f, 1180.0f);
            context = lbl_803381B0;
            (*(unsigned int*)(context + 0xa80)) &= ~0xc0000u;
            (*(unsigned int*)(context + 0xa80)) &= ~0x18000u;
            (*(float*)(player + 0x184)) = 0.0f;
            (*(float*)(player + 0x18c)) = -200.0f;
            (*(float*)(player + 0x188)) = 0.0f;
            (*(float*)(player + 0x194)) = 0.0f;
            (*(float*)(player + 0x2d4)) = 0.0f;
            fn_800F93A4(player, 0x74, 0, 1, 6);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90] = 40;
        }
        break;
    }
    case 40: {
        unsigned char* context;
        context = lbl_803381B0;
        (*(float*)(context + 0x1b10)) += 0.0034906587f;
        (*(float*)(context + 0x1b00)) = (*(float*)(context + 0x1af4)) += 3.0f;
        if ((*(short*)(p + 0x9c))++>200) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(543.0f, 120.0f, 1840.84f, 0.19f, 5.41f, 380.0f);
            (*(unsigned int*)(b + 0x8c)) |= 4;
            (*(unsigned int*)(c + 0x8c)) |= 4;
            (*(unsigned int*)(d + 0x8c)) |= 4;
            (*(unsigned int*)(e + 0x8c)) |= 4;
            (*(unsigned int*)(f + 0x8c)) |= 4;
            fn_800F93A4(player, 0x74, 0, 1, 30);
            (*(unsigned int*)(player + 0x7a8)) &= ~0x20u;
            (*(float*)(player + 0x184)) = -237.0f;
            (*(float*)(player + 0x18c)) = -300.0f;
            (*(float*)(player + 0x188)) = 0.0f;
            (*(float*)(player + 0x194)) = 0.0f;
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    }
    case 41:
        if ((*(short*)(p + 0x9c)) == 10) fn_80005378(2, 10, 5.0f);
        if ((*(short*)(p + 0x9c)) == 40) fn_80005378(2, 10, 5.0f);
        if ((*(short*)(p + 0x9c))++>60) {
            fn_800F93A4(player, 0x77, 0, 1, 30);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 42:
        if ((*(short*)(p + 0x9c)) == 30) fn_80005378(2, 10, 5.0f);
        if ((*(short*)(p + 0x9c))++>70) {
            (*(short*)(p + 0x9c)) = 0;
            p[0x90] = 60;
        }
        break;
    case 60:
        (*(unsigned int*)(lbl_803381B0 + 0xa80)) |= 0xc0000;
        fn_800FE8C0(b, 1, 1);
        fn_800FE8C0(c, 1, 0);
        fn_800FE8C0(d, 1, 0);
        fn_800FE8C0(e, 1, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(-37.63f, -20.0f, -3281.0f, -0.05f, -7.19f, 1030.0f);
        (*(short*)(p + 0x9c)) = 0;
        p[0x90]++;
        break;
    case 61:
        if ((*(float*)(b + 0x60))<2000.0f) {
            fn_800FE8C0(c, 1, 1);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 62:
        if (func_801B5900(fn_800E90A4((float*)(b + 0x60), (float*)(c + 0x60)))<500.0f) {
            fn_800FE8C0(b, 1, 2);
            fn_800FE8C0(c, 1, 2);
            fn_800FE8C0(d, 1, 1);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 63:
        if (func_801B5900(fn_800E90A4((float*)(b + 0x60), (float*)(d + 0x60)))<500.0f) {
            fn_800FE8C0(b, 1, 2);
            fn_800FE8C0(d, 1, 2);
            fn_800FE8C0(e, 1, 1);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 64:
        if (func_801B5900(fn_800E90A4((float*)(b + 0x60), (float*)(e + 0x60)))<500.0f) {
            (*(int*)(p + 0xd0)) = fn_80005378(2, -1, 60.0f);
            fn_800FE8C0(b, 1, 3);
            fn_800FE8C0(e, 1, 2);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 65:
        if ((*(short*)(p + 0x9c))++>60) {
            (*(int*)(p + 0x198)) = fn_800E28FC(0x04000000, 0, 255, 120, 0);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90] = 80;
        }
        break;
    case 80: {
        /* Only the handle field is needed from this actor layout. */
        struct HandleActor {
            unsigned char pad[0xd0];
            int value;
        };
        unsigned char* context;
        unsigned int flags, other_flags;
        if (fn_800E2A20((*(int*)(p + 0x198)))) {
            fn_800E2A5C((*(int*)(p + 0x198)));
            (*(int*)(p + 0x198)) = fn_800E28FC(0x14000000, 255, 0, 120, 0);
            (*(unsigned int*)(b + 0x7a8)) |= 0x80000000;
            fn_80005490((*(short*)(p + 0xd2)));
            ((struct HandleActor*)p)->value = fn_80005378(2, -1, 5.0f);
            context = lbl_803381B0;
            (*(unsigned int*)(context + 0xa80)) &= ~0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(347.0f, 200.0f, 3056.0f, 0.11f, -1.57f, 560.0f);
            flags = (*(unsigned int*)(player + 0x8c));
            other_flags = (*(unsigned int*)(player + 0x7a8));
            (*(unsigned int*)(player + 0x7a8)) = other_flags|0x20;
            (*(unsigned int*)(player + 0x8c)) = flags&~0x40000u;
            (*(float*)(player + 0x60)) = 348.0f;
            (*(float*)(player + 0x64)) = 200.0f;
            (*(float*)(player + 0x68)) = 2125.0f;
            (*(float*)(player + 0x6c)) = -1.5707964f;
            (*(float*)(player + 0x74)) = 0.0f;
            (*(float*)(player + 0x70)) = 0.0f;
            (*(float*)(camera + 4)) = -170.0f;
            (*(float*)(camera + 0xc)) = -292.0f;
            (*(unsigned int*)(lbl_803381B0 + 0xa90)) |= 0x08000000;
            (*(float*)(p + 0xa4)) = 0.0f;
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    }
    case 81:
        (*(float*)(lbl_803381B0 + 0x1b20)) = (*(float*)(p + 0xa4))*3.1415927f/180.0f;
        (*(float*)(p + 0xa4)) -= 1.0f;
        if ((*(float*)(p + 0xa4))<-90.0f) {
            fn_800F93A4(player, 0x46, 0, 1, 6);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 82:
        (*(float*)(player + 0x68)) -= -22.0f;
        if ((*(float*)(player + 0x68)) >= 3162.0f) {
            (*(float*)(player + 0x68)) = 3162.0f;
            fn_800F93A4(player, 0x38, 0, 0, 6);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 83:
        if ((*(short*)(p + 0x9c))++>120 && fn_8012A650()) {
            fn_8012A5D0(3, 7.656f);
            fn_801920D0(1, lbl_80244184, 1);
            fn_800F93A4(player, 0x39, 0, 0, 6);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 84:
        if ((*(unsigned int*)(player + 0x174))&0x10000) {
            fn_800F93A4(player, 0x74, 0, 1, 6);
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 85:
        if ((*(short*)(p + 0x9c)) == 50) fn_800F93A4(player, 0x77, 0, 1, 30);
        if ((*(short*)(p + 0x9c))++>300) {
            fn_800F93A4(player, 6, 0, 0, 6);
            (*(float*)(player + 0x7ec)) = 34.0f;
            (*(short*)(p + 0x9c)) = 0;
            p[0x90]++;
        }
        break;
    case 86:
        (*(float*)(player + 0x64)) += 15.0f;
        (*(float*)(player + 0x68)) -= (*(float*)(player + 0x7ec));
        (*(float*)(player + 0x7ec)) -= 1.8f;
        if ((*(short*)(p + 0x9c))++>60) {
            (*(short*)(p + 0x9c)) = 0;
            p[0x90] = 100;
            fn_8012A620();
        }
        break;
    case 100:
        fn_8012A1C0(0);
        p[0x90]++;
        break;
    case 101:
        if (!fn_8012A200(0)) break;
        if (fn_8018AF60(actor, 0)) break;
        p[0x90] = 110;
    case 110:
        fn_80005490((*(short*)(p + 0xd2)));
        fn_8019C7CC((*(unsigned char**)(p + 0xec)));
        fn_8018A744(actor, 0);
        fn_8019CF9C(actor);
        fn_8018A220(3, 4, 0, 0.0f, 0.0f, 0.0f);
        break;
    }
}
