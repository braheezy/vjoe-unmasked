#include "include_asm.h"

extern unsigned char *lbl_80338244;

extern unsigned int lbl_803381B4;

extern unsigned int lbl_8026E954[], lbl_8026E958[];

extern unsigned char lbl_8030BE04[], lbl_8030BEA0[];

extern unsigned char lbl_8022339C[], lbl_80223360[];

extern int VIGetDTVStatus(void);

extern int fn_801C2B28(void);

extern void fn_801A4044(void);

extern void *memset_like(void *, int, unsigned int);

extern void fn_801CEE98(int);

extern void fn_8000BF5C(void);

extern void fn_801A411C(int);

extern void fn_801C2B98(int);

extern void VIConfigure(void *);

extern void fn_801EAED4(unsigned char, void *, unsigned char, void *);

extern void fn_801CECFC(void);

extern void fn_801CE00C(void);

extern void fn_800E3330(int);

int fn_801A3D84(void)
{
    unsigned char *mode;
    switch (*(signed char *)(lbl_80338244 + 2)) {
    case 0: {
        unsigned int *flags = &lbl_803381B4;
        if ((lbl_803381B4 & 0x8000) || !VIGetDTVStatus())
            return 1;
        if (lbl_8026E954[0] & 0x200)
            *flags |= 0x4000;
        if (!fn_801C2B28() && !(*flags & 0x4000))
            return 1;
        {
            unsigned int *flags = &lbl_803381B4;
            unsigned char *work = lbl_80338244;
            *flags &= ~0x4000;
            *(int *)(work + 0xc) = 900;
            ++work[2];
        }
        break;
    }
    case 1:
        fn_801A4044();
        memset_like(lbl_8030BE04, 0x18, 0x34);
        memset_like(lbl_8030BEA0, 0x18, 0x34);
        ++lbl_80338244[2];
        /* fall through */
    case 2:
        if (lbl_8026E958[0] & 0x20002) {
            if (lbl_80338244[3] != 1)
                ++lbl_80338244[3];
        } else if (lbl_8026E958[0] & 0x10001) {
            if (lbl_80338244[3] != 0)
                --lbl_80338244[3];
        }
        if ((lbl_8026E958[0] & 0x100) || --*(int *)(lbl_80338244 + 0xc) < 0) {
            fn_801CEE98(1);
            ++lbl_80338244[2];
        }
        fn_8000BF5C();
        if (lbl_80338244[3] == 0)
            fn_801A411C(0);
        else
            fn_801A411C(3);
        break;
    case 3:
        if (lbl_80338244[3] == 0) {
            mode = lbl_8022339C;
            fn_801C2B98(1);
        } else {
            mode = lbl_80223360;
            fn_801C2B98(0);
        }
        VIConfigure(mode);
        fn_801EAED4(mode[0x19], mode + 0x1a, 1, mode + 0x32);
        fn_801CECFC();
        {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x8000;
        }
        fn_801CE00C();
        fn_801CE00C();
        fn_800E3330(100);
        fn_801CEE98(0);
        ++lbl_80338244[2];
        break;
    case 4:
        fn_8000BF5C();
        if (lbl_80338244[3] == 0)
            fn_801A411C(6);
        else
            fn_801A411C(8);
        if (lbl_8026E958[0] & 0x100)
            ++lbl_80338244[2];
        break;
    case 5: {
        unsigned char *work = lbl_80338244;
        work[3] = 0;
        work[2] = 0;
        return 1;
    }
    }
    return 0;
}

typedef struct PromptDrawRow {
    short count;
    short next;
    unsigned char *data;
} PromptDrawRow;

extern PromptDrawRow lbl_8024AACC[10];

extern unsigned char *lbl_8030BD74[10];

extern signed char lbl_8030BD9C[10][52];

extern unsigned short fn_801C0620(void);

extern unsigned int fn_801C0704(void *, void *);

extern unsigned char *fn_8000C14C(unsigned char *, void *, unsigned int *);

extern void func_801BEECC(void *, unsigned int);

void fn_801A4044(void)
{
    unsigned char *dest = (unsigned char *)0x808D0000;
    unsigned int i;
    int j;
    unsigned int width;
    unsigned char *data;
    PromptDrawRow *entry;

    fn_801C0620();
    fn_801C0704((void *)0x80AD0000, (void *)0x80B60F00);
    for (i = 0, entry = lbl_8024AACC; i < 10; entry++, i++) {
        data = entry->data;
        lbl_8030BD74[i] = dest;
        for (j = 0; j < entry->count; j++) {
            data = fn_8000C14C(data, dest, &width);
            func_801BEECC(dest, 0x120);
            dest += 0x120;
            lbl_8030BD9C[i][j] = width;
        }
    }
}

extern void fn_8000C398(void *);

extern void fn_801EA754(int, int, unsigned short);

typedef struct PromptFifo {
    unsigned char pad[0x8000];
    union { short s; unsigned char c; } data;
} PromptFifo;

void fn_801A411C(int first)
{
    inline void position(short x, short y, short z)
    {
        ((volatile PromptFifo *)0xcc000000)->data.s = x;
        ((volatile PromptFifo *)0xcc000000)->data.s = y;
        ((volatile PromptFifo *)0xcc000000)->data.s = z;
    }
    inline void color(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        ((volatile PromptFifo *)0xcc000000)->data.c = r;
        ((volatile PromptFifo *)0xcc000000)->data.c = g;
        ((volatile PromptFifo *)0xcc000000)->data.c = b;
        ((volatile PromptFifo *)0xcc000000)->data.c = a;
    }
    inline void texcoord(short s, short t)
    {
        ((volatile PromptFifo *)0xcc000000)->data.s = s;
        ((volatile PromptFifo *)0xcc000000)->data.s = t;
    }
    short row = 0;
    PromptDrawRow *descriptor;
    do {
        int index = first + row;
        short y = row * 24 + 200;
        unsigned char *glyph;
        short x = 30;
        int j;
        int count;
        glyph = lbl_8030BD74[index];
        descriptor = &lbl_8024AACC[index];
        j = 0;
        if (j < descriptor->count) do {
            fn_8000C398(glyph);
            glyph += 0x120;
            fn_801EA754(0x80, 0, 4);
            position(x, y, 0);
            color(255, 255, 255, 255);
            texcoord(0, 0);
            position(x + 20, y, 0);
            color(255, 255, 255, 255);
            texcoord(24, 0);
            position(x + 20, y + 24, 0);
            color(255, 255, 255, 255);
            texcoord(24, 24);
            position(x, y + 24, 0);
            color(255, 255, 255, 255);
            count = descriptor->count;
            x += lbl_8030BD9C[index][j] * 0.8333333f;
            texcoord(0, 24);
            j++;
        } while (j < count);
        row++;
    } while (descriptor->next);
}
