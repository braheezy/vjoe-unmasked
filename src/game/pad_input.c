#include "include_asm.h"

extern int fn_801CFE10(void);
extern void fn_801D03D4(unsigned int);
extern int fn_801CFC0C(unsigned int);
extern unsigned int lbl_80338220;
extern unsigned int lbl_80338224;
extern unsigned int lbl_80338228;

void fn_800F8D34(void) {
    fn_801CFE10();
    fn_801D03D4(0);
    fn_801CFC0C(0xF0000000U);
    lbl_80338220 = 20;
    lbl_80338224 = 4;
    lbl_80338228 = 0;
}

typedef struct PadRaw {
    unsigned short buttons;
    signed char x, y, cx, cy;
    unsigned char l, r, a, b;
    signed char error;
    unsigned char pad;
} PadRaw;

typedef struct PadState {
    signed char x, y, cx, cy;
    unsigned char l, r, a, b;
    unsigned char error;
    unsigned char pad[7];
    unsigned int previous, held, pressed, released, repeat;
    signed char count[24];
} PadState;

typedef struct PlayerPad {
    PadState pad;
    unsigned char rest[124];
} PlayerPad;

extern PadRaw lbl_802C6074[4];

extern PadState lbl_8026EC20[4];

extern PlayerPad lbl_8026E940[4];

extern unsigned int lbl_80338218, lbl_8033821C;

extern unsigned char *lbl_803381B0;

extern unsigned int lbl_803381B4;

extern unsigned int fn_801D0028(PadRaw *);

extern void fn_801CF298(PadRaw *);

extern void fn_800F9330(void);

void fn_800F8D7C(void) {
    int i;
    PadRaw *raw;
    PadState *p;
    fn_801D0028(lbl_802C6074);
    fn_801CF298(lbl_802C6074);
    for (i = 0; i < 4; i++) {
        unsigned int mask = 0x80000000U >> i;
        switch (lbl_802C6074[i].error) {
        case 0: lbl_8033821C |= mask; break;
        case -1: lbl_80338218 |= mask; break;
        }
    }
    if (lbl_80338218 && fn_801CFC0C(lbl_80338218))
        lbl_80338218 = 0;
    for (i = 0; i < 4; i++) {
        int j;
        unsigned char error;
        p = &lbl_8026EC20[i];
        raw = &lbl_802C6074[i];
        error = raw->error;
        p->error = error;
        if ((signed char)error != -2) {
            unsigned int buttons = raw->buttons;
            signed char x = raw->x;
            signed char y = raw->y;
            signed char cx = raw->cx;
            signed char cy = raw->cy;
            unsigned char l = raw->l;
            unsigned char r = raw->r;
            unsigned char a = raw->a;
            unsigned char b = raw->b;
            p->previous = p->held;
            p->held = buttons;
            p->x = x;
            p->y = y;
            p->cx = cx;
            p->cy = cy;
            p->l = l;
            p->r = r;
            p->a = a;
            p->b = b;
        }
        if (p->error) {
            p->pressed = 0;
            p->released = 0;
            p->repeat = 0;
        } else {
            unsigned int mask;
            if ((p->held & 5) == 5) p->held |= 0x04000000;
            if ((p->held & 6) == 6) p->held |= 0x08000000;
            if ((p->held & 9) == 9) p->held |= 0x01000000;
            if ((p->held & 10) == 10) p->held |= 0x02000000;
            if (p->l) p->held |= 0x4000;
            if (p->r) p->held |= 0x2000;
            if (p->y < -30) {
                if (p->y < -50) p->held |= 0x00040000;
                else if (p->x <= -30) {
                    if (p->x < -50) p->held |= 0x00010000;
                    else p->held |= 0x04000000;
                } else if (p->x >= 30) {
                    if (p->x > 50) p->held |= 0x00020000;
                    else p->held |= 0x08000000;
                } else p->held |= 0x00040000;
            } else if (p->y > 30) {
                if (p->y > 50) p->held |= 0x00080000;
                else if (p->x <= -30) {
                    if (p->x < -50) p->held |= 0x00080000;
                    else p->held |= 0x01000000;
                } else if (p->x >= 30) {
                    if (p->x > 50) p->held |= 0x00040000;
                    else p->held |= 0x02000000;
                } else p->held |= 0x00080000;
            }
            if (p->x < -30) {
                if (p->x < -50) p->held |= 0x00010000;
                else if (p->y <= -30) {
                    if (p->y < -50) p->held |= 0x00040000;
                    else p->held |= 0x04000000;
                } else if (p->y >= 30) {
                    if (p->y > 50) p->held |= 0x00080000;
                    else p->held |= 0x01000000;
                } else p->held |= 0x00010000;
            } else if (p->x > 30) {
                if (p->x > 50) p->held |= 0x00020000;
                else if (p->y <= -30) {
                    if (p->y < -50) p->held |= 0x00040000;
                    else p->held |= 0x08000000;
                } else if (p->y >= 30) {
                    if (p->y > 50) p->held |= 0x00080000;
                    else p->held |= 0x02000000;
                } else p->held |= 0x00020000;
            }
            if (p->cx < -30) p->held |= 0x00100000;
            else if (p->cx > 30) p->held |= 0x00200000;
            if (p->cy < -30) p->held |= 0x00400000;
            else if (p->cy > 30) p->held |= 0x00800000;
            p->pressed = (p->previous ^ p->held) & p->held;
            p->released = (p->previous ^ p->held) & p->previous;
            p->repeat = 0;
            for (mask = 0x00800000, j = 0; j < 24; mask >>= 1, j++) {
                if (p->held & mask) {
                    if (++p->count[j] > 10) {
                        p->count[j] -= 3;
                        p->repeat |= mask;
                    } else {
                        p->repeat |= p->pressed & mask;
                    }
                } else p->count[j] = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        PlayerPad *dst = &lbl_8026E940[i];
        dst->pad = lbl_8026EC20[i];
        if (*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x1000) {
            dst->pad.held = 0;
            dst->pad.x = 0;
            dst->pad.y = 0;
            dst->pad.cx = 0;
            dst->pad.cy = 0;
            dst->pad.l = 0;
            dst->pad.r = 0;
            dst->pad.a = 0;
            dst->pad.b = 0;
        }
    }
    if (lbl_803381B4 & 0x04000000) fn_800F9330();
}

extern unsigned char *lbl_803381B0;

extern unsigned int lbl_803381B4;

extern void fn_801D03F4(int, int);

void fn_800F9330(void) {
    if ((lbl_803381B4 & 0x04000000) && *(int *)(lbl_803381B0 + 0xA80) >= 0) {
        if (*(int *)(lbl_803381B0 + 0x5242C) && --*(int *)(lbl_803381B0 + 0x5242C)) {
            fn_801D03F4(0, 1);
        } else {
            fn_801D03F4(0, 0);
        }
    }
}
