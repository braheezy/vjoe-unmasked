#include "include_asm.h"

void fn_80040494(void *actor)
{
    typedef struct Action14Actor {
        unsigned char pad0[0x60];
        float x, y, z;
        unsigned char pad6c[4];
        float angle;
        unsigned char pad74[0xc];
        float scale;
        void *model;
        unsigned char pad88[8];
        unsigned char major, action, stage, substage, kind;
        unsigned char pad95[0xf];
        float timer;
        unsigned char pada8[0xd4];
        unsigned int model_flags;
        unsigned char pad180[0x616];
        unsigned char hit;
        unsigned char pad797[0x1d];
        float speed;
        unsigned char pad7b8[0xc];
        float movement;
        unsigned char pad7c8[8];
        unsigned char field7d0;
        unsigned char pad7d1[0x5f];
        unsigned char active;
        unsigned char pad831[0x810];
        unsigned char mode;
    } Action14Actor;
    typedef struct Effect {
        unsigned char pad0[0x44];
        float height, offset;
        unsigned char pad4c[0x4c];
        float scale;
        unsigned char pad9c[0x28];
        float opacity;
        unsigned char padc8[8];
        unsigned int flags;
    } Effect;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_802148A8[], lbl_80214580[], lbl_802145B8[], lbl_802145F0[], lbl_802147E8[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8005D564(void *, int, int);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern void fn_80012E44(void *, int);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800133F8(unsigned char *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE808(void *, float, float);
    Action14Actor *a = actor;
    float frame = *(float *)(lbl_803381B0 + 0x52484);
    Action14Actor *player = (Action14Actor *)lbl_802C6280;
    float delta;
    Effect *effect;
    switch (a->stage) {
    case 0:
        fn_800E348C((unsigned char *)a, 0x50, 0, 0, 4);
        if (a->kind == 0x14) {
            fn_8005D564(a, 0, 0);
            a->model_flags &= ~0x1000;
            a->model_flags |= 0x800;
        } else {
            fn_80018CF0(a, 2, 0);
            a->model_flags |= 0x4000;
            a->model_flags &= ~0x8000;
        }
        if (a->substage) a->timer = 20.0f;
        else a->timer = 40.0f;
        fn_80129E1C(a, 0x1a, 0);
        a->active = 0xff;
        a->stage++;
        /* fall through */
    case 1:
        a->angle += fn_800E9358(&a->x, &player->x, a->angle,
                              frame * 0.10471975803375244f * 2.0f);
        while (a->angle >= 3.1415927410125732f) a->angle -= 6.2831854820251465f;
        while (a->angle <= -3.1415927410125732f) a->angle += 6.2831854820251465f;
        fn_800E36CC((unsigned char *)a);
        a->timer -= frame;
        if (a->timer <= 0.0f) a->stage++;
        break;
    case 2:
        fn_800FE664(a, lbl_802148A8);
        if (a->angle < 1.5707963705062866f) a->angle = 0.0f;
        else a->angle = 3.1415927410125732f;
        a->timer = 100.0f;
        a->speed = 1.0f;
        a->field7d0 = 0;
        a->hit = 0;
        a->stage++;
        /* fall through */
    case 3:
        if (fn_800E36CC((unsigned char *)a)) {
            a->active = 0;
            if (a->hit == 0) fn_800A241C(a, fn_80012E44, 0x708);
            else if (a->mode == 1) fn_800A26D0(a);
            if (a->kind == 0x14) fn_800FE8D8(a, 1, 1, 2, 0);
            else {
                a->movement = 0.0f;
                delta = a->z - player->z;
                if (delta < 0.0f) delta = -delta;
                if (delta <= a->scale * 120.00000762939453f && player->major != 2)
                    fn_800133F8((unsigned char *)a, 0);
                else fn_800FE8D8(a, 1, 1, 3, 0);
            }
        }
        if (fn_800FE6DC(a, lbl_802148A8, a->hit)) {
            fn_800DD9A0(a, lbl_80214580);
            fn_800DD9A0(a, lbl_802145B8);
            fn_800DD9A0(a, lbl_802145F0);
            if (a->kind == 0x14) fn_800DD9A0(a, lbl_802147E8);
        }
        a->timer += frame;
        if (a->timer >= 4.0f && a->speed > 0.0f) {
            effect = fn_800C503C(0x124, 1, a->model, 0x13);
            if (effect) {
                effect->flags |= 0x2000;
                effect->opacity = 0.8999999761581421f;
                effect->height = 30.0f;
                if (a->angle == 3.1415927410125732f) effect->flags |= 4;
                effect->offset = -50.0f;
                effect->scale = 2.0f;
            }
            a->timer = 0.0f;
        }
        fn_800FE808(a, a->speed * frame, a->angle);
        a->speed += frame * 2.0f;
        if (a->speed > 20.0f) a->speed = 10.0f;
        break;
    }
}

typedef struct Action15Actor {
    unsigned char pad_0[0x64];
    float y;
    unsigned char pad_68[0x8];
    float angle;
    unsigned char pad_74[0x18];
    unsigned int flags;
    unsigned char pad_90[0x2];
    unsigned char stage;
    unsigned char pad_93[0x11];
    float timer;
    unsigned char pad_a8[0x22c];
    float floor;
    unsigned char pad_2d8[0x4be];
    unsigned char hit;
    unsigned char pad_797[0x50];
    unsigned char airborne;
    unsigned int motionflags;
    float vy;
    float speed;
    unsigned char pad_7f4[0x3c];
    signed char active;
    unsigned char pad_831[0x785];
    short counter;
    unsigned char pad_fb8[0x89];
    unsigned char mode;
} Action15Actor;

typedef struct Action15Context { unsigned char pad[0x52484]; float frame; } Action15Context;

extern unsigned char *lbl_803381B0;

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern int fn_800E36CC(unsigned char *);

extern void fn_800FE808(void *, float, float);

extern int fn_80129E1C(void *, int, int);

extern unsigned int fn_8019D630(void);

extern void *fn_800DD9A0(void *, void *);

extern void fn_800A26D0(void *);

extern void fn_800FE8D8(void *, int, int, int, int);

extern unsigned char lbl_80214510[];

void fn_8004093C(Action15Actor *a) {
    float frame = ((Action15Context *)lbl_803381B0)->frame;
    switch (a->stage) {
    case 0:
        a->active = 0;
        a->counter = a->active;
        fn_800E348C((unsigned char *)a, 0x26, 0, 0, 0);
        a->airborne = 1;
        if (a->angle < 1.57079637f) a->angle = 0.0f;
        else a->angle = 3.14159274f;
        a->vy = 11.0f;
        a->motionflags = 0x80000100;
        if (a->angle <= 1.57079637f) a->motionflags = 0x82000100;
        else a->motionflags = 0x81000100;
        a->speed = -6.0f;
        a->timer = 0.0f;
        a->stage++;
        /* fall through */
    case 1:
        if (a->vy > 0.0f) a->vy += frame * 1.4f;
        else a->vy += frame * 1.5999999f;
        fn_800E36CC((unsigned char *)a);
        fn_800FE808(a, a->speed * frame, a->angle);
        a->timer += frame;
        if (a->timer > 20.0f) a->stage++;
        break;
    case 2:
        fn_800E348C((unsigned char *)a, 0x17, 0, 0, 6);
        a->stage++;
        /* fall through */
    case 3:
        a->vy += frame * 1.4f;
        if (fn_800E36CC((unsigned char *)a)) a->stage++;
        break;
    case 4:
        fn_800E348C((unsigned char *)a, 0x18, 0, 0, 6);
        fn_80129E1C(a, 2, 0);
        fn_80129E1C(a, 0xD, 0);
        if (fn_8019D630() & 1) fn_80129E1C(a, 0x10, 0);
        else fn_80129E1C(a, 0x12, 0);
        a->flags &= ~0x8000;
        a->hit = 0;
        a->speed = 12.0f;
        a->stage++;
        /* fall through */
    case 5:
        if (a->hit == 0) fn_800DD9A0(a, lbl_80214510);
        else a->flags |= 0x8000;
        fn_800FE808(a, a->speed * frame, a->angle);
        fn_800E36CC((unsigned char *)a);
        break;
    }
    if (a->y <= a->floor && a->airborne == 0 && a->vy <= 0.0f) {
        a->flags |= 0x8000;
        a->active = 0;
        if (a->mode == 1) fn_800A26D0(a);
        fn_800FE8D8(a, 1, 1, 3, 0);
    }
}

void fn_80040C80(unsigned char *actor) {
    typedef struct Actor16 {
        unsigned char pad_0[0x64];
        float y;
        float z;
        unsigned char pad_6c[0x4];
        float angle;
        unsigned char pad_74[0x18];
        unsigned int flags;
        unsigned char major, action, stage, facing, kind, pattern;
        unsigned char pad_96[0x6];
        short counter, limit, variant;
        unsigned char pad_a2[0x2e];
        unsigned int effectflags;
        unsigned char pad_d4[0xa8];
        unsigned int model_flags;
        unsigned char pad_180[0xf7];
        unsigned char hit;
        unsigned char pad_278[0x5c];
        float floor;
        unsigned char pad_2d8[0x4bc];
        unsigned char group;
        unsigned char pad_795[0x23];
        float launch, target_y, target_z, spare, origin_y, origin_z;
        unsigned char pad_7d0[0x4];
        unsigned char special;
        unsigned char pad_7d5[0x5c];
        unsigned char owner;
        unsigned char pad_832[0x7b6];
        void *effect;
    } Actor16;
    typedef struct Vec16 { float x, y, z; } Vec16;
    typedef struct Effect16Data {
        Vec16 position;
        int bone;
        unsigned char major, action, stage, facing;
        float scale;
    } Effect16Data;
    extern Actor16 lbl_802C6280;
    extern void fn_8005D564(void *, int, int);
    extern void fn_80018CF0(void *, int, int);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    Actor16 *a = (Actor16 *)actor;
    Actor16 *player = &lbl_802C6280;
    Actor16 *child;
    Effect16Data *data;
    Vec16 point;
    switch (a->stage) {
    case 0:
        if (a->angle < 1.5707963705062866f) {
            a->facing = 0;
            a->angle = 0.0f;
        } else {
            a->facing = 1;
            a->angle = 3.1415927410125732f;
        }
        fn_800E348C(actor, a->facing * 3 + 0x52, 0, 0, 0);
        a->flags |= 0x800000;
        if (a->kind == 0x14) {
            fn_8005D564(a, 0, 0);
            a->model_flags &= ~0x1000U;
            a->model_flags |= 0x800;
        } else {
            fn_80018CF0(a, 2, 0);
            a->model_flags |= 0x4000;
            a->model_flags &= ~0x8000U;
        }
        a->special = 1;
        a->stage++;
    case 1:
        if (fn_800E36CC(actor)) a->stage++;
        break;
    case 2:
        fn_800E348C(actor, a->facing * 3 + 0x53, 0, 1, 1);
        a->flags &= ~0x800000U;
        point.x = -15.0f;
        point.y = 10.0f;
        point.z = 15.0f;
        child = fn_800C513C(0x297, 0x15, &point);
        if (child) {
            *(float *)((unsigned char *)child + 0x238) = 40.0f;
            *(float *)((unsigned char *)child + 0x9c) = 0.1f;
            *(unsigned int *)((unsigned char *)child + 0x10c) = 0x1040100;
            child->effectflags |= 4;
            data = (Effect16Data *)((unsigned char *)child + 0x114);
            fn_800EA618((unsigned char *)child + 0x258, a, 8);
            data->position.x = point.x;
            data->position.y = point.y;
            data->position.z = point.z;
            data->bone = 8;
            data->major = a->major;
            data->action = a->action;
            data->stage = a->stage;
            data->facing = a->facing;
            data->scale = 4.0f;
        }
        a->effect = child;
        a->counter = 0;
        a->limit = 4;
        a->variant = fn_8019D630() & 1;
        if (a->variant > 2) a->variant = 0;
        a->stage++;
    case 3:
        if (fn_800E36CC(actor)) {
            fn_80129E1C(a, 0x1e, 0);
            a->origin_y = 0.0f;
            if (a->counter < a->limit) {
                child = fn_8009F3C4(-1, 0x16b017, 0x62, a->variant, 0.0f, 255,
                                    0.0f, a->y + 130.0f, a->z, 0x202, a->owner, a->group);
                if (child) {
                    child->hit = 0;
                    switch (child->pattern) {
                    case 0:
                    case 2:
                        child->launch = 0.0f;
                        child->target_y = player->floor + 350.0f;
                        child->target_z = (player->z - 340.0f) + a->counter * 170.0f;
                        child->pattern = 0;
                        fn_800FE8C0(child, 1, 0);
                        break;
                    case 1:
                        child->launch = 0.0f;
                        child->target_y = (player->floor + 40.0f) + a->counter * 140.0f;
                        if (player->z > a->z) child->target_z = player->z + 400.0f;
                        else child->target_z = player->z - 400.0f;
                        break;
                    default:
                        a->pattern = 2;
                        child->launch = 0.0f;
                        child->target_y = player->floor + func_801B5C1C(a->counter * 1.2566370964050293f) * 270.0f + 150.0f;
                        child->target_z = player->z + func_801B5D1C(a->counter * 1.2566370964050293f) * 270.0f;
                        child->spare = 0.0f;
                        child->origin_y = player->y;
                        child->origin_z = player->z;
                        break;
                    }
                }
                if (a->variant == 2) {
                    child = fn_8009F3C4(-1, 0x16b017, 0x62, 2, 0.0f, 255,
                                        0.0f, a->y + 130.0f, a->z, 0x202, a->owner, a->group);
                    if (child) {
                        child->hit = 0;
                        switch (child->pattern) {
                        case 0:
                            child->launch = 0.0f;
                            child->target_y = player->floor + 390.0f;
                            child->target_z = (player->z - 340.0f) + a->counter * 170.0f;
                            break;
                        case 1:
                        case 2:
                            child->launch = 0.0f;
                            child->target_y = (player->floor + 40.0f) + a->counter * 140.0f;
                            if (player->z > a->z) child->target_z = player->z + 400.0f;
                            else child->target_z = player->z - 400.0f;
                            child->pattern = 1;
                            fn_800FE8C0(child, 1, 1);
                            break;
                        default:
                            a->pattern = 2;
                            child->launch = 0.0f;
                            child->target_y = player->floor + func_801B5C1C(a->counter * 1.2566370964050293f) * 270.0f + 150.0f;
                            child->target_z = player->z + func_801B5D1C(a->counter * 1.2566370964050293f) * 270.0f;
                            child->spare = 0.0f;
                            child->origin_y = player->y;
                            child->origin_z = player->z;
                            break;
                        }
                    }
                }
            }
            if (a->counter >= a->limit) a->stage++;
            a->counter++;
        }
        break;
    case 4:
        fn_800E348C(actor, a->facing * 3 + 0x54, 0, 1, 1);
        child = a->effect;
        if (child && fn_800C3358(child, 0x297)) fn_8019CAC0(child);
        a->effect = 0;
        a->stage++;
    case 5:
        if (fn_800E36CC(actor)) fn_800FE8D8(a, 1, 1, 3, 0);
        break;
    }
}
