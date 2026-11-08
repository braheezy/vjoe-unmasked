#include "include_asm.h"

struct CommonActionTarget {
    unsigned char pad0[0x64];
    float y;
    float z;
    unsigned char pad6c[0x28d0 - 0x6c];
    float transition_y;
    unsigned char pad28d4[0x10];
    unsigned char field_28e4;
    unsigned char field_28e5;
    unsigned short action_counter; /* 0x28e6 */
};

void fn_80012E44(void *actor_pointer, int effect_id)
{
    unsigned char *actor = actor_pointer;
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    struct JointTable { signed char joint[10]; };
    extern const struct JointTable lbl_801F7560;
    struct JointTable joints = lbl_801F7560;
    int i = 0;
    unsigned char *effect;
    int joint;
    float scale;
    if (actor[0x94] == 8 || actor[0x94] == 0x81 || actor[0x94] == 0x4c)
        scale = 1.4f;
    else if (actor[0x94] == 0x14)
        scale = 1.55f;
    else
        scale = 1.0f;
    for (; joints.joint[i] >= 0; i++) {
        joint = joints.joint[i];
        effect = fn_800C503C(effect_id, 4, *(void **)(actor + 0x84), joint);
        *(void **)(actor + 0x8b4 + i * 4) = effect;
        if (effect) {
            fn_800EA618(effect + 0x258, actor, joint);
            if (joint == 4) {
                *(float *)(effect + 0x44) = 20.0f;
                *(float *)(effect + 0x48) = 10.0f;
                *(float *)(effect + 0x98) = 2.6f;
            } else if (joint == 2) {
                *(float *)(effect + 0x44) = 10.0f;
                *(float *)(effect + 0x98) = 2.0f;
            } else if (joint == 1) {
                *(float *)(effect + 0x44) = -10.0f;
                *(float *)(effect + 0x98) = 1.8f;
            } else {
                *(float *)(effect + 0x98) = 1.3f;
            }
            *(float *)(effect + 0x98) *= scale;
        }
    }
}

void fn_80013018(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern const float lbl_801F7594[];
    extern const float lbl_801F7598[];
    extern const float lbl_801F759C[];
    extern int fn_800A1C24(void *, int);
    extern int fn_800E95A8(void *, void *);
    extern float fn_800E90A4(float *, float *);
    extern int fn_8000DD44(unsigned char *);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned char *nearby;
    unsigned char *other;
    int far = 0;
    if ((*(unsigned int *)(lbl_803381B0 + 0xaa8) & 0x1280) || target[0x90] != 1)
        return;
    if (!fn_800A1C24(actor, 15)) {
        fn_800FE8C0(actor, 1, 17);
        return;
    }
    nearby = 0;
    other = *(unsigned char **)(lbl_803381B0 + 0xc78);
    while (other) {
        if ((*(unsigned int *)(other + 0x8c) & 7) == 7 && other != actor &&
            other[0x94] == 15 && fn_800E95A8(actor, other)) {
            if (fn_800E90A4((float *)(actor + 0x60), (float *)(other + 0x60)) <= lbl_801F7594[0])
                nearby = other;
            else
                far = 1;
        }
        other = *(unsigned char **)(other + 0x784);
    }
    if (!nearby) {
        if (actor[0x1042] || actor[0x90] != 1 || actor[0x91] > 1u)
            return;
        if (fn_8000DD44(actor)) {
            if (far)
                fn_800FE8C0(actor, 1, 17);
            else
                fn_800FE8C0(actor, 1, 18);
        } else if (!far) {
            if ((unsigned int)fn_8019D630() > 128u)
                fn_800FE8C0(actor, 1, 17);
            else
                fn_800FE8C0(actor, 1, 23);
        } else
            fn_800FE8C0(actor, 1, 18);
        return;
    }
    if (nearby[0x90] == 2) {
        fn_800FE8C0(actor, 1, 19);
        return;
    }
    if (nearby[0x90] == 1 && nearby[0x91] > 1u) {
        if (fn_8000DD44(actor))
            fn_800FE8C0(actor, 1, 17);
        return;
    }
    if (actor[0x90] == 1 && actor[0x91] > 1u) {
        if (fn_8000DD44(actor))
            fn_800FE8C0(actor, 1, 17);
        return;
    }
    if (*(float *)(nearby + 0x68) > *(float *)(actor + 0x68)) {
        if (!(*(float *)(actor + 0x68) <= *(float *)(target + 0x68) &&
              *(float *)(target + 0x68) <= *(float *)(nearby + 0x68)))
            return;
    } else {
        if (!(*(float *)(nearby + 0x68) <= *(float *)(target + 0x68) &&
              *(float *)(target + 0x68) <= *(float *)(actor + 0x68)))
            return;
    }
    switch (fn_8019D630() & 3) {
    case 0:
        if (!(*(float *)(actor + 0x70) <= lbl_801F7598[0] ?
            *(float *)(target + 0x70) <= lbl_801F7598[0] :
            !(*(float *)(target + 0x70) <= lbl_801F7598[0]))) {
            fn_800FE8C0(actor, 1, 17);
            if (*(float *)(nearby + 0x7dc) <= lbl_801F759C[0])
                fn_800FE8C0(nearby, 1, 19);
        } else {
            fn_800FE8C0(actor, 1, 19);
            if (*(float *)(nearby + 0x7dc) <= lbl_801F759C[0])
                fn_800FE8C0(nearby, 1, 17);
        }
        break;
    case 1:
        if (!(*(float *)(actor + 0x70) <= lbl_801F7598[0] ?
            *(float *)(target + 0x70) <= lbl_801F7598[0] :
            !(*(float *)(target + 0x70) <= lbl_801F7598[0]))) {
            fn_800FE8C0(actor, 1, 17);
            if (*(float *)(nearby + 0x7dc) <= lbl_801F759C[0])
                fn_800FE8C0(nearby, 1, 3);
        } else {
            fn_800FE8C0(actor, 1, 3);
            if (*(float *)(nearby + 0x7dc) <= lbl_801F759C[0])
                fn_800FE8C0(nearby, 1, 17);
        }
        break;
    case 2:
    case 3:
        fn_800FE8C0(actor, 1, 19);
        if (*(float *)(nearby + 0x7dc) <= lbl_801F759C[0])
            fn_800FE8C0(nearby, 1, 19);
        break;
    }
}

void fn_800133F8(unsigned char *actor, int within)
{
    extern struct CommonActionTarget lbl_802C6280;
    extern unsigned char *lbl_803381B0;
    extern void fn_80013018(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    int random;
    if (actor[0x94] == 0xf)
        *(float *)(actor + 0x7c4) = (float)((*(unsigned short *)(target + 0x28e6) >> 3) * 4) + 3.0f;
    else if (actor[0x94] == 0x4c)
        *(float *)(actor + 0x7c4) = (float)(*(unsigned short *)(target + 0x28e6) * 10) + 50.0f;
    else
        *(float *)(actor + 0x7c4) = (float)(*(unsigned short *)(target + 0x28e6) * 25) + 30.0f;
    ++*(unsigned short *)(target + 0x28e6);
    if (actor[0x94] == 0xf) {
        fn_80013018(actor);
    } else if (actor[0x94] == 0x81) {
        if (*(float *)(actor + 0x7cc) >= 2.0f) {
            *(float *)(actor + 0x7cc) = 0.0f;
            fn_800FE8D8(actor, 1, 14, 0, 1);
        } else if (actor[0x7d1] > 5) {
            actor[0x7d1] = 0;
            if (fn_8019D630() & 1)
                fn_800FE8D8(actor, 1, 14, 2, 0);
            else
                fn_800FE8D8(actor, 1, 13, 2, 0);
        } else if (actor[0x7d0] > 1) {
            if (actor[0x1041] == 1)
                fn_800FE8C0(actor, 1, 14);
            else
                fn_800FE8C0(actor, 1, 13);
        } else {
            if (fn_8019D630() & 1)
                fn_800FE8C0(actor, 1, 16);
            else
                fn_800FE8C0(actor, 1, 2);
        }
    } else if (actor[0x94] == 8) {
        fn_800FE8C0(actor, 1, 2);
    } else if (actor[0x94] == 9) {
        fn_800FE8C0(actor, 1, 2);
    } else if (actor[0x94] == 0x14) {
        random = fn_8019D630();
        *(float *)(actor + 0x7c4) = fn_8019D704() * 30.0f + 70.0f;
        switch (actor[0x95]) {
        case 0:
            if (actor[0x7da]) {
                actor[0x7da] = 0;
                fn_800FE8C0(actor, 1, 0x22);
            }
            random &= 3;
            if (random == 2)
                fn_800FE8C0(actor, 1, 0x25);
            else
                fn_800FE8C0(actor, 1, 0x20);
            break;
        case 1:
            if (random & 1)
                fn_800FE8C0(actor, 1, 0x20);
            else
                fn_800FE8C0(actor, 1, 0x1c);
            break;
        case 2:
            *(unsigned int *)(lbl_803381B0 + 0xa8c) |= 0x100;
            if (random & 0x80)
                fn_800FE8C0(actor, 1, 0x25);
            else if (random & 1)
                fn_800FE8C0(actor, 1, 0x22);
            else
                fn_800FE8C0(actor, 1, 0x20);
            break;
        case 3:
            if (actor[0x7da] == 0)
                fn_800FE8C0(actor, 1, 0x20);
            else if (random & 1)
                fn_800FE8C0(actor, 1, 13);
            else
                fn_800FE8C0(actor, 1, 14);
            break;
        case 4:
            if (random & 0x80) {
                if (fn_8019D630() & 1)
                    fn_800FE8C0(actor, 1, 0x20);
                else
                    fn_800FE8C0(actor, 1, 0x1c);
            } else if (random & 1) {
                if (fn_8019D630() & 1)
                    fn_800FE8C0(actor, 1, 13);
                else
                    fn_800FE8C0(actor, 1, 16);
            } else {
                if (fn_8019D630() & 1)
                    fn_800FE8C0(actor, 1, 14);
                else
                    fn_800FE8C0(actor, 1, 16);
            }
            break;
        }
    } else if (actor[0x94] == 0x4c) {
        if (actor[0x95] == 0 && actor[0x7d0] <= 4)
            fn_800FE8C0(actor, 1, 0x1c);
        else
            fn_800FE8C0(actor, 1, 0x1d);
    } else if (within) {
        if (actor[0x95] != 2)
            fn_800FE8C0(actor, 1, 2);
        else
            fn_800FE8C0(actor, 1, 0x1a);
    } else {
        if (actor[0x95] == 2)
            fn_800FE8C0(actor, 1, 0x1a);
        else
            fn_800FE8C0(actor, 1, 2);
    }
}

int fn_800137E0(void* actor, int unused) {
    float lower = *(volatile float*)((char*)actor + 0x2D4);
    float upper = *(volatile float*)((char*)actor + 0xB1C);
    if (upper < lower) {
        return 0;
    }
    return 1;
}

int fn_80013800(unsigned char *actor, int mode)
{
    extern struct CommonActionTarget lbl_802C6280;
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    float height;
    if ((height = *(float *)(target + 0x64)) >= *(float *)(actor + 0x64) + 200.0f) {
        if (mode == 0 && (height = *(float *)(actor + 0xa94)) > *(float *)(actor + 0x64) &&
            height < *(float *)(actor + 0x2e0) &&
            height == *(float *)(target + 0x2d4)) {
            fn_800FE8D8(actor, 1, 20, 0, 1);
            return 1;
        }
        if ((height = *(float *)(actor + 0xa50)) > *(float *)(actor + 0x64) &&
            height < *(float *)(actor + 0x2e0) &&
            height != *(float *)(actor + 0x2d4) &&
            height > *(float *)(actor + 0x2d4) + 150.0f &&
            *(float *)(actor + 0x2d4) + 60.0f < *(float *)(target + 0x2d4)) {
            fn_800FE8D8(actor, 1, 20, 0, 0);
            return 1;
        }
    } else if (*(float *)(target + 0x64) <= *(float *)(actor + 0x64) - 100.0f &&
               (*(unsigned int *)(actor + 0x2fc) & 0xff000000) == 0x7f000000) {
        fn_800FE8C0(actor, 1, 21);
        return 2;
    }
    if ((height = *(float *)(actor + 0xad8)) <= *(float *)(actor + 0x2d4) + 110.0f &&
        height >= *(float *)(actor + 0x2d4) + 45.0f) {
        if (*(float *)(actor + 0x70) < 1.5707964f) {
            if (*(float *)(target + 0x68) > *(float *)(actor + 0x68)) {
                fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        } else {
            if (*(float *)(target + 0x68) < *(float *)(actor + 0x68)) {
                fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        }
    }
    if ((height = *(float *)(actor + 0xa50)) > *(float *)(actor + 0x64) &&
        height < *(float *)(actor + 0x2e0) &&
        height != *(float *)(actor + 0x2d4) &&
        *(float *)(actor + 0x2d4) + 150.0f < height &&
        height < *(float *)(actor + 0x2d4) + 469.99997f &&
        *(float *)(actor + 0x2d4) - 60.0f <= *(float *)(target + 0x2d4) &&
        *(float *)(target + 0x2d4) <= *(float *)(actor + 0x2d4) + 60.0f &&
        (*(float *)(actor + 0xad4) != 0.0f || *(int *)(actor + 0xadc) != 0)) {
        fn_800FE8D8(actor, 1, 20, 0, 0);
        return 1;
    }
    return 0;
}

void fn_80013A64(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;

    extern struct CommonActionTarget lbl_802C6280;
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void (*lbl_80214938[])(unsigned char *, int, float);
    struct CommonActionTarget *target = &lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance;
    int in_range;
    if (*(int *)(lbl_803381B0 + 0xaac) < 0 &&
        *(float *)(actor + 0x64) < target->transition_y + 50.0f &&
        *(float *)(actor + 0x64) > target->transition_y - 50.0f &&
        actor[0x1043] == target->field_28e5 &&
        actor[0x1042] < (unsigned int)target->field_28e4) {
        fn_800E36CC(actor);
        fn_800FE8C0(actor, 1, 5);
        return;
    }
    if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f && actor[0x7e7] == 0) {
        fn_800FE8C0(actor, 1, 8);
        return;
    }
    distance = *(float *)(actor + 0x68) - target->z;
    if (distance < 0.0f)
        distance = -distance;
    in_range = 1;
    if (target->y - 101.0f > *(float *)(actor + 0x64))
        in_range = 0;
    if (target->y + 101.0f < *(float *)(actor + 0x64))
        in_range = 0;
    if (*(unsigned int *)(lbl_803381B0 + 0xaa8) & 0x40000000)
        *(float *)(actor + 0x7c4) = 0.0f;
    if (lbl_803381B0[0x5245a])
        *(float *)(actor + 0xa4) = 600.0f;
    lbl_80214938[actor[0x92]](actor, in_range, distance);
    if (actor[0x92] == 3)
        *(float *)(actor + 0x7c4) -= step;
}

void fn_80013C10(unsigned char *actor, int within, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80013800(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 0xf || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x8a, frame, 1, 6);
        else
            fn_800E348C(actor, 2, frame, 1, 6);
        if (*(float *)(actor + 0x7c4) <= 0.0f) {
            if (actor[0x94] == 0xf)
                *(float *)(actor + 0x7c4) = 3.0f;
            else
                *(float *)(actor + 0x7c4) = 30.0f;
        }
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, step * 4.0f, *(float *)(actor + 0x70));
        if (fn_80013800(actor, 0) == 0) {
            if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                if (distance <= *(float *)(actor + 0x80) * 120.00001f + (float)(int)actor[0x1042] * 120.00001f) {
                    if (*(float *)(actor + 0xa4) >= 180.0f || within) {
                        fn_80129E1C(actor, 9, 0);
                        fn_800FE8D8(actor, 1, 1, 3, 0);
                    }
                }
            } else if (distance <= (float)(int)actor[0x1042] * 110.0f + 240.00002f) {
                if (actor[0x94] == 0xf && (actor[0x95] == 1 || actor[0x95] == 2))
                    fn_800FE8C0(actor, 1, 0x26);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            }
        }
        break;
    }
}

void fn_80013F14(unsigned char *actor, int within, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80013800(unsigned char *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x48, frame, 1, 6);
        else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
            if (actor[0x95] == 2) {
                fn_800E348C(actor, 0x75, frame, 1, 6);
                fn_80018CF0(actor, 1, 1);
            } else
                fn_800E348C(actor, 5, frame, 1, 6);
        } else
            fn_800E348C(actor, 5, frame, 1, 6);
        *(float *)(actor + 0xa4) = 0.0f;
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, step + step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += step;
        if (fn_80013800(actor, 0) == 0) {
            if (distance > ((float)(int)actor[0x1042] * 110.0f + 240.00002f) * 1.3f)
                fn_800FE8D8(actor, 1, 1, 0, 0);
            else if (distance <= *(float *)(actor + 0x80) * 120.00001f + (float)(int)actor[0x1042] * 120.00001f) {
                if (within)
                    fn_800FE8D8(actor, 1, 1, 3, 0);
                else if (*(float *)(actor + 0xa4) >= 180.0f)
                    fn_800FE8D8(actor, 1, 1, 3, 0);
            }
        }
        break;
    }
}

void fn_800141F0(unsigned char *actor, int within, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80013800(unsigned char *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800133F8(unsigned char *, int);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x49, frame, 1, 6);
        else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
            if (actor[0x95] == 2) {
                fn_800E348C(actor, 0x76, frame, 1, 6);
                fn_80018CF0(actor, 1, 1);
            } else
                fn_800E348C(actor, 6, frame, 1, 6);
        } else
            fn_800E348C(actor, 6, frame, 1, 6);
        if (actor[0x94] == 0xf)
            *(float *)(actor + 0xa4) = 20.0f;
        else
            *(float *)(actor + 0xa4) = 30.0f;
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if ((*(unsigned int *)(target + 0x90) & 0xffff0000) == 0x01020000) {
            fn_800FE8D8(actor, 1, 1, 3, 0);
            break;
        }
        *(float *)(actor + 0xa4) -= step;
        if ((*(unsigned int *)(actor + 0x1040) & 0x00ffff00) == 0x10000 && within) {
            fn_800133F8(actor, 1);
            break;
        }
        if (*(unsigned int *)(actor + 0x174) & 0x20) {
            if (*(float *)(actor + 0x7c4) <= 0.0f && actor[0x1042] == 0 && within) {
                fn_800133F8(actor, 0);
                break;
            }
            if (fn_8019D630() & 1)
                fn_800FE8C0(actor, 1, 0x17);
            else
                fn_800FE8C0(actor, 1, 4);
        }
        fn_800FE808(actor, -(step + step), *(float *)(actor + 0x70));
        if (distance > ((float)(int)actor[0x1042] * 110.0f + 240.00002f) * 2.0f)
            fn_800FE8D8(actor, 1, 1, 0, 0);
        else if (distance >= *(float *)(actor + 0x80) * 120.00001f + (float)(int)actor[0x1042] * 120.00001f) {
            if (within)
                fn_800FE8D8(actor, 1, 1, 3, 0);
            else if (*(float *)(actor + 0xa4) >= 180.0f)
                fn_800FE8D8(actor, 1, 1, 3, 0);
            if (fn_80013800(actor, 0))
                fn_800FE8D8(actor, 1, 1, 6, 0);
        } else if (*(float *)(actor + 0xa4) < 0.0f && actor[0x1042] == 0 && within)
            fn_800133F8(actor, 1);
        break;
    }
}

void fn_800145F8(unsigned char *actor, int within, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_800137E0(void *, int);
    extern int fn_80013800(unsigned char *, int);
    extern void fn_800133F8(unsigned char *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x44, frame, 1, 8);
        else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
            if (actor[0x95] == 2) {
                fn_800E348C(actor, 0x74, frame, 1, 12);
                fn_80018CF0(actor, 1, 1);
            } else
                fn_800E348C(actor, 8, frame, 1, 8);
        } else
            fn_800E348C(actor, 8, frame, 1, 8);
        *(float *)(actor + 0xa4) = 32.0f;
        *(float *)(actor + 0xa8) = 90.0f;
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if ((*(unsigned int *)(target + 0x90) & 0xffff0000) == 0x01020000)
            break;
        if (distance > (float)(int)actor[0x1042] * 110.0f + 240.00002f + 40.0f) {
            *(float *)(actor + 0xa4) -= step;
            if (*(float *)(actor + 0xa4) <= 0.0f)
                fn_800FE8D8(actor, 1, 1, 0, 0);
        } else if (fn_800137E0(actor, 0) &&
                   distance < *(float *)(actor + 0x80) * 120.00001f + (float)(int)actor[0x1042] * 120.00001f - 30.000002f) {
            fn_800FE8D8(actor, 1, 1, 2, 0);
        } else if (*(float *)(actor + 0x7c4) <= 0.0f) {
            if (distance <= *(float *)(actor + 0x80) * 120.00001f) {
                if (actor[0x94] == 15)
                    *(float *)(actor + 0x7c4) = 3.0f;
                else
                    *(float *)(actor + 0x7c4) = 10.0f;
                if (within)
                    fn_800133F8(actor, 0);
                else if (fn_80013800(actor, 0) == 0)
                    fn_800FE8D8(actor, 1, 1, 2, 0);
            } else if (actor[0x1042]) {
                if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                    *(float *)(actor + 0xa4) = 32.0f;
                    *(float *)(actor + 0xa8) -= step;
                    if (*(float *)(actor + 0xa8) <= 0.0f)
                        fn_800FE8C0(actor, 1, 16);
                } else {
                    *(float *)(actor + 0xa4) = (float)((*(unsigned short *)(actor + 0x98) & 31) * 24);
                    *(float *)(actor + 0xa4) += 48.0f;
                    fn_800FE8D8(actor, 1, 0, 1, 0);
                }
            } else
                fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        break;
    }
}

void fn_80014A3C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 3, 0, 20, 4);
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = 12.5f;
        *(float *)(actor + 0x7f0) = 2.2f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= 1.5707964f)
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        if (*(float *)(actor + 0x70) < 1.5707964f)
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= 0.0f) {
            fn_800FE8D8(actor, 1, 1, 0, 0);
        } else {
            *(float *)(actor + 0x7ec) += step * (*(float *)(actor + 0x7ec) > 0.0f ? 1.4f : 0.7f);
        }
        break;
    }
}

void fn_80014BD4(unsigned char *actor, int within, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80013800(unsigned char *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 0xf || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x8a, frame, 1, 6);
        else
            fn_800E348C(actor, 2, frame, 1, 6);
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, (step * 4.0f) + (step * 4.0f), *(float *)(actor + 0x70));
        if (fn_80013800(actor, 0) == 0) {
            if (distance <= *(float *)(actor + 0x80) * 120.00001f || actor[0x1042] != 0) {
                if (within)
                    fn_800FE8D8(actor, 1, 1, 3, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            }
        }
        break;
    }
}

void fn_80014DD0(unsigned char *actor, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE808(void *, float, float);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 8 || actor[0x94] == 0x81) {
            fn_800E348C(actor, 0x49, frame, 5, 6);
        } else {
            fn_800E348C(actor, 6, frame, 5, 6);
        }
        *(float *)(actor + 0xa4) = 15.0f;
        actor[0x93]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) < 0.0f || distance > 450.0f) {
            fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        fn_800FE808(actor, -(step * 4.0f), *(float *)(actor + 0x70));
        break;
    }
}

void fn_80014EF8(unsigned char *actor, int kind)
{
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern int fn_8019D630(void);
    extern void *fn_800C513C(int, int, float *);
    float position[3];
    unsigned char *effect;
    float *velocity;
    unsigned char variant;
    position[0] = *(float *)(actor + 0x60);
    position[1] = fn_8019D6A4() * 100.0f + *(float *)(actor + 0x64) + 30.0f;
    position[2] = fn_8019D6A4() * 50.0f + *(float *)(actor + 0x68);
    effect = fn_800C513C(kind, 15, position);
    if (effect) {
        velocity = (float *)(effect + 0x114);
        *(unsigned int *)(effect + 0x248) |= 0x40000;
        variant = actor[0x794];
        *(unsigned int *)(effect + 0xd0) |= 0x2000;
        effect[0x24c] = variant;
        *(float *)(effect + 0x5c) = fn_8019D704() * 2.0f + 12.0f;
        if (*(float *)(actor + 0x70) >= 1.5707964f) {
            *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x60) = 4.0f;
        } else {
            *(float *)(effect + 0x60) = -4.0f;
        }
        *(float *)(effect + 0x60) += fn_8019D704() * 2.0f;
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
        *(float *)(effect + 0x98) = 0.8f;
        *(float *)(effect + 0x70) = 1.8f;
        velocity[0] = *(float *)(effect + 0x58);
        velocity[1] = *(float *)(effect + 0x5c);
        velocity[2] = *(float *)(effect + 0x60);
    }
}

void fn_80015054(unsigned char *actor, int force)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C513C(int, int, float *);
    extern int fn_8019D630(void);
    extern void fn_80014EF8(unsigned char *, int);
    extern int fn_80129D10(int, int);
    float scale;
    float position[3];
    unsigned char *effect;
    int kind;
    unsigned char variant;
    if (actor[0x94] == 0xb)
        scale = 1.2f;
    else
        scale = 1.0f;
    kind = 0xc6;
    if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) || force)
        *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) | 0x80000) & ~0x08000000u;
    if (*(short *)(actor + 0xfac) < (*(short *)(actor + 0xfae) / 4) * 3) {
        kind = 0xc7;
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) || force) {
            *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) | 0x40000) & ~0x04000000u;
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + 120.0f;
            if (*(float *)(actor + 0x70) >= 1.5707964f)
                position[2] = *(float *)(actor + 0x68) + 90.0f;
            else
                position[2] = *(float *)(actor + 0x68) - 90.0f;
            effect = fn_800C513C(0x160, 0, position);
            if (effect) {
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                variant = actor[0x794];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                effect[0x24c] = variant;
                if (*(float *)(actor + 0x70) < 1.5707964f)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                *(float *)(effect + 0x98) = scale * 1.5f;
            }
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + 40.0f;
            position[2] = *(float *)(actor + 0x68);
            effect = fn_800C513C(0x161, 0, position);
            if (effect) {
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                variant = actor[0x794];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                effect[0x24c] = variant;
                if (*(float *)(actor + 0x70) < 1.5707964f)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                *(float *)(effect + 0x98) = scale * 2.0f;
            }
        }
    }
    if (*(short *)(actor + 0xfac) < (*(short *)(actor + 0xfae) / 4) * 2) {
        kind = 0xc9;
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) || force) {
            *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) | 0x230000) & ~0x80000000u;
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + 120.0f;
            if (*(float *)(actor + 0x70) >= 1.5707964f)
                position[2] = *(float *)(actor + 0x68) + 90.0f;
            else
                position[2] = *(float *)(actor + 0x68) - 90.0f;
            effect = fn_800C513C(0x160, 0, position);
            if (effect) {
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                variant = actor[0x794];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                effect[0x24c] = variant;
                if (*(float *)(actor + 0x70) < 1.5707964f)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                *(float *)(effect + 0x98) = scale * 2.5f;
            }
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + 40.0f;
            position[2] = *(float *)(actor + 0x68);
            effect = fn_800C513C(0x161, 0, position);
            if (effect) {
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                variant = actor[0x794];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                effect[0x24c] = variant;
                if (*(float *)(actor + 0x70) < 1.5707964f)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                *(float *)(effect + 0x98) = scale * 4.0f;
            }
        }
    }
    if (*(short *)(actor + 0xfac) < *(short *)(actor + 0xfae) / 4) {
        kind = 0xc8;
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) || force) {
            *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) | 0x100000) & ~0x40000000u;
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + 120.0f;
            if (*(float *)(actor + 0x70) >= 1.5707964f)
                position[2] = *(float *)(actor + 0x68) + 90.0f;
            else
                position[2] = *(float *)(actor + 0x68) - 90.0f;
            effect = fn_800C513C(0x160, 0, position);
            if (effect) {
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                variant = actor[0x794];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                effect[0x24c] = variant;
                if (*(float *)(actor + 0x70) < 1.5707964f)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                *(float *)(effect + 0x98) = scale * 2.5f;
            }
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + 40.0f;
            position[2] = *(float *)(actor + 0x68);
            effect = fn_800C513C(0x161, 0, position);
            if (effect) {
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                variant = actor[0x794];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                effect[0x24c] = variant;
                if (*(float *)(actor + 0x70) < 1.5707964f)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                *(float *)(effect + 0x98) = scale * 6.0f;
            }
        }
    }
    if (fn_8019D630() & 1)
        fn_80014EF8(actor, kind);
    if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) || force) {
        if (*(short *)(actor + 0xfac) < *(short *)(actor + 0xfae) / 4)
            fn_80129D10(0, 0x55);
        else if (*(short *)(actor + 0xfac) < (*(short *)(actor + 0xfae) / 4) * 2)
            fn_80129D10(0, 0x54);
    }
}

void fn_8001560C(unsigned char *actor)
{
    extern struct CommonActionTarget lbl_802C6280;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F776C[], lbl_801F7770[], lbl_801F7774[];
    extern const float lbl_801F7778[], lbl_801F778C[], lbl_801F7790[];
    extern const double lbl_801F7798[];
    extern const float lbl_801F77A0[], lbl_801F77A4[];
    extern const unsigned short lbl_80214920[];
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern void fn_800A26D0(void *);
    extern int fn_800A28E8(int);
    extern void fn_800FA450(void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern void fn_80012E44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800E9668(void *, float *);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_800E95A8(void *, void *);
    extern void fn_800133F8(unsigned char *, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned char *effect;
    unsigned int animation;
    unsigned int random;
    unsigned int threshold;
    unsigned int quotient;
    int within;
    float distance;

    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_80015054(actor, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (actor[0x1041] == 2)
            fn_800A26D0(actor);
        if (*(float *)(actor + 0x7dc) <= lbl_801F776C[0]) {
            if (actor[0x94] == 8 || actor[0x94] == 0x81)
                threshold = 300;
            else
                threshold = 150;
            *(unsigned short *)(actor + 0xfb4) += fn_800A28E8(threshold);
        } else
            fn_800FA450(target, 1);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u)) {
            if (actor[0x105a] == 0)
                animation = 0x1d;
            else
                animation = 0x1e;
        } else if (actor[0x105a] == 0) {
            if (*(float *)(actor + 0x70) <= lbl_801F7770[0]) {
                *(float *)(actor + 0x70) = lbl_801F776C[0];
                if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
                    animation = 0x19;
                else
                    animation = 0x1a;
            } else {
                *(float *)(actor + 0x70) = lbl_801F7774[0];
                if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
                    animation = 0x1a;
                else
                    animation = 0x19;
            }
        } else {
            if (*(float *)(actor + 0x70) <= lbl_801F7770[0]) {
                *(float *)(actor + 0x70) = lbl_801F776C[0];
                if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
                    animation = 0x1b;
                else
                    animation = 0x1c;
            } else {
                *(float *)(actor + 0x70) = lbl_801F7774[0];
                if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
                    animation = 0x1c;
                else
                    animation = 0x1b;
            }
        }
        if (actor[0x94] == 0x14) {
            fn_800E348C(actor, 0x86, 0, 0x10, 0);
            if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
                *(float *)(actor + 0x70) = lbl_801F776C[0];
            else
                *(float *)(actor + 0x70) = lbl_801F7774[0];
            fn_80129E1C(actor, 0x37, 0);
        } else {
            fn_800E348C(actor, animation, 0, 0x10, 0);
            if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0x14, 0);
                else
                    fn_80129E1C(actor, 0x1d, 0);
            } else if ((fn_8019D630() & 3u) > 1)
                fn_80129E1C(actor, 3, 0);
        }
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        ++actor[0x7d8];
        if (actor[0x94] == 0x14 && *(unsigned short *)(actor + 0x1056) >= 300) {
            *(unsigned short *)(actor + 0x1056) -= 300;
            actor[0x7d9] = (actor[0x7d9] + 1) & 1;
            ++actor[0x7da];
        }
        ++actor[0x92];
        if (actor[0x94] != 0x4c && actor[0x94] != 0x14) {
            random = (unsigned int)(fn_8019D6A4() * lbl_801F7778[0]);
            quotient = (short)(*(short *)(actor + 0xfb4) / 100);
            if (quotient > 6)
                quotient = 10000;
            else
                quotient = lbl_80214920[quotient];
            if (random <= quotient) {
                within = 1;
                if (*(float *)(target + 0x64) - 100.5f > *(float *)(actor + 0x64))
                    within = 0;
                if (*(float *)(target + 0x64) + 100.5f < *(float *)(actor + 0x64))
                    within = 0;
                if (within)
                    actor[0x92] = 2;
            }
        }
        if (*(float *)(actor + 0x7dc) <= lbl_801F776C[0]) {
            if (actor[0x94] == 8) {
                fn_800A23F8(actor, fn_80012E44, 12000, 500, lbl_801F778C[0]);
            } else if (actor[0x94] == 0xf || actor[0x94] == 0x81) {
                if (*(float *)(actor + 0x7cc) >= lbl_801F7790[0])
                    actor[0x92] = 2;
                else if (actor[0x7d8] > 2) {
                    actor[0x7d8] = 0;
                    fn_800FE8C0(actor, 1, 0x17);
                }
            } else if (actor[0x94] == 0x4c) {
                fn_800A23F8(actor, fn_80012E44, 12000, 20000, lbl_801F778C[0]);
                if (actor[0x7d5]) {
                    if (actor[0x7d8] > 3) {
                        actor[0x7d8] = 0;
                        actor[0x7d5] = 0;
                        fn_800FE8C0(actor, 1, 0x17);
                    }
                } else
                    fn_800FE8C0(actor, 1, 0x23);
            } else if (actor[0x94] == 0x14) {
                fn_800A23F8(actor, fn_80012E44, 12000, 2000, lbl_801F778C[0]);
                if (actor[0x7d8] > 3) {
                    switch (fn_8019D630() & 3) {
                    case 0: fn_80129E1C(actor, 0x3f, 0); break;
                    case 1: default: fn_80129E1C(actor, 0x40, 0); break;
                    case 2: case 3: fn_80129E1C(actor, 0x41, 0); break;
                    }
                    actor[0x7d8] = 0;
                    actor[0x7d5] = 0;
                    if (actor[0x95] == 0)
                        fn_800FE8C0(actor, 1, 0x17);
                    else
                        fn_800FE8C0(actor, 1, 0x23);
                }
            } else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
                if (actor[0x95] == 1)
                    fn_800A23F8(actor, fn_80012E44, 12000, 500, lbl_801F778C[0]);
                else if (actor[0x95] == 2)
                    fn_800A23F8(actor, fn_80012E44, 12000, (fn_8019D630() & 3u) * 100 + 300, lbl_801F778C[0]);
                else
                    fn_800A23F8(actor, fn_80012E44, 12000, 30000, lbl_801F778C[0]);
            } else
                fn_800A23F8(actor, fn_80012E44, 12000, 20000, lbl_801F778C[0]);
        }
    case 1:
    case 2:
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor)) {
            if (*(short *)(actor + 0x1050) > 0)
                actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if (*(float *)(actor + 0x7dc) <= lbl_801F776C[0]) {
                if (actor[0x92] == 2) {
                    if (actor[0x94] == 0xf) {
                        *(float *)(actor + 0x7cc) = lbl_801F776C[0];
                        fn_800FE8D8(actor, 1, 1, 1, 0);
                        if (fn_800E95A8(actor, target)) {
                            distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
                            if (distance < lbl_801F776C[0])
                                distance = -distance;
                            if (distance < lbl_801F7798[0]) {
                                if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
                                    *(float *)(actor + 0x2ec) = lbl_801F776C[0];
                                else
                                    *(float *)(actor + 0x2ec) = lbl_801F7774[0];
                                fn_800FE8D8(actor, 1, 2, 2, fn_8019D630() & 3);
                            }
                        }
                    } else
                        fn_800133F8(actor, 0);
                } else if (actor[0x94] == 0x4c && actor[0x7d5])
                    fn_800FE8C0(actor, 1, 0x1e);
                else if ((actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3 || actor[0x94] == 9) &&
                         (*(unsigned int *)(actor + 0xfa8) & 0xffff0000u) == 0x01020000u)
                    fn_800133F8(actor, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            } else
                fn_800FE8C0(actor, 1, 7);
        }
        break;
    case 3:
        fn_800E348C(actor, 0x19, 0, 0x10, 0);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x37, 0);
        else if ((fn_8019D630() & 3u) > 1)
            fn_80129E1C(actor, 3, 0);
        actor[0x7d4] = 1;
        effect = fn_800C503C(0x107, 1, *(void **)(actor + 0x84), 4);
        if (effect) {
            *(unsigned int *)(effect + 0xd0) |= 0x2008;
            if (*(float *)(actor + 0x70) >= lbl_801F7770[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x238) = lbl_801F77A0[0];
            *(float *)(effect + 0x98) = lbl_801F77A4[0];
        }
        ++actor[0x92];
    case 4:
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if (*(float *)(actor + 0x7dc) <= lbl_801F776C[0])
                fn_800FE8D8(actor, 1, 1, 1, 0);
            else
                fn_800FE8C0(actor, 1, 7);
        }
        break;
    }
}

void fn_80015F7C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern void fn_800A26D0(void *);
    extern int fn_800A28E8(int);
    extern void fn_800FA450(void *, int);
    extern void fn_80012E44(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE808(void *, float, float);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned char *effect;
    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_80015054(actor, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (actor[0x1041] == 2)
            fn_800A26D0(actor);
        if (*(float *)(actor + 0x7dc) <= 0.0f) {
            *(unsigned short *)(actor + 0xfb4) += fn_800A28E8(actor[0x94] == 8 || actor[0x94] == 0x81 ? 300 : 150);
        } else {
            fn_800FA450(target, 1);
        }
        fn_800A241C(actor, fn_80012E44, 0x708);
        if (actor[0x94] == 0x14 && *(unsigned short *)(actor + 0x1056) >= 300) {
            *(unsigned short *)(actor + 0x1056) -= 300;
            actor[0x7d9] = (actor[0x7d9] + 1) & 1;
            actor[0x7da]++;
        }
        *(float *)(actor + 0xa4) = 3.0f;
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x38, 0);
        else if ((fn_8019D630() & 3) > 1u)
            fn_80129E1C(actor, 4, 0);
        fn_800E348C(actor, 0x1f, 0, 0, (unsigned int)*(float *)(actor + 0xa4));
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = 15.6f;
        *(float *)(actor + 0x7f0) = -0.2f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x7d8]++;
        if (*(float *)(actor + 0x7dc) <= 0.0f &&
            (actor[0x94] == 8 || actor[0x94] == 0x81 || actor[0x94] == 0x14))
            actor[0x92] = 7;
        else
            actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == *(float *)(actor + 0xa4) + 1.0f) {
            effect = fn_800C503C(0x12d, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0x44) = -130.0f;
                *(float *)(effect + 0x48) = -10.0f;
                *(float *)(effect + 0x94) = 3.0f;
                *(float *)(effect + 0x98) = 1.6f;
                *(float *)(effect + 0xc4) = 0.92f;
                *(short *)(effect + 0xd4) = -1;
            }
        }
        if (*(float *)(actor + 0x7ec) <= step + step) {
            fn_800E348C(actor, 0x20, 0, 0, 8);
            actor[0x92]++;
            if (*(float *)(actor + 0x7dc) <= 0.0f && actor[0x94] == 0xf)
                fn_800FE8C0(actor, 1, 0xf);
        }
        break;
    case 2:
        if (*(float *)(actor + 0x7ec) <= 0.0f) {
            fn_800E348C(actor, 0x21, 0, 1, 8);
            actor[0x92]++;
        }
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= 0.0f) {
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if (actor[0x94] == 0x4c && *(float *)(actor + 0x7dc) <= 0.0f)
                fn_800FE8C0(actor, 1, 0x17);
            else
                actor[0x92]++;
        }
        break;
    case 4:
        fn_800E348C(actor, 0x25, 0, 0, 3);
        fn_80129E1C(actor, 0xb, 0);
        actor[0x92]++;
        /* Fall through. */
    case 5:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xa4) = fn_8019D630() & 7;
            actor[0x92]++;
        }
        break;
    case 6:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) <= 0.0f)
            fn_800FE8C0(actor, 1, 6);
        break;
    case 7:
        if (*(float *)(actor + 0x7ec) <= 0.0f) {
            fn_800E348C(actor, 0x26, 0, 0, 0);
            actor[0x92]++;
        }
        /* Fall through. */
    case 8:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= 0.0f) {
            if (*(float *)(actor + 0x7dc) <= 0.0f) {
                if (actor[0x94] == 0x4c && actor[0x7d5] != 0)
                    fn_800FE8C0(actor, 1, 0x1e);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            } else {
                fn_800FE8C0(actor, 1, 7);
            }
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * 1.4f;
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_80016638(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern const float lbl_801F77E4[], lbl_801F77E8[], lbl_801F77EC[], lbl_801F77F0[], lbl_801F7800[];
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern void fn_800A26D0(void *);
    extern int fn_800A28E8(int);
    extern void fn_800FA450(void *, int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80012E44(void *, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_80015054(actor, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (actor[0x1041] == 2)
            fn_800A26D0(actor);
        if (*(float *)(actor + 0x7dc) <= lbl_801F77E4[0]) {
            if (actor[0x94] == 8 || actor[0x94] == 0x81)
                *(unsigned short *)(actor + 0xfb4) += fn_800A28E8(300);
            else
                *(unsigned short *)(actor + 0xfb4) += fn_800A28E8(150);
        } else {
            fn_800FA450(target, 1);
        }
        if (actor[0x94] == 0x14 && *(unsigned short *)(actor + 0x1056) >= 300) {
            *(unsigned short *)(actor + 0x1056) -= 300;
            actor[0x7d9] = (actor[0x7d9] + 1) & 1;
            ++actor[0x7da];
        }
        if ((fn_8019D630() & 3U) > 1) {
            if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0x14, 0);
                else
                    fn_80129E1C(actor, 0x1d, 0);
            } else if (actor[0x94] == 0x14) {
                fn_80129E1C(actor, 0x37, 0);
            } else {
                fn_80129E1C(actor, 3, 0);
            }
        }
        fn_800E348C(actor, 0x22, 0, 0x11, 0);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        ++actor[0x7d8];
        ++actor[0x92];
        actor[0x830] = 0;
        if (*(float *)(actor + 0x7dc) <= lbl_801F77E4[0]) {
            if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                fn_800A23F8(actor, fn_80012E44, 12000, 500, lbl_801F77E8[0]);
            } else if (actor[0x94] == 0x4c) {
                fn_800A23F8(actor, fn_80012E44, 12000, 20000, lbl_801F77E8[0]);
                if (actor[0x7d5]) {
                    if (actor[0x7d8] > 3) {
                        actor[0x7d8] = 0;
                        actor[0x7d5] = 0;
                        fn_800FE8C0(actor, 1, 0x17);
                    }
                } else {
                    fn_800FE8C0(actor, 1, 0x23);
                }
            } else if (actor[0x94] == 0x14) {
                fn_800A23F8(actor, fn_80012E44, 12000, 2000, lbl_801F77E8[0]);
                if (actor[0x7d8] > 3) {
                    switch (fn_8019D630() & 3) {
                    case 0: fn_80129E1C(actor, 0x3f, 0); break;
                    default: case 1: fn_80129E1C(actor, 0x40, 0); break;
                    case 2: case 3: fn_80129E1C(actor, 0x41, 0); break;
                    }
                    actor[0x7d8] = 0;
                    actor[0x7d5] = 0;
                    if (actor[0x95] == 0)
                        fn_800FE8C0(actor, 1, 0x17);
                    else
                        fn_800FE8C0(actor, 1, 0x23);
                }
            } else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
                if (actor[0x95] == 1)
                    fn_800A23F8(actor, fn_80012E44, 12000, 500, lbl_801F77E8[0]);
                else if (actor[0x95] == 2)
                    fn_800A23F8(actor, fn_80012E44, 12000, (fn_8019D630() & 3) * 100 + 300, lbl_801F77E8[0]);
                else
                    fn_800A23F8(actor, fn_80012E44, 12000, 30000, lbl_801F77E8[0]);
            } else {
                fn_800A23F8(actor, fn_80012E44, 12000, 20000, lbl_801F77E8[0]);
            }
        }
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7ec) = step * lbl_801F77EC[0];
        if (fn_800E36CC(actor)) {
            if (*(float *)(actor + 0x7dc) > lbl_801F77E4[0])
                ++actor[0x92];
            else if ((actor[0x94] == 0xf || actor[0x94] == 0x81) && actor[0x7d8] > 2) {
                if (*(short *)(actor + 0x1050) > 0)
                    actor[0x830] = 0;
                actor[0x7d8] = 0;
                fn_800FE8C0(actor, 1, 0x17);
            } else {
                actor[0x92] = 8;
            }
        }
        break;
    case 2:
        fn_800E348C(actor, 0x20, 0, 0, 8);
        *(float *)(actor + 0x7ec) = step * lbl_801F77F0[0];
        ++actor[0x92];
        /* Fall through. */
    case 3:
        if (*(float *)(actor + 0x7ec) <= lbl_801F77E4[0]) {
            fn_800E348C(actor, 0x21, 0, 1, 8);
            ++actor[0x92];
        }
        /* Fall through. */
    case 4:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && !actor[0x7e7] &&
            *(float *)(actor + 0x7ec) <= lbl_801F77E4[0])
            ++actor[0x92];
        break;
    case 5:
        fn_800E348C(actor, 0x25, 0, 0, 3);
        fn_80129E1C(actor, 0xb, 0);
        ++actor[0x92];
        /* Fall through. */
    case 6:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xa4) = (fn_8019D630() & 7) + 3;
            ++actor[0x92];
        }
        break;
    case 7:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) <= lbl_801F77E4[0])
            fn_800FE8C0(actor, 1, 6);
        break;
    case 8:
        fn_800E348C(actor, 4, 0, 0, 8);
        ++actor[0x92];
        /* Fall through. */
    case 9:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && !actor[0x7e7] &&
            *(float *)(actor + 0x7ec) <= lbl_801F77E4[0]) {
            if (*(short *)(actor + 0x1050) > 0)
                actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0) {
                fn_800FE8C0(actor, 3, 0);
            } else if (*(float *)(actor + 0x7dc) <= lbl_801F77E4[0]) {
                if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                    fn_800A23F8(actor, fn_80012E44, 12000, 500, lbl_801F77E8[0]);
                } else if (actor[0x94] == 0x4c) {
                    fn_800A23F8(actor, fn_80012E44, 12000, 20000, lbl_801F77E8[0]);
                    if (actor[0x7d5]) {
                        if (actor[0x7d8] > 3) {
                            actor[0x7d8] = 0;
                            actor[0x7d5] = 0;
                            fn_800FE8C0(actor, 1, 0x17);
                        }
                    } else {
                        fn_800FE8C0(actor, 1, 0x23);
                    }
                } else if (actor[0x94] == 0x14) {
                    fn_800A23F8(actor, fn_80012E44, 12000, 2000, lbl_801F77E8[0]);
                    if (actor[0x7d8] > 3) {
                        switch (fn_8019D630() & 3) {
                        case 0: fn_80129E1C(actor, 0x3f, 0); break;
                        default: case 1: fn_80129E1C(actor, 0x40, 0); break;
                        case 2: case 3: fn_80129E1C(actor, 0x41, 0); break;
                        }
                        actor[0x7d8] = 0;
                        actor[0x7d5] = 0;
                        if (actor[0x95] == 0)
                            fn_800FE8C0(actor, 1, 0x17);
                        else
                            fn_800FE8C0(actor, 1, 0x23);
                    }
                } else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
                    if (actor[0x95] == 1)
                        fn_800A23F8(actor, fn_80012E44, 12000, 500, lbl_801F77E8[0]);
                    else if (actor[0x95] == 2)
                        fn_800A23F8(actor, fn_80012E44, 12000, (fn_8019D630() & 3) * 100 + 300, lbl_801F77E8[0]);
                    else
                        fn_800A23F8(actor, fn_80012E44, 12000, 30000, lbl_801F77E8[0]);
                } else {
                    fn_800A23F8(actor, fn_80012E44, 12000, 20000, lbl_801F77E8[0]);
                }
                if (actor[0x94] == 0x4c && actor[0x7d5])
                    fn_800FE8C0(actor, 1, 0x1e);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            } else {
                fn_800FE8C0(actor, 1, 7);
            }
        }
        break;
    }
    if (actor[0x92] > 1)
        *(float *)(actor + 0x7ec) += step * lbl_801F7800[0];
}

void fn_80016FC0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern void fn_800A26D0(void *);
    extern void fn_800FA450(void *, int);
    extern void fn_80012E44(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80018DA8(unsigned char *);
    extern void fn_800A1924(void *, float *, float *, int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern const float lbl_801F7804[], lbl_801F7808[], lbl_801F780C[], lbl_801F7810[];
    extern const float lbl_801F7814[], lbl_801F7818[], lbl_801F781C[], lbl_801F7820[];
    extern const float lbl_801F7824[], lbl_801F7828[], lbl_801F782C[];
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float first[3], second[3];
    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_80015054(actor, 0);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x38, 0);
        else if ((unsigned int)(fn_8019D630() & 3) > 1)
            fn_80129E1C(actor, 4, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (*(float *)(actor + 0x7dc) > lbl_801F7804[0])
            fn_800FA450(target, 1);
        fn_800A241C(actor, fn_80012E44, 0x708);
        if (actor[0x94] == 0x14 && *(unsigned short *)(actor + 0x1056) >= 300) {
            *(unsigned short *)(actor + 0x1056) -= 300;
            actor[0x7d9] = (actor[0x7d9] + 1) & 1;
            actor[0x7da]++;
        }
        fn_800E348C(actor, 0x33, 0, 5, 2);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000U;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F7804[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7808[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801F780C[0];
        *(float *)(actor + 0x7f0) = lbl_801F7810[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        actor[0x7d8]++;
        actor[0x92]++;
        if (actor[0x94] == 0x4c && *(float *)(actor + 0x7cc) >= lbl_801F7814[0]) {
            *(float *)(actor + 0x7cc) = lbl_801F7804[0];
            fn_800A23F8(actor, fn_80012E44, 12000, 20000, lbl_801F7818[0]);
            fn_800E36CC(actor);
            fn_800FE8C0(actor, 1, 0x23);
            break;
        }
    case 1:
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (fn_800E36CC(actor))
            actor[0x92]++;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F7804[0])
            actor[0x92] = 4;
        break;
    case 2:
        fn_800E348C(actor, 0x34, 0, 4, 2);
        actor[0x92]++;
    case 3:
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F7804[0]) {
            actor[0x92]++;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if (actor[0x94] == 0x14) {
                if (*(float *)(actor + 0x7dc) <= lbl_801F7804[0]) {
                    if (actor[0x95])
                        fn_800FE8C0(actor, 1, 0x23);
                    else
                        fn_800FE8C0(actor, 1, 0x17);
                }
            } else if (actor[0x93]) {
                fn_80018DA8(actor);
                first[1] = lbl_801F781C[0];
                second[2] = lbl_801F7820[0];
                second[0] = lbl_801F781C[0];
                first[0] = lbl_801F7804[0];
                first[2] = lbl_801F7804[0];
                second[1] = lbl_801F7804[0];
                fn_800A1924(actor, first, second, 4, 1);
                first[1] = *(float *)(actor + 0x7c) * lbl_801F7824[0];
                first[0] = lbl_801F7804[0];
                first[2] = lbl_801F7804[0];
                fn_800A0C40(actor, first, 1, lbl_801F7814[0]);
            } else if (actor[0x94] == 0x4c && actor[0x7d5] == 0 &&
                       *(float *)(actor + 0x7dc) <= lbl_801F7804[0])
                fn_800FE8C0(actor, 1, 0x17);
        }
        break;
    case 4:
        fn_800E348C(actor, 0x25, 0, 0, 2);
        fn_80129E1C(actor, 0xb, 0);
        *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x7f0) *= lbl_801F7828[0];
        actor[0x92]++;
    case 5:
        *(float *)(actor + 0x7f0) = lbl_801F782C[0];
        fn_800FE808(actor, step * lbl_801F782C[0], *(float *)(actor + 0x70));
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xa4) = ((*(unsigned short *)(actor + 0x98) & 7) * 90) / 60;
            if (actor[0x94] == 8 || actor[0x94] == 0x81)
                *(float *)(actor + 0xa4) *= lbl_801F7828[0];
            actor[0x92]++;
        }
        break;
    case 6:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) <= lbl_801F7804[0])
            fn_800FE8C0(actor, 1, 6);
        break;
    }
}

void fn_80017588(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern const float lbl_801F783C[], lbl_801F7838[], lbl_801F7840[], lbl_801F7844[], lbl_801F7848[], lbl_801F784C[];
    extern const float lbl_801F7850[], lbl_801F7854[], lbl_801F7858[], lbl_801F785C[], lbl_801F7860[], lbl_801F9DF4[], lbl_801F7864[];
    extern const float lbl_801F7868[], lbl_801F786C[], lbl_801F7870[], lbl_801F7874[], lbl_801F7880[];
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_80012E44(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FA0AC(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80005378(int, int, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019BF80(int);
    extern int fn_8019D630(void);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = (unsigned char *)&lbl_802C6280;

    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_80015054(actor, 1);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x39, 0);
        else
            fn_80129E1C(actor, 5, 0);
        if (*(float *)(actor + 0x7dc) > lbl_801F7838[0])
            fn_800FA450(player, 1);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        fn_800A241C(actor, fn_80012E44, 0x708);
        if (actor[0x94] == 0x14 && *(unsigned short *)(actor + 0x1056) >= 300) {
            *(unsigned short *)(actor + 0x1056) -= 300;
            actor[0x7d9] = (actor[0x7d9] + 1) & 1;
            ++actor[0x7da];
        }
        *(float *)(actor + 0xa8) = lbl_801F783C[0];
        fn_800E348C(actor, 0x2e, 0, 1, 2);
        actor[0x830] = 0;
        actor[0x105c] = 0;
        actor[0x2c0] = 0;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_800FA0AC(actor);
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F7838[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7840[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801F7844[0];
        *(float *)(actor + 0x7f0) = lbl_801F7848[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100u;
        ++actor[0x92];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == *(float *)(actor + 0xa8) + lbl_801F784C[0]) {
            unsigned char *effect = fn_800C503C(0x12d, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0x44) = lbl_801F7850[0];
                *(float *)(effect + 0x94) = lbl_801F7854[0];
                *(float *)(effect + 0x98) = lbl_801F7858[0];
                *(float *)(effect + 0xc4) = lbl_801F785C[0];
                *(short *)(effect + 0xd4) = -1;
            }
        }
        if ((*(unsigned int *)(actor + 0x174) & 0x20) || actor[0x2c0] == 3) {
            fn_80129E1C(actor, 10, 0);
            fn_80005378(2, 12, lbl_801F7860[0]);
            actor[0x92] = 4;
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F7838[0]) {
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                actor[0x92] = 2;
        } else {
            unsigned char *hit;
            hit = fn_800FE970(player, actor, 4, 0, lbl_801F7864[0], 0x800, 10);
            if (hit)
                *(unsigned int *)(hit + 0x5c) |= 0x10000;
        }
        if (actor[0x2c0] == 2) {
            fn_800FA450(player, actor[0x105c] + 1);
            actor[0x2c0] = 0;
            ++actor[0x105c];
        }
        break;
    case 2:
        fn_800E348C(actor, 0x25, 0, 0, 2);
        ++actor[0x92];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x8c) |= 0x9000;
            *(unsigned int *)(actor + 0x7a8) = 1;
            fn_800FE8C0(actor, 1, 6);
        }
        break;
    case 4:
        fn_800E348C(actor, 0x30, 0, 0x10, 3);
        *(float *)(actor + 0x7ec) = scale * lbl_801F7868[0];
        *(float *)(actor + 0x7f0) = lbl_801F7838[0];
        fn_80005378(2, 12, lbl_801F7860[0]);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_8019BF80(12);
        ++actor[0x92];
        /* Fall through. */
    case 5:
        *(float *)(actor + 0x7ec) = scale * lbl_801F7868[0] - scale * lbl_801F786C[0];
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 6:
        fn_800E348C(actor, 0x32, 0, 0, 0);
        *(float *)(actor + 0x7ec) = lbl_801F7870[0];
        *(float *)(actor + 0x7f0) = lbl_801F7854[0];
        ++actor[0x92];
        /* Fall through. */
    case 7:
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 8:
        fn_800E348C(actor, 0x31, 0, 1, 2);
        ++actor[0x92];
        /* Fall through. */
    case 9:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                actor[0x92] = 10;
            *(float *)(actor + 0x7f0) = lbl_801F7874[0];
        }
        break;
    case 10:
        fn_800E348C(actor, 0x25, 0, 0, 3);
        fn_80129E1C(actor, 11, 0);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) = 1;
        ++actor[0x92];
        /* Fall through. */
    case 11:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xa4) = (int)((fn_8019D630() & 7) + 3);
            ++actor[0x92];
        }
        break;
    case 12:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) = *(float *)(actor + 0xa4) - scale;
        if (*(float *)(actor + 0xa4) <= lbl_801F7838[0])
            fn_800FE8C0(actor, 1, 6);
        break;
    }
    if (*(float *)(actor + 0x7ec) > lbl_801F7838[0])
        *(float *)(actor + 0x7ec) += scale * lbl_801F786C[0];
    else
        *(float *)(actor + 0x7ec) += scale * lbl_801F7880[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
}

void fn_80017C78(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800A26D0(void *);
    extern void fn_80012E44(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FA0AC(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80005378(int, int, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8019BF80(int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned char *effect;
    unsigned char *hit;
    float vector[3];
    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_80015054(actor, 1);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x39, 0);
        else
            fn_80129E1C(actor, 5, 0);
        if (*(float *)(actor + 0x7dc) > 0.0f)
            fn_800FA450(target, 1);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        fn_800A241C(actor, fn_80012E44, 0x708);
        if (actor[0x94] == 0x14 && *(unsigned short *)(actor + 0x1056) >= 300) {
            *(unsigned short *)(actor + 0x1056) -= 300;
            actor[0x7d9] = (actor[0x7d9] + 1) & 1;
            actor[0x7da]++;
        }
        *(float *)(actor + 0xa8) = 2.0f;
        fn_800E348C(actor, 0x35, 0, 1, 2);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x830] = 0;
        actor[0x105c] = 0;
        actor[0x2c0] = 0;
        fn_800FA0AC(actor);
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        *(float *)(actor + 0xa4) = 60.0f;
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x64);
        *(float *)(actor + 0x7bc) = 0.0f;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == *(float *)(actor + 0xa8) + 1.0f) {
            effect = fn_800C503C(0x12d, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0x48) = 135.0f;
                *(float *)(effect + 0x74) = -1.5707964f;
                *(float *)(effect + 0x94) = 3.0f;
                *(float *)(effect + 0x98) = 1.6f;
                *(float *)(effect + 0xc4) = 0.86f;
                *(short *)(effect + 0xd4) = -1;
            }
        }
        *(float *)(actor + 0x7f0) = -16.8f;
        fn_800FE808(actor, step * -16.8f, *(float *)(actor + 0x70));
        *(float *)(actor + 0x7bc) += step * 4.0f;
        if (*(float *)(actor + 0x7bc) > 60.000004f)
            *(float *)(actor + 0x7bc) = 60.000004f;
        if ((*(unsigned int *)(actor + 0x174) & 0x20) || actor[0x2c0] == 3) {
            fn_80129E1C(actor, 10, 0);
            fn_80005378(2, 12, 15.0f);
            actor[0x92]++;
        } else {
            vector[0] = 0.0f;
            vector[1] = 0.0f;
            vector[2] = 20.0f;
            hit = fn_800FE970(target, actor, 2, vector, 55.0f, 0x800, 10);
            if (hit)
                *(unsigned int *)(hit + 0x5c) |= 0x10000;
            if (actor[0x2c0] == 2) {
                fn_800FA450(target, actor[0x105c] + 1);
                actor[0x2c0] = 0;
                actor[0x105c]++;
            }
        }
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) < 0.0f) {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
                if (*(short *)(actor + 0xfac) <= 0)
                    fn_800FE8C0(actor, 3, 0);
                else
                    fn_800FE8D8(actor, 2, 4, 10, 0);
            }
        } else
            *(float *)(actor + 0x7ec) = step * 1.8f;
        break;
    case 2:
        fn_800E348C(actor, 0x30, 0, 0x80000010, 0);
        *(float *)(actor + 0x7ec) = step * 1.8f;
        *(float *)(actor + 0x7f0) = 0.0f;
        *(float *)(actor + 0x64) -= 60.000004f;
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4))
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
        *(float *)(actor + 0x260) = *(float *)(actor + 0x64);
        fn_80005378(2, 12, 15.0f);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_8019BF80(12);
        fn_800FE8D8(actor, 2, 4, 5, 0);
        break;
    }
}

void fn_8001815C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern struct CommonActionTarget lbl_802C6280;
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_800FA450(void *, int);
    extern void fn_80012E44(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FA0AC(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8019BF80(int);
    extern int fn_8019D630(void);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned char *effect;
    unsigned char *hit;
    float offset[3];
    float accel;
    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_80015054(actor, 1);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x39, 0);
        else
            fn_80129E1C(actor, 5, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (*(float *)(actor + 0x7dc) > 0.0f)
            fn_800FA450(target, 1);
        fn_800A241C(actor, fn_80012E44, 0x708);
        if (actor[0x94] == 0x14 && *(unsigned short *)(actor + 0x1056) >= 300) {
            *(unsigned short *)(actor + 0x1056) -= 300;
            actor[0x7d9] = (actor[0x7d9] + 1) & 1;
            actor[0x7da]++;
        }
        *(float *)(actor + 0xa4) = 2.0f;
        fn_800E348C(actor, 0x3d, 0, 1, 2);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x105c] = 0;
        actor[0x2c0] = 0;
        fn_800FA0AC(actor);
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = 48.0f;
        *(float *)(actor + 0x7f0) = 0.0f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == *(float *)(actor + 0xa4) + 1.0f) {
            effect = fn_800C503C(0x12d, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0x10c) = 0x1040100;
                *(float *)(effect + 0x48) = 180.0f;
                *(float *)(effect + 0x74) = -1.5707964f;
                *(float *)(effect + 0x94) = 3.0f;
                *(float *)(effect + 0x98) = 1.6f;
                *(float *)(effect + 0xc4) = 0.92f;
                *(short *)(effect + 0xd4) = -1;
            }
        }
        if ((*(float *)(actor + 0x64) >= *(float *)(actor + 0x2e0) && actor[0x7e7]) ||
            actor[0x2c0] == 3 || *(float *)(actor + 0x2d4) + 1500.0f <= *(float *)(actor + 0x64)) {
            fn_80129E1C(actor, 10, 0);
            actor[0x92] = 4;
            break;
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && !actor[0x7e7] &&
            *(float *)(actor + 0x7ec) <= 0.0f) {
            if (*(short *)(actor + 0xfac) > 0)
                actor[0x92] = 2;
            else
                fn_800FE8C0(actor, 3, 0);
            break;
        }
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = -10.0f;
        hit = fn_800FE970(target, actor, 2, offset, 55.0f, 0x800, 10);
        if (hit)
            *(unsigned int *)(hit + 0x5c) |= 0x10000;
        if (actor[0x2c0] == 2) {
            fn_800FA450(target, actor[0x105c] + 1);
            actor[0x2c0] = 0;
            actor[0x105c]++;
        }
        break;
    case 2:
        fn_800E348C(actor, 0x25, 0, 0, 2);
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x8c) |= 0x9000;
            *(unsigned int *)(actor + 0x7a8) = 1;
            fn_800FE8C0(actor, 1, 6);
        }
        break;
    case 4:
        fn_800E348C(actor, 0x3e, 0, 0, 3);
        *(float *)(actor + 0x7f0) = 0.0f;
        fn_80005378(2, 12, 15.0f);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_8019BF80(12);
        actor[0x92]++;
    case 5:
        *(float *)(actor + 0x7ec) = step * 1.8f;
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 6:
        fn_800E348C(actor, 0x3f, 0, 0, 0);
        *(float *)(actor + 0x7f0) = 0.0f;
        actor[0x92]++;
    case 7:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        if (*(float *)(actor + 0xf4) <= 12.0f)
            *(float *)(actor + 0x7ec) = step * 1.8f - step * 1.4f;
        break;
    case 8:
        fn_800E348C(actor, 0x31, 0, 1, 0);
        actor[0x92]++;
    case 9:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                actor[0x92] = 10;
        }
        break;
    case 10:
        fn_800E348C(actor, 0x25, 0, 0, 3);
        fn_80129E1C(actor, 11, 0);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) = 1;
        actor[0x92]++;
    case 11:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xa4) = (fn_8019D630() & 7) + 3;
            actor[0x92]++;
        }
        break;
    case 12:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) <= 0.0f)
            fn_800FE8C0(actor, 1, 6);
        break;
    }
    {
        float velocity = *(float *)(actor + 0x7ec);
        if (velocity > 0.0f)
            accel = 1.4f;
        else
            accel = 0.7f;
        *(float *)(actor + 0x7ec) = step * accel + velocity;
    }
}

void fn_8001887C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F791C[];
    extern const float lbl_801F7920[];
    extern const float lbl_801F7924[];
    extern void fn_80012538(unsigned char *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A2464(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void fn_80018DA8(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float vector[3];
    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if ((*(unsigned int *)(actor + 0x7a8)) & 0x200)
            fn_80012538(actor);
        fn_800E348C(actor, 0x3a, 0, 0, 0);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x39, 0);
        else
            fn_80129E1C(actor, 5, 0);
        if (actor[0x1041] == 1) {
            fn_800A2464(actor);
            fn_80129D10(0, 0x40);
        }
        (*(unsigned int *)(actor + 0x8c)) |= 0x8000;
        vector[1] = (*(float *)(actor + 0x7c)) * lbl_801F7920[0];
        vector[0] = lbl_801F791C[0];
        vector[2] = lbl_801F791C[0];
        fn_800A0C40(actor, vector, 1, lbl_801F7924[0]);
        actor[0x92]++;
    case 1:
        fn_80018DA8(actor);
        if (!((*(unsigned int *)(lbl_803381B0 + 0xaa4)) & 0x40000000) && actor[0x1041] == 1)
            fn_80129D10(0, 0x40);
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 7);
        break;
    }
}

void fn_800189E4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A26D0(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_80018CF0(void *, int, int);
    unsigned char *context;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (fn_8019D630() & 1)
            fn_800E348C(actor, 0x23, 0, 1, 3);
        else
            fn_800E348C(actor, 0x24, 0, 1, 3);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x70) < 1.5707964f)
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7e0) = 30.0f;
        /* Fall through. */
    case 2:
        fn_800E36CC(actor);
        context = lbl_803381B0;
        *(float *)(actor + 0x7ec) = step * 1.8f;
        if (*(unsigned int *)(context + 0xaa4) & 0x1000000) {
            actor[0x92] = 1;
            *(float *)(actor + 0x7e0) = 30.0f;
        } else {
            actor[0x92] = 2;
        }
        *(float *)(actor + 0x7e0) -= step;
        if (*(float *)(actor + 0x7e0) <= 0.0f) {
            if (*(short *)(actor + 0xfac) <= 0) {
                fn_800FE8C0(actor, 3, 0);
            } else if (*(float *)(actor + 0x7dc) <= 0.0f) {
                if (actor[0x94] == 0x4c && actor[0x7d5] != 0)
                    fn_800FE8C0(actor, 1, 0x1e);
                else if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f)
                    fn_800FE8C0(actor, 1, 8);
                else if (*(unsigned int *)(actor + 0x7a8) & 4)
                    fn_800FE8D8(actor, 1, 0x27, 10, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            } else {
                fn_800FE8C0(actor, 1, 7);
            }
        } else {
            if (actor[0x94] == 0x4c) {
                fn_80018CF0(actor, 2, 2);
                *(unsigned int *)(actor + 0x17c) |= 0xc000;
            } else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
                if (actor[0x95] == 1) {
                    fn_80018CF0(actor, 2, 2);
                    *(unsigned int *)(actor + 0x17c) |= 0x3000;
                } else {
                    fn_80018CF0(actor, 1, 1);
                }
            } else {
                fn_80018CF0(actor, 1, 1);
            }
        }
        break;
    }
}

void fn_80018CE0(void* actor) {
    *(unsigned int*)((unsigned char*)actor + 0x17C) &= ~0x003F0000U;
}

extern void fn_8005D564(void* actor, int arg1, int arg2);

void fn_80018CF0(void* actor, int arg1, int arg2) {
    unsigned char type = *((unsigned char*)actor + 0x94);
    if (type == 8 || type == 0x81) {
        return;
    }
    if (type == 0x14) {
        fn_8005D564(actor, arg1, arg2);
    } else {
        if (arg2 == 2) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) &= ~0x03000000U;
        } else if (arg2 == 0) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) | 0x02000000U) & ~0x01000000U;
        } else {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) & ~0x02000000U) | 0x01000000U;
        }
        if (arg1 == 2) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) &= ~0x00C00000U;
        } else if (arg1 == 0) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) | 0x00800000U) & ~0x00400000U;
        } else {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) & ~0x00800000U) | 0x00400000U;
        }
    }
}

void fn_80018DA8(unsigned char* actor) {
    unsigned char* p = (unsigned char*)actor;
    *(unsigned int*)(p + 0x7A8) |= 0x100;
    if (p[0x94] == 0 || p[0x94] == 0xC2 || p[0x94] == 0xC3) {
        if (p[0x95] == 1) {
            *(float*)(p + 0x7DC) = 80.0f;
        } else {
            *(float*)(p + 0x7DC) = 240.0f;
        }
    } else if (p[0x94] == 0x14) {
        *(float*)(p + 0x7DC) = 120.0f - (float)(int)p[0x95] * 20.0f;
        if (*(float*)(p + 0x7DC) < 30.0f) {
            *(float*)(p + 0x7DC) = 30.0f;
        }
    } else if (p[0x94] == 8 || p[0x94] == 0x81) {
        *(float*)(p + 0x7DC) = 60.0f;
    } else {
        *(float*)(p + 0x7DC) = 240.0f;
    }
}
