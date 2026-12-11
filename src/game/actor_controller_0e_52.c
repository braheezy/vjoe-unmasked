#include "include_asm.h"

void fn_80051930(void *actor)
{
    extern void (*lbl_80217720[7])(void *);
    extern void fn_800A402C(void *);

    lbl_80217720[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
}

void fn_80051988(void *actor)
{
}

void fn_8005198C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    *(unsigned int *)((char *)actor + 0x8c) &= 0xffeff8ffu;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800519CC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    unsigned char *a = actor;
    unsigned char *linked = *(unsigned char **)(a + 0x250);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (linked) {
        switch (a[0x92]) {
        case 0:
            if (*(float *)(a + 0x78) < 1.0f)
                *(float *)(a + 0x78) += step * 0.08f;
            else
                *(float *)(a + 0x78) = 1.0f;
            if (*(float *)(a + 0x7c) < 1.0f)
                *(float *)(a + 0x7c) += step * 0.08f;
            else
                *(float *)(a + 0x7c) = 1.0f;
            if (*(float *)(a + 0x80) < 1.0f)
                *(float *)(a + 0x80) += step * 0.08f;
            else
                *(float *)(a + 0x80) = 1.0f;
            *(float *)(a + 0x74) += step * 0.2617993950843811f;
            while (*(float *)(a + 0x74) >= 3.1415927410125732f)
                *(float *)(a + 0x74) -= 6.2831854820251465f;
            while (*(float *)(a + 0x74) <= -3.1415927410125732f)
                *(float *)(a + 0x74) += 6.2831854820251465f;
            if (a[0x94] == 0xe && linked[0x9a] == 9) {
                if ((*(unsigned int *)(linked + 0x90) & 0xffff0000u) == 0x01000000 &&
                    (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x20000000))
                    fn_80129E1C(actor, 1, 0);
                if ((*(unsigned int *)(linked + 0x90) & 0xffff0000u) == 0x01010000 &&
                    (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x20000000))
                    fn_80129E1C(actor, 1, 0);
                {
                    unsigned char *context = lbl_803381B0;
                    *(float *)(a + 0xa4) += step;
                    if (*(unsigned int *)(context + 0xaa4) & 0x08000000) {
                        if (*(float *)(a + 0xa4) >= 50.0f) {
                            if (!(*(unsigned int *)(context + 0xaa4) & 0x40000000))
                                fn_80129E1C(actor, 2, 0);
                            *(float *)(a + 0xa4) = 0.0f;
                        }
                    } else {
                        if (*(float *)(a + 0xa4) >= 78.0f) {
                            if (!(*(unsigned int *)(context + 0xaa4) & 0x40000000))
                                fn_80129E1C(actor, 0, 0);
                            *(float *)(a + 0xa4) = 0.0f;
                        }
                    }
                }
            }
            if (linked[0x9a] == 0)
                a[0x92]++;
            break;
        case 1:
            if (*(float *)(a + 0x78) < 0.06f) {
                *(float *)(a + 0x80) = *(float *)(a + 0x7c) = *(float *)(a + 0x78) = 0.06f;
                *(unsigned int *)(a + 0x8c) &= ~4u;
            } else {
                *(float *)(a + 0x78) -= step * 0.03f;
                *(float *)(a + 0x7c) -= step * 0.03f;
                *(float *)(a + 0x80) -= step * 0.03f;
            }
            if (linked[0x9a] == 9) {
                a[0x92] = 0;
                *(unsigned int *)(a + 0x8c) |= 4;
            }
            break;
        }
        if (linked[0x90] != 3)
            return;
    }
    *(unsigned int *)(a + 0x7a8) |= 0x80000000;
}

void fn_80051CC4(void *actor) {
}

void fn_80051CC8(void *actor)
{
    *(unsigned int *)((char *)actor + 0x7a8) |= 0x80000000u;
}

void fn_80051CD8(void) {
}

void fn_80051CDC(void* actor)
{
}

void fn_80051CE0(void *actor) {
}
