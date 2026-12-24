#include "include_asm.h"

extern unsigned char *lbl_803381B0;
extern unsigned char *lbl_80338248;
extern unsigned char lbl_802C6280[];
typedef struct EntityLookupRecord {
    unsigned char before_flags[0x8c];
    unsigned int flags;
    unsigned char before_id[0x7b8 - 0x90];
    unsigned short id;
    unsigned char tail[0x7c8 - 0x7ba];
} EntityLookupRecord;
extern EntityLookupRecord *findActiveEntityById(int);
extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
extern int fn_80192AA0(int);
extern int fn_80192C20(int);
extern int fn_8018ADAC(void *, int);
extern int fn_8018AF60(void *, int);
extern void fn_8018A344(int, int);
extern void fn_8009FEC0(int, int, unsigned int);
extern void fn_8018A6A0(void *, int, float, float, float, float, float);
extern void fn_800A4308(void *);
extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
extern void fn_800EA618(void *, void *, int);
extern void fn_800050EC(int, int, int);
extern void fn_80004FF8(float, float, float, float, float, float);
extern void fn_8012A368(int);
extern void fn_8012A5D0(int, float);
extern int fn_8012A650(void);
extern void *fn_8011825C(unsigned int);
typedef struct StageCueActor StageCueActor;
extern void fn_800D8464(StageCueActor *, int *);
extern void fn_801920D0(int, void *, unsigned int);
extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
extern void fn_8000365C(void *);
extern int fn_800037B4(void);
extern void fn_800036DC(int);
extern void *fn_8009F844(int);
extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
extern void fn_8018B3E4(int, int, int, int);
extern void fn_800E7120(void *);
extern int fn_80188E78(void *, int);
extern int fn_80005378(int, int, float);
extern int fn_800E2A20(unsigned int);
extern void fn_8018A744(void *, int);
extern void fn_8019CF9C(void *);
extern void fn_800E0E2C(void);
extern void fn_8018A220(int, int, int, float, float, float);
extern void fn_8017D8EC(void *, int);
extern const double lbl_8020C220[];
extern unsigned char lbl_80248110[];
extern unsigned char lbl_8024811C[];
extern unsigned char lbl_80248134[];
extern unsigned char lbl_80248170[];
extern unsigned char lbl_802481A0[];
extern unsigned char lbl_80248200[];
extern unsigned char lbl_8024820C[];
extern unsigned char lbl_80248230[];
extern unsigned char lbl_8024823C[];
extern unsigned char lbl_80248278[];
extern unsigned char lbl_80248290[];
extern unsigned char lbl_802482B4[];
extern unsigned char lbl_802482C0[];
extern unsigned char lbl_8024829C[];
extern unsigned char lbl_802482CC[];
extern unsigned char lbl_802482D8[];


void fn_8017B1BC(void *object)
{
#define U(p,o) (*(unsigned int *)((p)+(o)))
#define I(p,o) (*(int *)((p)+(o)))
#define F(p,o) (*(float *)((p)+(o)))
#define H(p,o) (*(short *)((p)+(o)))
#define P(p,o) (*(unsigned char **)((p)+(o)))
    struct SceneSequenceEvent {
        unsigned char pad0[0x90];
        unsigned char state;
        unsigned char pad91[0x9C-0x91];
        short counter;
        unsigned char pad9E[0xA4-0x9E];
        float blend;
        unsigned char padA8[8];
        float angle;
        unsigned char padB4[0xE0-0xB4];
        unsigned char *a, *b, *c, *d, *e, *f, *g;
        unsigned char padFC[0x198-0xFC];
        int handle;
    } *event = object;
    unsigned char *context = lbl_803381B0;
    unsigned char *camera = P(context, 0x18);
    unsigned char *player = lbl_802C6280;
    unsigned char *a = event->a;
    unsigned char *b = event->b;
    unsigned char *c = event->c;
    unsigned char *d = event->d;
    unsigned char *e = event->e;
    unsigned char *g = event->g;
    unsigned char *f, *child;
    EntityLookupRecord *entity;
    short index;
    int selection;
    fn_8018ADAC(event, 0);
    switch (event->state) {
    case 0:
        a = fn_8009F3C4(-1, 0x707, 0x6, 0, 2.3499999f, 255, 850.0f, 0.0f, 0.0f, 0x202, 255, 0);
        event->a = a;
        b = fn_8009F3C4(-1, 0x707, 0x7, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        event->b = b;
        selection = fn_80192AA0(0);
        c = fn_8009F3C4(-1, 0x707, selection, fn_80192C20(0), 0.0f, 255, 500.0f, 800.0f, -200.0f, 0x202, 255, 0);
        event->c = c;
        d = fn_8009F3C4(-1, 0x707, 0x85, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        event->d = d;
        e = fn_800F47C8(-1, 7, 0x8, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 0);
        event->e = e;
        f = fn_800F47C8(-1, 7, 0xec, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 0);
        event->f = f;
        g = fn_8009F3C4(-1, 0x707, 0x7c, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        event->g = g;
        fn_8018A344(1, 3);
        fn_8009FEC0(0x6, 3, 6);
        fn_8009FEC0(0x7, 3, 6);
        fn_8009FEC0(0x84, 3, 6);
        fn_8009FEC0(0xde, 3, 6);
        fn_8009FEC0(0xdf, 3, 6);
        fn_8009FEC0(0x85, 3, 6);
        fn_8009FEC0(0x8, 4, 6);
        fn_8009FEC0(0xb3, 4, 6);
        fn_8009FEC0(0x89, 4, 6);
        fn_8009FEC0(0xdc, 4, 6);
        fn_8009FEC0(0x1, 4, 6);
        {
            unsigned char *context = lbl_803381B0;
            U(context, 0xA70) &= ~0x80u;
            U(context, 0xA70) &= ~8u;
            U(context, 0xA70) |= 0x2000;
        }
        fn_8018A6A0(player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        fn_800A4308(player);
        U(player, 0x8C) |= 0x40;
        /* Empty operands retain call-argument lifetimes without emitting instructions. */
        {
            unsigned char *argument = player;
            register unsigned int input5 asm("r5") = 0;
            register unsigned int input6 asm("r6") = 0x1;
            register unsigned int input7 asm("r7") = 0;
            asm("" : "+r"(argument) : "r"(input5), "r"(input6), "r"(input7));
            fn_800F93A4(argument, 0xa3, 0, 0x1, 0);
        }
        U(player, 0x17C) &= ~0x1000000u;
        U(player, 0x17C) |= 0x800000;
        U(player, 0x17C) &= ~0x600000u;
        U(player, 0x17C) |= 0x100000;
        U(player, 0x17C) &= ~0x80000u;
        fn_8018A6A0(a, 1, 850.0f, 0.0f, 0.0f, 0.0f, 10.0f);
        U(a, 0x8C) &= ~6u;
        {
        register unsigned char *owner asm("r3") = a;
        H(owner, 0x9D2) = 1;
        child = P(owner, 0xB28);
        H(child, 0x2CA) = 10;
        U(child, 0x8C) &= ~6u;
        F(child, 0x7C) = 10.0f;
        F(child, 0x78) = 10.0f;
        F(child, 0x80) = 10.0f;
        }
        fn_8018A6A0(b, 1, 0.0f, 0.0f, 0.0f, 0.0f, 10.0f);
        U(b, 0x8C) &= ~6u;
        fn_8018A6A0(c, 1, 500.0f, 800.0f, -200.0f, 0.0f, 1.0f);
        U(c, 0x17C) &= ~0x4000000u;
        U(c, 0x17C) |= 0x9000000;
        U(c, 0x17C) &= ~0x800000u;
        fn_800EA618(f + 0x250, c, -1);
        U(f, 0x8C) |= 0x40;
        fn_8018A6A0(d, 1, 0.0f, 0.0f, 0.0f, 0.0f, 10.0f);
        U(d, 0x8C) &= ~6u;
        U(d, 0x17C) &= ~0x78000u;
        U(d, 0x17C) &= ~0x10000000u;
        fn_8018A6A0(g, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        U(g, 0x178) |= 0x80000;
        fn_800EA618(g + 0x250, d, 4);
        U(e, 0x8C) &= ~6u;
        U(e, 0x8C) |= 0x40;
        U(e, 0x17C) &= ~0x78000000u;
        fn_800EA618(e + 0x250, player, 0);
        F(e, 0x64) = -20.0f;
        event->angle = -1.57079637f;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 230.0f, 0.0f, -0.270000011f, event->angle, 1670.0f);
        fn_8012A368(1);
        {
            unsigned char *secondary = P(player, 0xB28);
            if (secondary)
                F(secondary, 0x104) = 0.100000001f;
        }
        event->counter = 0;
        event->state++;
        break;
    case 1:
        event->angle += 0.0298451316f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.0f, 230.0f, 0.0f, -0.270000011f, event->angle, 1670.0f);
        if (event->angle > 4.71238899f) {
            event->angle = -1.57079637f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 100.0f, 0.0f, 0.219999999f, event->angle, 270.0f);
            F(camera, 0x18) = -1.57079637f;
            event->counter = 0;
            event->blend = 0.00999999978f;
            event->state++;
        }
        break;
    case 2:
        event->angle += 0.0298451316f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.0f, 100.0f, 0.0f, 0.219999999f, event->angle, 270.0f);
        event->blend += 0.00100000005f;
        if (event->blend > 0.5f)
            event->blend = 0.5f;
        {
            unsigned char *context = lbl_803381B0;
            F(context, 0x1BFC) = event->blend;
            F(context, 0x1C00) = event->blend;
        }
        if (event->angle > 1.57079637f) {
        U(a, 0x8C) |= 6;
        child = P(a, 0xB28);
        U(child, 0x8C) |= 6;
        U(c, 0x8C) |= 6;
        fn_8012A5D0(1, 1.77900004f);
        fn_800D8464((StageCueActor *)c, fn_8011825C(0xc));
        fn_801920D0(1, lbl_80248110, 0);
        fn_800E348C(c, 0x4, 0, 1, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 3:
        event->angle += 0.0298451316f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.0f, 100.0f, 0.0f, 0.219999999f, event->angle, 270.0f);
        event->blend += 0.00100000005f;
        if (event->blend > 0.5f)
            event->blend = 0.5f;
        {
            unsigned char *context = lbl_803381B0;
            F(context, 0x1BFC) = event->blend;
            F(context, 0x1C00) = event->blend;
        }
        if (event->angle > 4.71238899f) {
        event->counter = 0;
        event->state++;
        }
        break;
    case 4:
        if (fn_8012A650()) {
        fn_800F93A4(player, 0xa4, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x30));
        F(camera, 0x18) = 2.1500001f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 5:
        if (!(U(player, 0x174) & 0x20000)) {
        fn_800F93A4(player, 0xa5, 0, 0x1, 0);
        fn_8000365C(fn_8011825C(0x32));
        F(camera, 0x18) = -0.910000026f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 6:
        if (event->counter++ > 140) {
        {
            unsigned char *screen = lbl_80338248;
            unsigned char *context = lbl_803381B0;
            U(screen, 0) |= 1;
            F(screen, 4) = (float)(U(context, 0xAC) >> 1);
            F(screen, 8) = (float)(U(context, 0xB0) >> 1);
            U(context, 0xA98) |= 0x100;
        }
        event->counter = 0;
        event->state++;
        }
        break;
    case 7:
        if (event->counter++ > 60) {
        U(lbl_803381B0, 0xA98) &= ~0x100u;
        fn_8012A5D0(2, 6.81899977f);
        fn_800D8464((StageCueActor *)player, fn_8011825C(0x8));
        fn_801920D0(2, lbl_8024811C, 0);
        fn_800F93A4(player, 0xa6, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x34));
        F(camera, 0x18) = 2.1500001f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 8:
        if (fn_8012A650()) {
        fn_800F93A4(player, 0xa5, 0, 0x1, 0);
        fn_8000365C(fn_8011825C(0x36));
        F(camera, 0x18) = -0.910000026f;
        fn_800F93A4(a, 0xfb, 0, 0x0, 0);
        event->counter = 0;
        event->state = 20;
        }
        break;
    case 20:
        if (event->counter++ > 77) {
        {
            unsigned char *screen = lbl_80338248;
            unsigned char *context = lbl_803381B0;
            U(screen, 0) |= 1;
            F(screen, 4) = (float)(U(context, 0xAC) >> 1);
            F(screen, 8) = (float)(U(context, 0xB0) >> 1);
            U(context, 0xA98) |= 0x100;
        }
        event->counter = 0;
        event->state++;
        }
        break;
    case 21:
        if (event->counter++ > 29) {
        U(lbl_803381B0, 0xA98) &= ~0x100u;
        fn_8012A5D0(3, 19.4619999f);
        fn_800D8464((StageCueActor *)a, fn_8011825C(0xa));
        fn_801920D0(5, lbl_80248134, 0);
        fn_800F93A4(a, 0xac, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x38));
        F(a, 0x70) = 0.0f;
        F(camera, 0x18) = -0.910000026f;
        U(a, 0x17C) &= ~0x1000000u;
        U(a, 0x17C) |= 0x800000;
        U(a, 0x17C) &= ~0x400000u;
        U(a, 0x17C) |= 0x200000;
        fn_8017D8EC(event, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 22:
        if (fn_8012A650()) {
        fn_8012A5D0(4, 12.9899998f);
        fn_800D8464((StageCueActor *)player, fn_8011825C(0xe));
        fn_801920D0(4, lbl_80248170, 0);
        fn_800F93A4(player, 0xa7, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x3a));
        F(camera, 0x18) = 2.1500001f;
        fn_8017D8EC(event, 1);
        event->counter = 0;
        event->state++;
        }
        break;
    case 23:
        if (I(lbl_803381B0, 0x52504) == 10) {
        fn_800F93A4(a, 0xad, 0, 0x0, 0);
        }
        if (fn_8012A650()) {
        fn_8012A5D0(5, 39.2659988f);
        fn_800D8464((StageCueActor *)a, fn_8011825C(0x10));
        fn_801920D0(8, lbl_802481A0, 0);
        fn_8000365C(fn_8011825C(0x3c));
        F(camera, 0x18) = -0.910000026f;
        entity = findActiveEntityById(0x34);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x25);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x16);
        entity->flags &= ~4u;
        F(c, 0x60) = 340.0f;
        F(c, 0x64) = 800.0f;
        F(c, 0x68) = -240.0f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 24:
        if (fn_8012A650()) {
        fn_8012A5D0(6, 1.68799996f);
        fn_800D8464((StageCueActor *)player, fn_8011825C(0x14));
        fn_801920D0(1, lbl_80248200, 0);
        fn_800F93A4(player, 0xa8, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x3e));
        F(camera, 0x18) = 2.1500001f;
        entity = findActiveEntityById(0x34);
        entity->flags |= 4;
        entity = findActiveEntityById(0x25);
        entity->flags |= 4;
        entity = findActiveEntityById(0x16);
        entity->flags |= 4;
        event->counter = 0;
        event->state++;
        }
        break;
    case 25:
        if (fn_8012A650()) {
        fn_8012A5D0(7, 20.2830009f);
        fn_800D8464((StageCueActor *)a, fn_8011825C(0x16));
        fn_801920D0(3, lbl_8024820C, 0);
        fn_800F93A4(a, 0xae, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x40));
        F(camera, 0x18) = -0.910000026f;
        fn_800E348C(c, 0x7, 0, 1, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 26:
        if (event->counter++ > 900) {
        fn_8000365C(fn_8011825C(0x42));
        F(c, 0x60) = 450.0f;
        F(c, 0x64) = 800.0f;
        F(c, 0x68) = -250.0f;
        F(c, 0x70) = 1.0f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 27:
        if (fn_800037B4() && fn_8012A650()) {
        fn_8000365C(fn_8011825C(0x44));
        fn_800E348C(c, 0x10, 0, 0, 0);
        F(camera, 0x18) = 0.860000014f;
        F(c, 0x60) = 450.0f;
        F(c, 0x64) = 800.0f;
        F(c, 0x68) = -250.0f;
        F(c, 0x70) = 0.0f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 28:
        if (event->counter++ > 90) {
        fn_8000365C(fn_8011825C(0x3e));
        fn_800F93A4(player, 0xfe, 0, 0x0, 0);
        F(camera, 0x18) = 2.1500001f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 29:
        if (event->counter == 60) {
        fn_800E348C(c, 0x5, 0, 0, 0);
        }
        if (event->counter++ > 90) {
        fn_8012A5D0(9, 4.1960001f);
        fn_800D8464((StageCueActor *)c, fn_8011825C(0x12));
        fn_801920D0(1, lbl_80248230, 0);
        fn_8000365C(fn_8011825C(0x44));
        F(camera, 0x18) = 0.860000014f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 30:
        if (fn_8012A650()) {
        fn_8012A5D0(10, 24.6369991f);
        fn_800D8464((StageCueActor *)a, fn_8011825C(0x1c));
        fn_801920D0(5, lbl_8024823C, 0);
        fn_8000365C(fn_8011825C(0x48));
        F(camera, 0x18) = -0.910000026f;
        F(c, 0x60) = 340.0f;
        F(c, 0x64) = 800.0f;
        F(c, 0x68) = -240.0f;
        F(c, 0x70) = 1.0f;
        {
            unsigned char *argument = a;
            asm("" : "+r"(argument));
            fn_800F93A4(argument, 0xaf, 0, 0x0, 0);
        }
        fn_800E348C(c, 0x7, 0, 1, 0);
        event->counter = 0;
        event->state = 40;
        }
        break;
    case 40:
        fn_800036DC(0);
        if (fn_8012A650()) {
        entity = findActiveEntityById(0x16);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x25);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x1f);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x19);
        entity->flags &= ~4u;
        fn_8000365C(fn_8011825C(0x48));
        {
            unsigned char *argument = b;
            asm("" : "+r"(argument));
            fn_800F93A4(argument, 0xff, 0, 0x1, 30);
        }
        fn_800F93A4(a, 0xff, 0, 0x1, 30);
        F(camera, 0x18) = -0.939999998f;
        U(b, 0x8C) |= 2;
        event->counter = 0;
        event->state++;
        }
        break;
    case 41:
        if (event->counter++ > 160) {
        fn_800F93A4(player, 0xa8, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x4a));
        F(a, 0x60) = 850.0f;
        F(a, 0x64) = 0.0f;
        F(a, 0x68) = 0.0f;
        F(a, 0x70) = 0.0f;
        F(b, 0x60) = 850.0f;
        F(b, 0x64) = 0.0f;
        F(b, 0x68) = 0.0f;
        F(b, 0x70) = 0.0f;
        U(b, 0x8C) |= 6;
        U(b, 0x178) |= 0x1000000;
        {
            unsigned int *flags = (unsigned int *)(b + 0x17C);
            for (index = 0; index <= 1; index++)
                {
                    register int off asm("r9") = index * 4;
                    *(unsigned int *)((unsigned char *)flags + off) = 0;
                }
        }
        U(a, 0x17C) &= 0xEA7FFFFFu;
        U(b, 0x17C) &= ~0x2000000u;
        U(b, 0x17C) |= 0x5000000;
        U(b, 0x17C) &= ~0x800000u;
        U(b, 0x17C) |= 0x400000;
        {
            unsigned char *secondary = fn_8009F844(0x6C);
            if (secondary)
                U(secondary, 0x8C) &= ~6u;
        }
        {
            unsigned char *secondary = fn_8009F844(0x6D);
            if (secondary)
                U(secondary, 0x8C) &= ~6u;
        }
        U(lbl_803381B0, 0xA98) |= 0x100000;
        event->counter = 0;
        event->state++;
        }
        break;
    case 42:
        if (event->counter++ > 60) {
        fn_8000365C(fn_8011825C(0x4c));
        {
        unsigned char *context = lbl_803381B0;
        U(a, 0x17C) &= 0xF59FFFFFu;
        U(b, 0x17C) &= ~0x100000u;
        U(b, 0x17C) |= 0x280000;
        U(b, 0x17C) &= ~0x40000u;
        U(b, 0x17C) |= 0x20000;
        U(context, 0xA98) |= 0x100000;
        }
        event->counter = 0;
        event->state++;
        }
        break;
    case 43:
        if (event->counter++ > 60) {
        fn_8000365C(fn_8011825C(0x4e));
        {
        unsigned char *context = lbl_803381B0;
        U(a, 0x17C) &= ~0x40000000u;
        U(a, 0x17C) &= ~0x18000000u;
        U(b, 0x17C) |= 0x78000000;
        U(a, 0x178) |= 0x1000000;
        U(context, 0xA98) |= 0x100000;
        }
        event->counter = 0;
        event->state++;
        }
        break;
    case 44:
        if (event->counter++ > 60) {
        F(a, 0x60) = 1380.0f;
        F(a, 0x64) = 0.0f;
        F(a, 0x68) = 0.0f;
        F(b, 0x60) = 1380.0f;
        F(b, 0x64) = 0.0f;
        F(b, 0x68) = 0.0f;
        {
            unsigned char *argument = a;
            asm("" : "+r"(argument));
            fn_800F93A4(argument, 0xb0, 0, 0x0, 0);
        }
        fn_800F93A4(b, 0xb0, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x52));
        event->counter = 0;
        event->state++;
        }
        break;
    case 45:
        if (!(U(b, 0x174) & 0x20000)) {
        {
            unsigned char *argument = a;
            asm("" : "+r"(argument));
            fn_800F93A4(argument, 0xb1, 0, 0x10, 0);
        }
        fn_800F93A4(b, 0xb1, 0, 0x10, 0);
        F(a, 0x64) = 28.5f;
        F(b, 0x64) = 28.5f;
        event->counter = 0;
        event->state = 60;
        }
        break;
    case 60:
        if (fn_800037B4()) {
        fn_8000365C(fn_8011825C(0x54));
        entity = findActiveEntityById(0x16);
        entity->flags |= 4;
        entity = findActiveEntityById(0x25);
        entity->flags |= 4;
        entity = findActiveEntityById(0x1f);
        entity->flags |= 4;
        entity = findActiveEntityById(0x19);
        entity->flags |= 4;
        F(a, 0x60) = 1380.0f;
        F(a, 0x64) = 2390.0f;
        F(a, 0x68) = 0.0f;
        F(b, 0x60) = 1380.0f;
        F(b, 0x64) = 2390.0f;
        F(b, 0x68) = 0.0f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 61:
        if (event->counter++ > 60) {
        {
            unsigned char *screen = lbl_80338248;
            unsigned char *context = lbl_803381B0;
            U(screen, 0) |= 1;
            F(screen, 4) = (float)(U(context, 0xAC) >> 1);
            F(screen, 8) = (float)(U(context, 0xB0) >> 1);
            U(context, 0xA98) |= 0x500;
            U(context, 0xA98) |= 0x100000;
        }
        fn_800E28FC(0x14000000, -1, 0, 60, 0);
        fn_8018B3E4(0x486, 200, 0, 0);
        U(a, 0x8C) &= ~4u;
        {
            unsigned char *secondary = fn_8009F844(0x6C);
            if (secondary)
                U(secondary, 0x8C) |= 6;
        }
        {
            unsigned char *secondary = fn_8009F844(0x6D);
            if (secondary)
                U(secondary, 0x8C) |= 6;
        }
        U(b, 0x178) &= ~0x1000000u;
        U(b, 0x17C) &= ~0x2000000u;
        U(b, 0x17C) |= 0xFD000000;
        U(b, 0x17C) &= ~0x800000u;
        U(b, 0x17C) |= 0x600000;
        U(b, 0x17C) &= ~0x100000u;
        U(b, 0x17C) |= 0x80000;
        U(b, 0x17C) &= ~0x40000u;
        U(b, 0x17C) |= 0x20000;
        event->counter = 0;
        event->state++;
        }
        break;
    case 62:
        if (event->counter++ > 200) {
        {
            unsigned char *context = lbl_803381B0;
            U(context, 0xA98) &= ~0x400u;
            U(context, 0xA98) &= ~0x100u;
        }
        fn_8000365C(fn_8011825C(0x46));
        {
            unsigned char *argument = b;
            asm("" : "+r"(argument));
            fn_800F93A4(argument, 0xfc, 0, 0x0, 0);
        }
        fn_800E28FC(0x14000000, -1, 0, 60, 0);
        F(b, 0x60) = 1380.0f;
        F(b, 0x64) = 500.0f;
        F(b, 0x68) = 0.0f;
        F(c, 0x60) = 438.0f;
        F(c, 0x64) = 1400.0f;
        F(c, 0x68) = -272.0f;
        F(c, 0x70) = 0.0f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 63:
        if (event->counter == 0) {
            for (index = 0; index <= 59; index++) {
                fn_800E7120(P(b, 0xB28));
                fn_800E7120(P(b, 0xB2C));
            }
        }
        if (event->counter++ > 120) {
        fn_8012A5D0(11, 10.6160002f);
        fn_800D8464((StageCueActor *)b, fn_8011825C(0x22));
        fn_801920D0(2, lbl_80248278, 0);
        fn_800F93A4(b, 0xb2, 0, 0x0, 20);
        event->counter = 0;
        event->state++;
        }
        break;
    case 64:
        if (fn_8012A650()) {
        { fn_800E348C(c, 6, 0, 1, 0); }
        fn_8000365C(fn_8011825C(0x56));
        {
            struct Vec { float x, y, z; };
            struct ActorView {
                unsigned char pad[0x18];
                float angle;
                unsigned char pad1c[0x60 - 0x1c];
                struct Vec position, rotation;
            };
            struct ActorView *view = (void *)c;
            struct ActorView *cam = (void *)camera;
            register double bias asm("fr13") = lbl_8020C220[0];
            cam->angle = 1.75999999f;
            view->position.x = 438.0f;
            view->position.y = 1420.0f;
            view->position.z = -272.0f;
            view->rotation.y = 0.330000013f;
            {
                unsigned char *screen = lbl_80338248;
                unsigned char *context = lbl_803381B0;
                {
                    register unsigned int width asm("r0");
                    register unsigned int flags asm("r9");
                    flags = U(screen, 0);
                    flags |= 1;
                    U(screen, 0) = flags;
                    width = U(context, 0xAC) >> 1;
                    F(screen, 4) = (float)width;
                    width = U(context, 0xB0) >> 1;
                    F(screen, 8) = (float)width;
                }
                U(context, 0xA98) |= 0x100;
            }
        }
        event->counter = 0;
        event->state++;
        }
        break;
    case 65:
        fn_800036DC(0);
        if (event->counter++ > 30) {
        fn_800F93A4(player, 0xa9, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x56));
        U(player, 0x178) |= 0x2000000;
        F(player, 0x60) = 0.0f;
        F(player, 0x64) = 0.0f;
        F(player, 0x68) = 0.0f;
        F(player, 0x6C) = 0.0f;
        F(player, 0x70) = 0.0f;
        F(player, 0x74) = 0.0f;
        fn_800EA618(e + 0x250, player, 16);
        F(e, 0x60) = 31.0f;
        F(e, 0x64) = -30.0f;
        F(e, 0x68) = -5.0f;
        F(e, 0x6C) = -0.25999999f;
        F(e, 0x70) = 1.40999997f;
        F(e, 0x74) = 0.0f;
        fn_800D8464((StageCueActor *)c, fn_8011825C(30));
        event->counter = 0;
        event->state++;
        }
        break;
    case 66:
        if (!(U(player, 0x174) & 0x20000)) {
        U(lbl_803381B0, 0xA98) &= ~0x100u;
        fn_8000365C(fn_8011825C(0x58));
        fn_800F93A4(player, 0xaa, 0, 0x80, 0);
        U(e, 0x8C) |= 6;
        F(c, 0x60) = 438.0f;
        F(c, 0x64) = 1420.0f;
        F(c, 0x68) = -272.0f;
        F(c, 0x70) = 0.400000006f;
        event->counter = 0;
        event->state++;
        }
        break;
    case 67:
        if (event->counter == 100) {
        fn_800F93A4(player, 0xaa, 0, 0x0, 0);
        }
        if (event->counter++ > 120) {
        fn_8012A5D0(12, 3.921f);
        fn_800D8464((StageCueActor *)player, fn_8011825C(0x20));
        fn_801920D0(1, lbl_80248290, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 68:
        if (fn_8012A650()) {
        fn_8012A5D0(37, 4.56599998f);
        fn_800D8464((StageCueActor *)player, fn_8011825C(0x26));
        fn_801920D0(1, lbl_802482B4, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 69:
        if (fn_8012A650()) {
        fn_8012A5D0(38, 4.23700047f);
        fn_800D8464((StageCueActor *)player, fn_8011825C(0x2a));
        fn_801920D0(1, lbl_802482C0, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 70:
        if (fn_8012A650()) {
        fn_8012A5D0(13, 9.60400009f);
        fn_800D8464((StageCueActor *)b, fn_8011825C(0x28));
        fn_801920D0(2, lbl_8024829C, 0);
        fn_800F93A4(b, 0xb3, 0, 0x0, 0);
        fn_8000365C(fn_8011825C(0x5a));
        F(camera, 0x18) = -0.600000024f;
        F(player, 0x60) = 0.0f;
        F(player, 0x64) = 40.0f;
        F(player, 0x68) = 108.0f;
        F(player, 0x70) = 0.0f;
        F(c, 0x60) = 438.0f;
        F(c, 0x64) = 1420.0f;
        F(c, 0x68) = -297.0f;
        F(c, 0x70) = 0.0f;
        entity = findActiveEntityById(0x8);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x9);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0xa);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0xb);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0xc);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0xd);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0xe);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0xf);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x10);
        entity->flags &= ~4u;
        event->counter = 0;
        event->state = 80;
        }
        break;
    case 80:
        if ((float)event->counter++ >= 420.0f) {
            F(b, 0x60) += 20.0f;
            F(b, 0x68) += 5.0f;
            F(b, 0x64) += 5.0f;
        }
        if (fn_8012A650()) {
        fn_8017D8EC(event, 0);
        F(camera, 0x18) = 2.44000006f;
        F(player, 0x60) = 592.0f;
        F(player, 0x64) = 1395.0f;
        F(player, 0x68) = -320.0f;
        F(player, 0x6C) = 0.0f;
        F(player, 0x70) = 2.0f;
        F(player, 0x74) = 0.0f;
        fn_800EA618(e + 0x250, 0, -2);
        F(e, 0x60) = 586.0f;
        F(e, 0x64) = 1375.0f;
        F(e, 0x68) = -324.0f;
        F(e, 0x70) = 1.79999995f;
        F(e, 0x6C) = 0.0f;
        F(e, 0x74) = 0.0f;
        F(c, 0x60) = 438.0f;
        F(c, 0x64) = 1420.0f;
        F(c, 0x68) = -297.0f;
        F(c, 0x70) = 0.629999995f;
        entity = findActiveEntityById(0x8);
        entity->flags |= 4;
        entity = findActiveEntityById(0x9);
        entity->flags |= 4;
        entity = findActiveEntityById(0xa);
        entity->flags |= 4;
        entity = findActiveEntityById(0xb);
        entity->flags |= 4;
        entity = findActiveEntityById(0xc);
        entity->flags |= 4;
        entity = findActiveEntityById(0xd);
        entity->flags |= 4;
        entity = findActiveEntityById(0xe);
        entity->flags |= 4;
        entity = findActiveEntityById(0xf);
        entity->flags |= 4;
        entity = findActiveEntityById(0x10);
        entity->flags |= 4;
        fn_8000365C(fn_8011825C(0x5c));
        event->counter = 0;
        event->state++;
        }
        break;
    case 81:
        if (fn_80188E78(event, 6)) {
        fn_8012A5D0(39, 1.60300004f);
        fn_801920D0(1, lbl_802482CC, 0);
        {
            unsigned char *argument = player;
            register unsigned int input6 asm("r6") = 0x800;
            register unsigned int input7 asm("r7") = 0;
            asm("" : "+r"(argument) : "r"(input6), "r"(input7));
            fn_800F93A4(argument, 0xab, 0, 0x800, 0);
        }
        {
            unsigned char *context = lbl_803381B0;
            unsigned char *screen = lbl_80338248;
        F(camera, 0x18) = 2.44000006f;
        U(player, 0x17C) &= ~0x1800000u;
        U(player, 0x17C) |= 0x600000;
        U(player, 0x17C) &= ~0x180000u;
            U(screen, 0) |= 1;
            F(screen, 4) = (float)(U(context, 0xAC) >> 1);
            F(screen, 8) = (float)(U(context, 0xB0) >> 1);
            U(context, 0xA98) |= 0x100;
        }
        fn_8017D8EC(event, 1);
        event->counter = 0;
        event->state++;
        }
        break;
    case 82:
        if (fn_8012A650()) {
        event->counter = 0;
        event->state++;
        }
        break;
    case 83:
        if (event->counter++ > 15) {
        U(d, 0x8C) |= 6;
        U(g, 0x8C) |= 4;
        fn_800A4308(d);
        fn_800F93A4(d, 0x100, 0, 0x1000, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 84:
        if (event->counter == 30) {
        fn_80005378(2, 30, 10.0f);
        {
            unsigned char *screen = lbl_80338248;
            unsigned char *context = lbl_803381B0;
            U(screen, 0) |= 1;
            F(screen, 4) = (float)(U(context, 0xAC) >> 1);
            F(screen, 8) = (float)(U(context, 0xB0) >> 1);
            U(context, 0xA98) |= 0x400;
        }
        }
        if (event->counter++ > 75) {
        {
            unsigned char *context = lbl_803381B0;
            U(context, 0xA98) &= ~0x400u;
            U(context, 0xA98) &= ~0x100u;
        }
        fn_8012A5D0(12, 2.5f);
        fn_8000365C(fn_8011825C(0x62));
        fn_800E348C(c, 0x11, 0, 0, 0);
        fn_801920D0(1, lbl_802482D8, 0);
        F(camera, 0x18) = 1.75999999f;
        fn_800D8464((StageCueActor *)c, fn_8011825C(24));
        F(c, 0x60) = 438.0f;
        F(c, 0x64) = 1400.0f;
        F(c, 0x68) = -272.0f;
        F(c, 0x70) = 0.0f;
        F(b, 0x60) = 4019.0f;
        F(b, 0x64) = 2604.0f;
        F(b, 0x68) = 0.0f;
        F(b, 0x70) = -1.09000003f;
        U(player, 0x8C) &= ~4u;
        event->counter = 0;
        event->state++;
        }
        break;
    case 85:
        if (fn_8012A650()) {
        fn_800050EC(0, 0, 0);
        fn_80004FF8(661.98999f, 1265.0f, -223.399994f, 0.370000005f, 4.88999987f, 480.0f);
        F(camera, 0x18) = -1.57079637f;
        U(player, 0x8C) |= 4;
        F(b, 0x60) = 4019.0f;
        F(b, 0x64) = 2604.0f;
        F(b, 0x68) = 0.0f;
        F(b, 0x70) = -1.09000003f;
        {
            unsigned char *argument = b;
            asm("" : "+r"(argument));
            fn_800F93A4(argument, 0xfd, 0, 0x0, 0);
        }
        F(player, 0x60) = 0.0f;
        F(player, 0x64) = 0.0f;
        F(player, 0x68) = 0.0f;
        F(player, 0x70) = 0.0f;
        {
            unsigned char *argument = player;
            register unsigned int input6 asm("r6") = 0x1;
            register unsigned int input7 asm("r7") = 0;
            asm("" : "+r"(argument) : "r"(input6), "r"(input7), "m"(F(player, 0x70)));
            fn_800F93A4(argument, 0x0, 0, 0x1, 0);
        }
        fn_800EA618(player + 0x250, e, -1);
        F(e, 0x60) = 1228.0f;
        F(e, 0x64) = 1228.0f;
        F(e, 0x68) = -259.0f;
        F(e, 0x70) = 1.57079637f;
        fn_800EA618(e + 0x250, 0, -2);
        F(d, 0x60) = 490.0f;
        F(d, 0x64) = 2175.0f;
        F(d, 0x68) = -982.0f;
        F(d, 0x6C) = 1.57079637f;
        F(d, 0x70) = 1.57079637f;
        fn_800F93A4(d, 0x5b, 0, 0x1, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 86:
        F(b, 0x60) += 10.0f;
        F(b, 0x64) += 5.0f;
        F(e, 0x60) += 20.0f;
        F(e, 0x64) += 10.0f;
        F(d, 0x60) += 20.0f;
        F(d, 0x64) += 10.0f;
        if (event->counter++ > 60) {
        event->handle = fn_800E28FC(0x4000000, 0, 255, 120, 0);
        event->counter = 0;
        event->state++;
        }
        break;
    case 87:
        F(b, 0x60) += 10.0f;
        F(b, 0x64) += 5.0f;
        F(e, 0x60) += 20.0f;
        F(e, 0x64) += 10.0f;
        F(d, 0x60) += 20.0f;
        F(d, 0x64) += 10.0f;
        if (fn_800E2A20(event->handle)) {
        event->counter = 0;
        event->state = 100;
        }
        break;
    case 100:
        event->state++;
        break;
    case 101:
        if (fn_8018AF60(event, 0))
            break;
        event->state = 110;
        /* fall through */
    case 110:
        fn_800E28FC(0x4000000, 255, 255, 1, 0);
        lbl_803381B0[0x15D] = 4;
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        fn_800E0E2C();
        fn_8018A220(6, 1, 0, 0.0f, 0.0f, 0.0f);
        break;
    }
#undef U
#undef I
#undef F
#undef H
#undef P
}

void fn_8017D8EC(void *event, int enabled)
{
    EntityLookupRecord *entity;

    if (enabled == 1) {
        entity = findActiveEntityById(3);
        entity->flags |= 4;
        entity = findActiveEntityById(4);
        entity->flags |= 4;
        entity = findActiveEntityById(5);
        entity->flags |= 4;
        entity = findActiveEntityById(0x31);
        entity->flags |= 4;
    } else {
        entity = findActiveEntityById(3);
        entity->flags &= ~4u;
        entity = findActiveEntityById(4);
        entity->flags &= ~4u;
        entity = findActiveEntityById(5);
        entity->flags &= ~4u;
        entity = findActiveEntityById(0x31);
        entity->flags &= ~4u;
    }
}

typedef struct SceneEventVector {
    float x, y, z;
} SceneEventVector;

typedef struct SceneEventObject {
    unsigned char pad0[0x7AC];
    SceneEventVector first;
    unsigned char pad7B8[0xC];
    SceneEventVector second;
    unsigned char pad7D0[0x208];
    float value;
} SceneEventObject;

void fn_8017D9D0(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_8009F76C(int);
    extern void *fn_8009F844(int);
    extern void fn_8019CF9C(void *);
    extern void fn_8017DF94(void *);
    extern void fn_8017DF54(SceneEventObject *, const SceneEventVector *, const SceneEventVector *, float);
    extern const SceneEventVector lbl_8020C340[], lbl_8020C34C[];
    SceneEventVector first = lbl_8020C340[0];
    SceneEventVector second = lbl_8020C34C[0];
    SceneEventVector a, b, c;
    unsigned char *event = object;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor;

    if (*(unsigned int *)(context + 0x144) & 0x40000000) {
        fn_8019CF9C(event);
        return;
    }
    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(context + 0xC58) & 0x40000000) {
            *(unsigned int *)(context + 0xA8C) |= 0x80;
            actor = fn_8009F3C4(-1, 0x6B707, 0xCF, 0, 0.0f, 4,
                2400.0f, -1000.0f, 12370.0f, 0x200202, 255, 0);
            if (actor) {
                a = first;
                b = second;
                fn_8017DF54((SceneEventObject *)actor, &a, &b, 1300.0f);
            }
            actor = fn_8009F3C4(-1, 0x6B707, 0xCF, 1, 0.0f, 4,
                2500.0f, -1000.0f, 10620.0f, 0x200202, 255, 0);
            if (actor) {
                a = first;
                c = second;
                fn_8017DF54((SceneEventObject *)actor, &a, &c, 900.0f);
            }
            *(unsigned int *)(lbl_803381B0 + 0xAC0) |= 0x08000000;
            event[0x90]++;
        }
        break;
    case 1:
        if (fn_8009F76C(0xCF) == 1) {
            actor = fn_8009F844(0xCF);
            if (actor) {
                if (actor[0x95] == 1) {
                    actor = fn_8009F3C4(-1, 0x6B707, 0xCF, 0, 0.0f, 4,
                        2400.0f, -1000.0f, 12370.0f, 0x200202, 255, 0);
                    if (actor) {
                        a = first;
                        b = second;
                        fn_8017DF54((SceneEventObject *)actor, &a, &b, 1300.0f);
                    }
                } else {
                    actor = fn_8009F3C4(-1, 0x6B707, 0xCF, 1, 0.0f, 4,
                        2500.0f, -1000.0f, 10620.0f, 0x200202, 255, 0);
                    if (actor) {
                        a = first;
                        b = second;
                        fn_8017DF54((SceneEventObject *)actor, &a, &b, 900.0f);
                    }
                }
            }
            if (++*(short *)(event + 0x9C) > 4) {
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x80000000;
                event[0x90]++;
            }
        }
        fn_8017DF94(event);
        break;
    case 2:
        if (fn_8009F76C(0xCF) == 0) {
            actor = fn_8009F3C4(-1, 0x6B707, 0xD0, 0, 0.0f, 4,
                2700.0f, -1000.0f, 10950.0f, 0x200202, 255, 0);
            if (actor) {
                a = first;
                b = second;
                fn_8017DF54((SceneEventObject *)actor, &a, &b, 1200.0f);
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x40000000;
                event[0x90]++;
            }
        }
        fn_8017DF94(event);
        break;
    case 3:
        if (fn_8009F76C(0xD0) == 0) {
            actor = fn_8009F3C4(-1, 0x6B707, 0xD8, 0, 0.0f, 4,
                3000.0f, -2000.0f, 11800.0f, 0x200202, 255, 0);
            if (actor) {
                a = first;
                b = second;
                fn_8017DF54((SceneEventObject *)actor, &a, &b, 1250.0f);
                event[0x90]++;
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x20000000;
            }
        }
    case 4:
        fn_8017DF94(event);
        break;
    }
}


void fn_8017DF54(SceneEventObject *object, const SceneEventVector *first,
                 const SceneEventVector *second, float value)
{
    object->value = value;
    object->first = *first;
    object->second = *second;
}

void fn_8017DF94(void *object)
{
    typedef struct EventRecord {
        unsigned char pad[0xB0];
        float timer;
    } EventRecord;
    typedef struct Actor {
        unsigned char pad[0x18C];
        float z;
    } Actor;
    typedef struct ZLanes {
        float z[3];
    } ZLanes;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const ZLanes lbl_8020C394;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float,
                           float, float, unsigned int, int, int);
    EventRecord *event = object;
    ZLanes lanes = lbl_8020C394;
    Actor *shared = (Actor *)lbl_802C6280;
    float min = 30000.0f;
    int best = 0;

    event->timer += *(float *)(lbl_803381B0 + 0x52484);
    if (event->timer > 180.0f) {
        short i;

        for (i = 0; i < 3; i++) {
            union { float f; unsigned int u; } copy;
            unsigned int bits;
            float d = shared->z - lanes.z[i];
            register float absolute asm("fr13");

            absolute = d;
            if (d < 0.0f)
                absolute = -d;
            /* Keep the second sign test independent without changing d's bits. */
            copy.f = d;
            bits = copy.u;
            copy.u = bits;
            d = copy.f;
            if (min > absolute) {
                best = i;
                min = d;
                if (min < 0.0f)
                    min = -min;
            }
        }
        fn_8009F3C4(-1, 0x1016B707, 0xDB, 0, 0.0f, 4, 0.0f,
                   700.0f, lanes.z[best], 0x202, 0xFF, 0);
        event->timer = 0.0f;
    }
}

void fn_8017E0C8(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8019CF9C(void *);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8018B180(int, int);
    typedef struct Event {
        char pad0[0x90];
        unsigned char state, phase;
        char pad92[0xA4 - 0x92];
        float timer;
        char padA8[0xD8 - 0xA8];
        unsigned char *actor;
    } Event;
    typedef struct Context {
        char pad0[0x144];
        unsigned int flags144;
        char pad148[0xA80 - 0x148];
        unsigned int flagsA80;
        char padA84[0xAB0 - 0xA84];
        unsigned int flagsAB0;
        char padAB4[0x52484 - 0xAB4];
        float delta;
    } Context;
    Event *event = object;
    Context *context = (Context *)lbl_803381B0;
    unsigned char *actor = event->actor;
    float delta = context->delta;

    switch (event->state) {
    case 0:
        switch (event->phase) {
        case 0:
            event->actor = fn_800F47C8(-1, 0x40007, 0xA2, 0,
                0.0f, 6, 0.0f, 900.0f, 13135.0f, 0x202, 0);
            event->phase++;
            if (((Context *)lbl_803381B0)->flags144 & 0x40000000)
                fn_8019CF9C(event);
            break;
        case 1:
            if (context->flags144 & 0x40000000)
                event->phase++;
            break;
        case 2:
            event->timer += delta;
            if (event->timer > 60.0f) {
                fn_8018A344(3, 3);
                fn_8009FEC0(0xA2, 4, 6);
                ((Context *)lbl_803381B0)->flagsA80 |= 0xE0000;
                fn_800FE8C0(event, ++event->state, 0);
                event->phase++;
            }
            break;
        }
        break;
    case 1:
        switch (event->phase) {
        case 0:
            event->phase++;
            break;
        case 1:
            fn_800050EC(0, 0, 0);
            fn_80004FF8(289.0f, 1100.0f, 10204.0f, 0.11f, 3.87f, 1000.0f);
            event->timer = 0.0f;
            event->phase++;
            break;
        case 2:
            event->timer += 1.0f;
            if (event->timer > 30.0f) {
                fn_80129E1C(actor, 0, 4);
                event->phase++;
            }
            break;
        case 3:
            *(float *)(actor + 0x188) += 4.0f;
            if (*(float *)(actor + 0x188) > *(float *)(actor + 0x7B0) + 330.0f) {
                fn_80129E1C(actor, 1, 4);
                event->timer = 0.0f;
                event->phase++;
            }
            break;
        case 4:
            event->timer += 1.0f;
            if (event->timer > 10.0f)
                event->phase++;
            break;
        case 5:
            fn_8018A744(event, 0);
            fn_800FE8C0(event, ++event->state, 0);
            break;
        }
        break;
    case 2:
        if (context->flagsAB0 & 0x1000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xA2, 4, 6);
            ((Context *)lbl_803381B0)->flagsA80 |= 0xE0000;
            fn_800FE8C0(event, ++event->state, 0);
        }
        break;
    case 3:
        switch (event->phase) {
        case 0:
            event->phase++;
            break;
        case 1:
            fn_800050EC(0, 0, 0);
            fn_80004FF8(34.0f, 1070.0f, 10080.0f, 0.11f, 5.75f, 660.0f);
            event->timer = 0.0f;
            event->phase++;
            break;
        case 2:
            event->timer += 1.0f;
            if (event->timer > 30.0f) {
                fn_80129E1C(actor, 2, 4);
                event->phase++;
            }
            break;
        case 3:
            *(float *)(actor + 0x188) -= 8.0f;
            if (*(float *)(actor + 0x188) < 900.0f) {
                fn_80129E1C(actor, 3, 4);
                event->timer = 0.0f;
                event->phase++;
            }
            break;
        case 4:
            event->timer += 1.0f;
            if (event->timer > 20.0f)
                fn_800FE8C0(event, ++event->state, 0);
            break;
        }
        break;
    case 4:
        fn_8018B180(0x10, 1);
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_8017E564(void *object)
{
    extern void *fn_8009F844(int kind);
    extern int fn_8018F640(void *, int, int, int, int, float, float, float);
    extern double func_801B5398(double);
    extern void fn_800E9730(void *, float *, int, int);
    extern unsigned char *lbl_803381B0;
    unsigned char *event = object;
    unsigned char *actor = fn_8009F844(0x89);
    float delta[3];
    double y;

    switch (*(short *)(event + 0x1A0)) {
    case 0:
        actor = fn_8009F844(12);
        if (!actor)
            ++*(short *)(event + 0x1A0);
        break;
    case 1:
        fn_8018F640(event, 0, 3, -1, 1, 1200.0f, 9500.0f, 0.0f);
        break;
    }
    if (actor && !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)) {
        switch (*(short *)(event + 0x1A0)) {
        case 0:
            ++*(short *)(event + 0x1A0);
            *(float *)(event + 0xB8) = 1200.0f;
            break;
        case 1:
            y = *(float *)(actor + 0x188);
            *(float *)(actor + 0x188) = y + func_801B5398(
                *(short *)(event + 0x1A4) * 3.1415927f / 180.0f);
            if (++*(short *)(event + 0x1A4) >= 360) {
                *(float *)(actor + 0x188) = 1200.0f;
                *(short *)(event + 0x1A4) -= 360;
            }
            delta[0] = *(float *)(actor + 0x184) - *(float *)(actor + 0x1B4);
            delta[1] = *(float *)(actor + 0x188) - *(float *)(actor + 0x1B8);
            delta[2] = *(float *)(actor + 0x18C) - *(float *)(actor + 0x1BC);
            fn_800E9730(*(void **)(actor + 0x304), delta, 1, 1);
            break;
        }
    }
}

void fn_8017E720(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_8018A744(void *, int);
    unsigned char *event = object;

    switch (event[0x90]) {
    case 0:
        fn_8018A344(3, 3);
        event[0x90]++;
        break;
    case 1:
        *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, 255, 90, 0);
        event[0x90]++;
        break;
    case 2:
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_8018A744(event, 0);
            lbl_803381B0[0xC97] = 1;
            lbl_803381B0[0x158] = 6;
            lbl_803381B0[0x159] = 2;
            event[0x91]++;
        }
        break;
    }
}

void fn_8017E7F8(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8019CF9C(void *);
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018A744(void *, int);
    unsigned char *event = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);

    switch (event[0x91]) {
    case 0: {
        unsigned char *context;
        actor = fn_800F47C8(-1, 0x40007, 0xA2, 0x80,
            0.0f, 255, 0.0f, 0.0f, 2950.0f, 0x202, 0);
        context = lbl_803381B0;
        *(void **)(event + 0xD8) = actor;
        if (*(unsigned int *)(context + 0x13C) & 0x8000) {
            fn_8019CF9C(event);
            break;
        }
        fn_8018A344(1, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 170.0f, 214.0f,
            0.15f, 4.71f, 560.0f);
        *(float *)(player + 0x18C) = 2720.0f;
        event[0x91]++;
        break;
    }
    case 1:
        *(float *)(actor + 0x188) = 285.0f;
        fn_800F93A4(player, 2, 0, 1, 0);
        event[0x91]++;
        break;
    case 2:
        if (++*(short *)(event + 0x9C) > 10) {
            if (*(float *)(player + 0x18C) > 3050.0f) {
                actor[0x91] = 4;
                *(float *)(actor + 0x7B0) = 0.0f;
            }
            *(float *)(player + 0x18C) += 4.0f;
            if (*(float *)(player + 0x18C) > 3100.0f)
                event[0x91]++;
        }
        break;
    case 3:
        fn_8018A744(event, 1);
        *(unsigned int *)(lbl_803381B0 + 0x13C) |= 0x8000;
        fn_8019CF9C(event);
        break;
    }
}

void fn_8017E9D4(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8019CF9C(void *);
    extern void fn_8018B180(int, int);
    extern int fn_80129D10(int, int);
    extern void fn_800D7704(void *, void *, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8019CD98(void *);
    extern void fn_8019C7CC(void *);
    extern void fn_8017FE64(void *, int);
    extern void fn_8017F0F8(void *);
    extern void fn_8017FE10(float, float);
    extern void fn_800D79D8(void);
    extern void fn_80003568(void);
    extern int fn_8018A114(float *, int);
    extern void fn_8018B500(int, int, int);
    extern const SceneEventVector lbl_8020C458[], lbl_8020C464[];
    typedef struct CompletionBits {
        unsigned char pad[0xA90];
        unsigned int bits[8];
    } CompletionBits;
    SceneEventVector first = lbl_8020C458[0];
    SceneEventVector second = lbl_8020C464[0];
    SceneEventVector a, b;
    unsigned char *event = object;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);
    unsigned char *other = *(unsigned char **)(event + 0xDC);
    unsigned char *camera = lbl_802C6280;
    unsigned char *child;

    switch (event[0x90]) {
    case 0:
        if (*(int *)(lbl_803381B0 + 0x144) < 0) {
            *(void **)(event + 0xDC) = fn_800F47C8(-1, 0x40007, 0xA2, 0,
                0.0f, 4, 0.0f, 900.0f, 10055.0f, 0x4202, 0);
            fn_8019CF9C(event);
            break;
        }
        fn_8009F3C4(-1, 0x6B747, 0x86, 0, 0.0f, 0,
            0.0f, 800.0f, 3900.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x6B747, 0x86, 0, 0.0f, 0,
            0.0f, 800.0f, 4700.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x6B747, 0x86, 0, 0.0f, 1,
            0.0f, 800.0f, 5300.0f, 0x202, 255, 0);
        *(void **)(event + 0xD8) = fn_800F47C8(-1, 0x40007, 0x20, 0,
            0.0f, 3, 0.0f, -200.0f, 3548.0f, 0x202, 0);
        *(void **)(event + 0xDC) = fn_800F47C8(-1, 0x40007, 0xA2, 0,
            0.0f, 4, 0.0f, 900.0f, 10055.0f, 0x4202, 0);
        if (*(void **)(event + 0xD8))
            event[0x90]++;
        break;
    case 1:
        switch (event[0x91]) {
        case 0:
            if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x20000000) {
                fn_80129D10(1, 4);
                actor[0x91] = 1;
                *(float *)(actor + 0xA8) = 10.0f;
                a = first;
                b = second;
                fn_800D7704(&a, &b, 1, 1);
                child = *(unsigned char **)(lbl_803381B0 + 8);
                child += *(int *)(lbl_803381B0 + 0xC70) * 0xA88;
                *(unsigned int *)(child + 0x8C) &= ~0x40000u;
                fn_800EA618(child + 0x250, *(void **)(actor + 0x808), 0);
                child[0x95] = 1;
                *(void **)(child + 0x808) = actor;
                child = *(unsigned char **)(lbl_803381B0 + 8) +
                    *(int *)(lbl_803381B0 + 0xC6C) * 0xA88;
                *(unsigned int *)(child + 0x8C) &= ~0x40000u;
                fn_800EA618(child + 0x250, *(void **)(actor + 0x808), 0);
                event[0x91]++;
            }
            break;
        case 1:
            if (fn_8018A114((float *)(actor + 0x60), 3)) {
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 0.0f, 1,
                    0.0f, 730.0f, 6240.0f, 0x202, 255, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 0.0f, 1,
                    0.0f, 995.0f, 6840.0f, 0x202, 255, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 0.0f, 2,
                    0.0f, 1260.0f, 7440.0f, 0x202, 255, 0);
                fn_8018B180(1, 1);
                event[0x91]++;
            }
            break;
        case 2:
            fn_8017FE64(event, 0);
            break;
        case 3:
            event[0x91]++;
            break;
        case 4:
            if (*(float *)(actor + 0x18C) > 8000.0f) {
                fn_8009F3C4(-1, 0x6B747, 0x86, 0, 0.0f, 2,
                    0.0f, 1690.0f, 8500.0f, 0x202, 255, 0);
                fn_8009F3C4(-1, 0x6B747, 0x86, 0, 0.0f, 3,
                    0.0f, 1690.0f, 9300.0f, 0x202, 255, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 0.0f, 3,
                    0.0f, 1300.0f, 9730.0f, 0x202, 255, 0);
                fn_8018B180(2, 1);
                event[0x91]++;
            }
            break;
        case 5:
            fn_8017FE64(event, 1);
            break;
        case 6:
            if (*(float *)(actor + 0x18C) > 9450.0f) {
                child = *(unsigned char **)(lbl_803381B0 + 8) +
                    *(int *)(lbl_803381B0 + 0xC6C) * 0xA88;
                if (child && child[0x94] == 0x5A) {
                    fn_8019CD98(*(void **)(child + 0x780));
                    fn_8019C7CC(child);
                }
                *(unsigned int *)(actor + 0x8C) &= ~0x8000u;
                fn_8018B180(4, 1);
                actor[0x91] = 0;
                fn_80129D10(1, 7);
                event[0x91]++;
            }
            break;
        case 7:
            if (*(int *)(event + 0x204)) {
                fn_8018B500(0x101, 3, 1);
                event[0x90]++;
            }
            break;
        }
        if (event[0x91])
            fn_8017F0F8(event);
        if (event[0x91] >= 1 && event[0x91] <= 6)
            fn_8017FE10(*(float *)(actor + 0x18C) - 340.0f,
                       *(float *)(actor + 0x18C) + 340.0f);
        break;
    case 2:
        if (*(int *)(lbl_803381B0 + 0x144) < 0) {
            fn_80003568();
            if (*(float *)(camera + 0x18C) < *(float *)(other + 0x18C))
                other[0x91] = 1;
            if (*(float *)(camera + 0x18C) > *(float *)(other + 0x18C) + 50.0f)
                other[0x91] = 4;
        } else {
            unsigned char *context = lbl_803381B0;
            *(float *)(context + 0x1BA8) = 50.0f;
            *(float *)(context + 0x1BC8) = 200.0f;
            *(float *)(context + 0x1BB4) = 50.0f;
        }
        if (((CompletionBits *)lbl_803381B0)->bits[other[0x95] >> 5] &
            (0x80000000u >> (other[0x95] & 31))) {
            fn_800D79D8();
            fn_8018B180(8, 1);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_8017F0F8(void *object)
{
    extern int fn_8009F76C(int);
    extern void *fn_8009F844(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B6EC(void *, int);
    unsigned char *event = object;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);
    unsigned char *descriptor = *(unsigned char **)(actor + 0x808);
    float positions[3] = { *(float *)(actor + 0x18C) + 240.0f,
                           *(float *)(actor + 0x18C),
                           *(float *)(actor + 0x18C) - 240.0f };
    void *spawn;

    if (*(int *)(event + 0x204) == 0) {
        switch (*(short *)(event + 0x1A0)) {
        case 0:
            if (fn_8009F76C(0xC2) <= 2) {
                spawn = fn_8009F3C4(-1, 0x6B707, 0xC2,
                    (short)(*(short *)(event + 0x1A2) % 3), 0.0f, 255,
                    0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                    positions[(short)(*(short *)(event + 0x1A2) % 3)], 0x100511, 255, 0);
                if (spawn) {
                    fn_8018B6EC(spawn, 0);
                    if (++*(short *)(event + 0x1A2) > 5) {
                        *(short *)(event + 0x1A2) = 0;
                        ++*(short *)(event + 0x1A0);
                    }
                }
            }
            break;
        case 1:
            if (!fn_8009F844(0xC2))
                ++*(short *)(event + 0x1A0);
            break;
        case 2:
            if (fn_8009F76C(11) <= 1) {
                spawn = fn_8009F3C4(-1, 0x6B707, 11,
                    (short)(*(short *)(event + 0x1A2) % 3), 0.0f, 255,
                    0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                    positions[(short)(*(short *)(event + 0x1A2) % 3)], 0x100511, 255, 0);
                if (spawn) {
                    fn_8018B6EC(spawn, 0);
                    if (++*(short *)(event + 0x1A2) > 1) {
                        *(short *)(event + 0x1A2) = 0;
                        ++*(short *)(event + 0x1A0);
                    }
                }
            }
            break;
        case 3:
            if (!fn_8009F844(11))
                ++*(short *)(event + 0x1A0);
            break;
        case 4:
            if (fn_8009F76C(12) <= 1) {
                spawn = fn_8009F3C4(-1, 0x6B707, 12,
                    (short)(*(short *)(event + 0x1A2) % 3), 0.0f, 255,
                    0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                    positions[(short)(*(short *)(event + 0x1A2) % 3)], 0x100511, 255, 0);
                if (spawn) {
                    fn_8018B6EC(spawn, 0);
                    if (++*(short *)(event + 0x1A2) > 1) {
                        *(short *)(event + 0x1A2) = 0;
                        ++*(short *)(event + 0x1A0);
                    }
                }
            }
            break;
        case 5:
            if (!fn_8009F844(12))
                ++*(short *)(event + 0x1A0);
            break;
        case 6:
            if (fn_8009F76C(15) <= 2) {
                spawn = fn_8009F3C4(-1, 0x6B707, 15,
                    (short)(*(short *)(event + 0x1A2) % 3), 0.0f, 255,
                    0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                    positions[(short)(*(short *)(event + 0x1A2) % 3)], 0x100511, 255, 0);
                if (spawn) {
                    fn_8018B6EC(spawn, 0);
                    if (++*(short *)(event + 0x1A2) > 2) {
                        *(short *)(event + 0x1A2) = 0;
                        ++*(short *)(event + 0x1A0);
                    }
                }
            }
            break;
        case 7:
            if (!fn_8009F844(15))
                ++*(short *)(event + 0x1A0);
            break;
        case 8:
            *(int *)(event + 0x204) = 1;
            ++*(short *)(event + 0x1A0);
            break;
        }
    }
}

void fn_8017F504(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8019CF9C(void *);
    extern void fn_8018B180(int, int);
    extern int fn_80129D10(int, int);
    extern void fn_800D7704(void *, void *, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8019CD98(void *);
    extern void fn_8019C7CC(void *);
    extern void fn_8017FE64(void *, int);
    extern void fn_8017FBA4(void *);
    extern void fn_8017FE10(float, float);
    extern void fn_800D79D8(void);
    extern const SceneEventVector lbl_8020C458[], lbl_8020C464[];
    typedef struct CompletionBits {
        unsigned char pad[0xA90];
        unsigned int bits[8];
    } CompletionBits;
    SceneEventVector first = lbl_8020C458[0];
    SceneEventVector second = lbl_8020C464[0];
    SceneEventVector a, b;
    unsigned char *event = object;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);
    unsigned char *other = *(unsigned char **)(event + 0xDC);
    unsigned char *camera = lbl_802C6280;
    unsigned char *child;

    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000) {
            if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000) {
                *(void **)(event + 0xDC) = fn_800F47C8(-1, 0x40007, 0xA2, 0,
                    0.0f, 255, 0.0f, 1791.0f, 20265.0f, 0x4202, 0);
                fn_8019CF9C(event);
                break;
            }
            fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 6,
                0.0f, 1300.0f, 14300.0f, 0x202, 255, 0);
            fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 6,
                0.0f, 1300.0f, 15000.0f, 0x202, 255, 0);
            fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 7,
                0.0f, 1300.0f, 15600.0f, 0x202, 255, 0);
            *(void **)(event + 0xD8) = fn_800F47C8(-1, 0x40007, 0x20, 1,
                0.0f, 8, 0.0f, 700.0f, 13745.0f, 0x202, 0);
            *(void **)(event + 0xDC) = fn_800F47C8(-1, 0x40007, 0xA2, 0,
                0.0f, 255, 0.0f, 1791.0f, 20265.0f, 0x4202, 0);
            event[0x90]++;
        }
        break;
    case 1:
        switch (event[0x91]) {
        case 0:
            if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x400000) {
                fn_8018B180(0x1F, 1);
                fn_80129D10(1, 4);
                actor[0x91] = 1;
                *(float *)(actor + 0xA8) = 10.0f;
                a = first;
                b = second;
                fn_800D7704(&a, &b, 1, 1);
                child = *(unsigned char **)(lbl_803381B0 + 8);
                child += *(int *)(lbl_803381B0 + 0xC70) * 0xA88;
                *(unsigned int *)(child + 0x8C) &= ~0x40000u;
                fn_800EA618(child + 0x250, *(void **)(actor + 0x808), 0);
                child[0x95] = 1;
                *(void **)(child + 0x808) = actor;
                child = *(unsigned char **)(lbl_803381B0 + 8) +
                    *(int *)(lbl_803381B0 + 0xC6C) * 0xA88;
                *(unsigned int *)(child + 0x8C) &= ~0x40000u;
                fn_800EA618(child + 0x250, *(void **)(actor + 0x808), 0);
                event[0x91]++;
            }
            break;
        case 1:
            if (*(float *)(actor + 0x18C) > 15900.0f) {
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 7,
                    0.0f, 1660.0f, 16430.0f, 0x202, 255, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 7,
                    0.0f, 1920.0f, 17040.0f, 0x202, 255, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 8,
                    0.0f, 2170.0f, 17630.0f, 0x202, 255, 0);
                fn_8018B180(1, 1);
                event[0x91]++;
            }
            break;
        case 2:
            fn_8017FE64(event, 0);
            break;
        case 3:
            event[0x91]++;
            break;
        case 4:
            if (*(float *)(actor + 0x18C) > 18200.0f) {
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 8,
                    0.0f, 2150.0f, 19500.0f, 0x202, 255, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 0.0f, 8,
                    0.0f, 2150.0f, 20000.0f, 0x202, 255, 0);
                fn_8018B180(0x80, 1);
                event[0x91]++;
            }
            break;
        case 5:
            fn_8017FE64(event, 1);
            break;
        case 6:
            if (*(float *)(actor + 0x18C) > 19650.0f) {
                child = *(unsigned char **)(lbl_803381B0 + 8) +
                    *(int *)(lbl_803381B0 + 0xC6C) * 0xA88;
                if (child && child[0x94] == 0x5A) {
                    fn_8019CD98(*(void **)(child + 0x780));
                    fn_8019C7CC(child);
                }
                actor[0x91] = 0;
                *(unsigned int *)(actor + 0x8C) &= ~0x8000u;
                fn_80129D10(1, 7);
                event[0x91]++;
            }
            break;
        case 7:
            if (*(int *)(event + 0x204))
                event[0x90]++;
            break;
        }
        if (event[0x91])
            fn_8017FBA4(event);
        if (event[0x91] >= 1 && event[0x91] <= 6)
            fn_8017FE10(*(float *)(actor + 0x18C) - 340.0f,
                       *(float *)(actor + 0x18C) + 340.0f);
        break;
    case 2:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000) {
            if (*(float *)(camera + 0x18C) < *(float *)(other + 0x18C))
                other[0x91] = 1;
            if (*(float *)(camera + 0x18C) > *(float *)(other + 0x18C) + 50.0f)
                other[0x91] = 4;
        }
        if (((CompletionBits *)lbl_803381B0)->bits[other[0x95] >> 5] &
            (0x80000000u >> (other[0x95] & 31))) {
            fn_800D79D8();
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_8017FBA4(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8009F76C(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B6EC(void *, int);
    unsigned char *event = object;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);
    unsigned char *descriptor = *(unsigned char **)(actor + 0x808);
    void *secondary = 0;
    float positions[3] = { *(float *)(actor + 0x18C) + 240.0f,
                           *(float *)(actor + 0x18C),
                           *(float *)(actor + 0x18C) - 240.0f };
    void *primary;
    short variant;

    if (*(short *)(event + 0x1A0) == 0 && fn_8009F76C(13) <= 0) {
        if (*(short *)(event + 0x1A2) == 2) {
            if (*(signed char *)(lbl_803381B0 + 0xF1) > 1) {
                primary = fn_8009F3C4(-1, 0x6B707, 13, 2, 0.0f, 255,
                    0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                    positions[0], 0x102511, 255, 0);
                secondary = fn_8009F3C4(-1, 0x6B707, 13, 2, 0.0f, 255,
                    0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                    positions[2], 0x100511, 255, 0);
            } else {
                primary = fn_8009F3C4(-1, 0x6B707, 13, 2, 0.0f, 255,
                    0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                    positions[*(short *)(event + 0x1A2)], 0x102511, 255, 0);
            }
        } else {
            variant = *(short *)(event + 0x1A2) % 3;
            primary = fn_8009F3C4(-1, 0x6B707, 13, variant, 0.0f, 255,
                0.0f, *(float *)(descriptor + 0x64) + 50.0f,
                positions[variant], 0x100511, 255, 0);
        }
        if (secondary)
            fn_8018B6EC(secondary, 0);
        if (primary) {
            fn_8018B6EC(primary, 0);
            if (++*(short *)(event + 0x1A2) > 2) {
                *(int *)(event + 0x204) = 1;
                *(short *)(event + 0x1A2) = 0;
                ++*(short *)(event + 0x1A0);
            }
        }
    }
}

extern unsigned char *lbl_803381B0;

void fn_8017FE10(float first, float second)
{
    unsigned char *object;
    float *values;

    object = *(unsigned char **)(lbl_803381B0 + 8) +
             *(int *)(lbl_803381B0 + 0xC70) * 0xA88;
    if (object) {
        values = *(float **)(object + 0x780);
        if (values)
            values[1] = first;
    }
    object = *(unsigned char **)(lbl_803381B0 + 8) +
             *(int *)(lbl_803381B0 + 0xC6C) * 0xA88;
    if (object) {
        values = *(float **)(object + 0x780);
        if (values)
            values[1] = second;
    }
}

void fn_8017FE64(void *object, int mode)
{
    extern void fn_800050EC(int, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_80003568(void);
    extern void fn_800FE8C0(void *, int, int);
    typedef struct EventRecord {
        char pad0[0x90];
        unsigned char state, phase, subphase;
        char pad93[0xA4 - 0x93];
        float timer;
        char padA8[0xD8 - 0xA8];
        unsigned char *actor;
    } EventRecord;
    typedef struct GameContext {
        char pad0[0xA78];
        unsigned int flagsA78;
        char padA7C[0xAA4 - 0xA7C];
        unsigned int flagsAA4;
        char padAA8[0x1BA8 - 0xAA8];
        float camera1ba8, camera1bac;
        char pad1BB0[4];
        float camera1bb4;
        char pad1BB8[8];
        float camera1bc0;
        char pad1BC4[4];
        float camera1bc8;
        char pad1BCC[0x52484 - 0x1BCC];
        float delta;
    } GameContext;
    EventRecord *event = object;
    GameContext *context = (GameContext *)lbl_803381B0;
    unsigned char *actor = event->actor;
    float delta = context->delta;

    switch (event->subphase) {
    case 0:
        context->flagsA78 |= 0x800000;
        fn_800050EC(0, 1, 1);
        ((GameContext *)lbl_803381B0)->camera1ba8 = -120.0f;
        ((GameContext *)lbl_803381B0)->camera1bac = -100.0f;
        ((GameContext *)lbl_803381B0)->camera1bb4 = -200.0f;
        ((GameContext *)lbl_803381B0)->camera1bc0 = -0.95f;
        ((GameContext *)lbl_803381B0)->camera1bc8 = 250.0f;
        event->timer = 0.0f;
        event->subphase++;
        break;
    case 1:
        event->timer += delta;
        if (context->flagsAA4 & 0x08000000) {
            event->timer += delta;
            event->timer += delta;
        }
        if (event->timer > 60.0f) {
            if (mode == 0)
                fn_800E348C(actor, 1, 0, 2, 0);
            else
                fn_800E348C(actor, 3, 0, 2, 0);
            event->timer = 0.0f;
            fn_80129D10(1, 6);
            event->subphase++;
        }
        break;
    case 2:
        event->timer += delta;
        if (context->flagsAA4 & 0x08000000) {
            event->timer += delta;
            event->timer += delta;
        }
        if (event->timer > 60.0f) {
            fn_80003568();
            fn_800050EC(0, 2, 1);
            fn_800FE8C0(event, event->state, ++event->phase);
        }
        break;
    }
}
