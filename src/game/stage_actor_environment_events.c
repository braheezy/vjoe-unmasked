#include "include_asm.h"

extern void (*lbl_80241CEC[])(void* actor);

void fn_80153E44(void* actor)
{
    lbl_80241CEC[((unsigned char*)actor)[0x90]](actor);
}

INCLUDE_ASM(fn_80153E7C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80153E7C.s"
}

INCLUDE_ASM(fn_80154008)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154008.s"
}

INCLUDE_ASM(fn_801542B8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801542B8.s"
}

INCLUDE_ASM(fn_80154758)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154758.s"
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

INCLUDE_ASM(fn_801548C8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801548C8.s"
}

extern void (*lbl_80241CF4[3])(void*);

void fn_80154938(void* actor)
{
    lbl_80241CF4[((unsigned char*)actor)[0x90]](actor);
}

INCLUDE_ASM(fn_80154970)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154970.s"
}

INCLUDE_ASM(fn_80154B84)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154B84.s"
}

INCLUDE_ASM(fn_80154CAC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154CAC.s"
}

INCLUDE_ASM(fn_80154D28)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154D28.s"
}

INCLUDE_ASM(fn_80154E90)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154E90.s"
}

extern void (*lbl_80241D00[])(void* actor);

void fn_8015536C(void* actor)
{
    lbl_80241D00[((unsigned char*)actor)[0x90]](actor);
}

void fn_801553A4(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_801553B0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801553B0.s"
}

INCLUDE_ASM(fn_801556C4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801556C4.s"
}

INCLUDE_ASM(fn_80155970)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80155970.s"
}

INCLUDE_ASM(fn_80155B7C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80155B7C.s"
}

INCLUDE_ASM(fn_80155C9C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80155C9C.s"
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

INCLUDE_ASM(fn_8015607C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015607C.s"
}

INCLUDE_ASM(fn_80156388)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156388.s"
}

INCLUDE_ASM(fn_801565F4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801565F4.s"
}

void fn_80156704(void* actor) {
}

INCLUDE_ASM(fn_80156708)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156708.s"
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

INCLUDE_ASM(fn_80156878)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156878.s"
}

INCLUDE_ASM(fn_8015691C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015691C.s"
}

INCLUDE_ASM(fn_801569C0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801569C0.s"
}

INCLUDE_ASM(fn_80156A64)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156A64.s"
}

void fn_80156B10(void) {
}

INCLUDE_ASM(fn_80156B14)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156B14.s"
}

INCLUDE_ASM(fn_80156BC0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156BC0.s"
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

INCLUDE_ASM(fn_80156D94)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156D94.s"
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

INCLUDE_ASM(fn_80156EBC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156EBC.s"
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

INCLUDE_ASM(fn_80157100)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80157100.s"
}

INCLUDE_ASM(fn_801571F8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801571F8.s"
}

INCLUDE_ASM(fn_80157400)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80157400.s"
}

INCLUDE_ASM(fn_80157664)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80157664.s"
}

INCLUDE_ASM(fn_801578C0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801578C0.s"
}

INCLUDE_ASM(fn_801580BC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801580BC.s"
}

INCLUDE_ASM(fn_80158554)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158554.s"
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

INCLUDE_ASM(fn_80158AD8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158AD8.s"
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

INCLUDE_ASM(fn_80158C94)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158C94.s"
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

INCLUDE_ASM(fn_80158EA4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158EA4.s"
}

extern void (*lbl_802437B8[])(void* actor);

void fn_80159040(void* actor)
{
    lbl_802437B8[((unsigned char*)actor)[0x90]](actor);
}

INCLUDE_ASM(fn_80159078)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80159078.s"
}

INCLUDE_ASM(fn_8015924C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015924C.s"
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

INCLUDE_ASM(fn_801594DC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801594DC.s"
}

INCLUDE_ASM(fn_8015966C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015966C.s"
}

INCLUDE_ASM(fn_801597B8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801597B8.s"
}

extern void fn_80004FF8(float, float, float, float, float, float);

void fn_8015988C(void* actor)
{
    unsigned char* target = *(unsigned char**)(lbl_803381B0 + 0x18);
    fn_80004FF8(2115.0f, 100.0f, 600.0f, 0.6f, 4.19f, 160.0f);
    *(float*)(target + 0x18) = -0.45f;
}

void fn_801598F8(void* actor)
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

INCLUDE_ASM(fn_80159A3C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80159A3C.s"
}

INCLUDE_ASM(fn_8015A0D4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A0D4.s"
}

INCLUDE_ASM(fn_8015A3F8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A3F8.s"
}

INCLUDE_ASM(fn_8015A6E8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A6E8.s"
}

INCLUDE_ASM(fn_8015A8AC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A8AC.s"
}

INCLUDE_ASM(fn_8015ACC0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015ACC0.s"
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

INCLUDE_ASM(fn_8015AE2C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015AE2C.s"
}

INCLUDE_ASM(fn_8015AEB8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015AEB8.s"
}

INCLUDE_ASM(fn_8015B5E4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015B5E4.s"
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

INCLUDE_ASM(fn_8015B7CC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015B7CC.s"
}

INCLUDE_ASM(fn_8015BA88)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BA88.s"
}

INCLUDE_ASM(fn_8015BBF8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BBF8.s"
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

INCLUDE_ASM(fn_8015BDF8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BDF8.s"
}

INCLUDE_ASM(fn_8015BFFC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BFFC.s"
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

INCLUDE_ASM(fn_8015C60C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C60C.s"
}

INCLUDE_ASM(fn_8015C6A4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C6A4.s"
}

INCLUDE_ASM(fn_8015C7A4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C7A4.s"
}

void fn_8015C854(void* actor)
{
}

extern void (*lbl_802438D4[])(void* actor);

void fn_8015C858(void* actor)
{
    lbl_802438D4[((unsigned char*)actor)[0x90]](actor);
}

INCLUDE_ASM(fn_8015C890)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C890.s"
}

INCLUDE_ASM(fn_8015C9E0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C9E0.s"
}

INCLUDE_ASM(fn_8015CBD0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015CBD0.s"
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

INCLUDE_ASM(fn_8015D0F0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D0F0.s"
}

INCLUDE_ASM(fn_8015D1C0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D1C0.s"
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

INCLUDE_ASM(fn_8015D69C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D69C.s"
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

INCLUDE_ASM(fn_8015D9C4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D9C4.s"
}

INCLUDE_ASM(fn_8015DB74)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015DB74.s"
}

INCLUDE_ASM(fn_8015DE80)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015DE80.s"
}

INCLUDE_ASM(fn_8015E03C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E03C.s"
}

INCLUDE_ASM(fn_8015E410)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E410.s"
}

INCLUDE_ASM(fn_8015E5D8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E5D8.s"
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

INCLUDE_ASM(fn_8015E910)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E910.s"
}

INCLUDE_ASM(fn_8015FDF4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015FDF4.s"
}

INCLUDE_ASM(fn_8015FF04)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015FF04.s"
}
