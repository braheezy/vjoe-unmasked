#include "include_asm.h"

int fn_8011828C(void)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_8033822C;
    extern int lbl_8026E958[], lbl_8026E960[];
    extern signed char lbl_802D0C20[];
    extern unsigned char lbl_802D3420[], lbl_802D0C60[];
    extern char lbl_80204968[];
    extern void fn_8011B8BC(int);
    extern void *memset_like();
    extern unsigned int fn_80009080(unsigned int *, int);
    extern unsigned int fn_8000AC3C(void *, void *, int);
    extern int fn_80008058(void);
    extern int fn_80007A40(void), fn_80007AC8(void);
    extern void fn_80119B94(int);
    extern void fn_8011A15C(void);
    extern void fn_8011930C(void), fn_801197F8(void);
    extern void fn_8011A628(int, int);
    extern int fn_801E385C(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_80119B30(void);
    extern int fn_80129D10(int, int);
    extern void fn_80119788(void), fn_801198BC(void), fn_80119984(void);
    extern void fn_8011960C(void), fn_801193A0(void);
    extern int fn_80008F38(int);
    extern void fn_8011A63C(int);
    extern void fn_8011A884(void *, int, float);
    struct SaveBlock {
        unsigned int timestamp[2], checksum;
        signed char character, slot;
        unsigned short padE;
        unsigned int flags;
        unsigned char pad[0x3ec];
    };
    struct SaveBuffer { unsigned char pad[0x2800]; struct SaveBlock slots[10]; };
    struct MenuControl {
        signed char mode, submode;
        char pad[2];
        signed char selected, first;
        short pad6;
        int result;
        float scroll;
    };
    struct MenuState {
        char pad0[4];
        unsigned int resource;
        char pad8[0xc];
        int entries[8];
        int channel;
        char pad38[0x20];
        void *buffer;
        char pad5c[0xc];
        int slot;
    };
    struct MenuControl *menu;
    struct SaveBuffer *buffer;
    struct SaveSlots { struct SaveBlock slots[10]; };
    unsigned char *base = *(unsigned char **)(lbl_80338100 + 0x58);
    int i, draw_slot, result;
    float target;

    fn_8011B8BC(0);

    switch ((signed char)lbl_8033822C[0]) {
    case 0:
        buffer = (struct SaveBuffer *)lbl_802D0C20;
        memset_like(buffer, 0, 0x8000);
        ((struct MenuState *)lbl_80338100)->slot = 0;
        for (i = 0; i < 10; i++) {
            buffer->slots[i].slot = i;
            buffer->slots[i].character = -1;
            buffer->slots[i].checksum = fn_80009080((unsigned int *)&buffer->slots[i], 0x400);
        }
        {
            int channel = ((struct MenuState *)lbl_80338100)->channel;
            if (channel != 1) channel = 0;
            lbl_80338100[3] = channel;
        }
        do { lbl_8033822C[0] = 13; } while (0);
        break;
    case 1:
        if (lbl_8033822C[1] == 0) {
            if (((struct MenuState *)lbl_80338100)->channel != -1) {
                fn_8011A628(0, 0);
                break;
            }
            fn_800E28FC(0, 0, 255, 10, 0);
            lbl_8033822C[1]++;
        } else if (fn_800E2A20(0)) {
            fn_801E385C(0);
            fn_801E385C(1);
            fn_800E28FC(0, 255, 0, 10, 0);
            fn_80119B30();
            return 1;
        }
        break;
    case 2:
        result = fn_80007A40();
        *(int *)(lbl_8033822C + 8) = result;
        switch (result) {
        case 0: default: break;
        case 1:
            ((struct MenuState *)lbl_80338100)->slot = 0;
            fn_8011A628(12, 0);
            break;
        case 2: case -4: case -7: case -8: case -9: case -10: case -11: case -12: case -14:
            fn_8011A628(3, 0);
            *(struct SaveSlots *)lbl_802D3420 =
                *(struct SaveSlots *)(*(unsigned char **)(lbl_80338100 + 0x58) + 0x2800);
            {
                struct MenuControl *reset = (struct MenuControl *)lbl_8033822C;
                reset->first = 0;
                reset->scroll = 0.0f;
                ((struct MenuControl *)lbl_8033822C)->selected = 0;
            }
            break;
        case -128: case -2: case -5: fn_8011A628(6, 0); break;
        case -3: fn_8011A628(5, 0); break;
        case -6: case -13: fn_8011A628(7, 0); break;
        case -50: fn_8011A628(8, 0); break;
        }
        break;
    case 3:
        if (((struct MenuState *)lbl_80338100)->entries[((struct MenuState *)lbl_80338100)->channel] == -3) {
            fn_8011A628(5, 0);
            break;
        }
        if (lbl_8026E960[0] & 0x90009) {
            lbl_8033822C[4]--;
            if ((signed char)lbl_8033822C[4] < 0)
                lbl_8033822C[4] = 0;
            else
                fn_80129D10(1, 0);
        } else if (lbl_8026E960[0] & 0x60006) {
            lbl_8033822C[4]++;
            if ((signed char)lbl_8033822C[4] > 9)
                lbl_8033822C[4] = 9;
            else
                fn_80129D10(1, 0);
        }
        if ((signed char)lbl_8033822C[5] < (signed char)lbl_8033822C[4] &&
            (signed char)lbl_8033822C[4] - (signed char)lbl_8033822C[5] > 3) {
            lbl_8033822C[5]++;
        } else if ((signed char)lbl_8033822C[5] > (signed char)lbl_8033822C[4]) {
            lbl_8033822C[5] = lbl_8033822C[4];
        }
        menu = (struct MenuControl *)lbl_8033822C;
        target = -((float)(signed char)menu->first * 86.0f);
        if (target > menu->scroll) {
            menu->scroll += 36.0f;
            if (target < menu->scroll)
                menu->scroll = target;
        } else if (target < menu->scroll) {
            menu->scroll -= 36.0f;
            if (target > menu->scroll)
                menu->scroll = target;
        }
        if ((lbl_8026E958[0] & 0x100) && *(float *)(lbl_8033822C + 0xc) == target) {
            ((struct MenuState *)lbl_80338100)->slot = (signed char)lbl_8033822C[4];
            if (((struct SaveBuffer *)lbl_802D0C20)->slots[(signed char)lbl_8033822C[4]].character < 0) {
                fn_80129D10(1, 2);
                fn_80119B94((signed char)lbl_8033822C[4]);
                fn_8011A628(4, 0);
            } else {
                fn_80129D10(1, 2);
                fn_8011A628(9, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 4);
            fn_8011A628(1, 0);
        }
        break;
    case 4:
        result = fn_80007AC8();
        *(int *)(lbl_8033822C + 8) = result;
        switch (result) {
        case 0: default: break;
        case 1:
            *(struct SaveBlock *)(lbl_802D3420 + (((struct MenuState *)lbl_80338100)->slot << 10)) =
                *(struct SaveBlock *)(*(unsigned char **)(lbl_80338100 + 0x58) + ((((struct MenuState *)lbl_80338100)->slot << 10) + 0x2800));
            ((struct SaveBuffer *)(lbl_802D0C20 + (((struct MenuState *)lbl_80338100)->slot << 10)))->slots[0].flags |= 0xffff;
            fn_8011A15C();
            fn_8011A628(3, 0);
            break;
        case 2: case -4: case -7: case -8: case -9: case -10: case -11: case -12: case -14:
        case -128: case -2: case -5: fn_8011A628(6, 0); break;
        case -3: fn_8011A628(5, 0); break;
        case -6: case -13: fn_8011A628(7, 0); break;
        case -50: fn_8011A628(8, 0); break;
        }
        break;
    case 5: fn_80119788(); break;
    case 6: fn_801198BC(); break;
    case 7: fn_80119984(); break;
    case 8: fn_8011960C(); break;
    case 9: fn_801197F8(); break;
    case 10: fn_801193A0(); break;
    case 11:
        if (((struct MenuState *)lbl_80338100)->entries[((struct MenuState *)lbl_80338100)->channel] == -3) {
            fn_8011A628(5, 0);
            break;
        }
        if (lbl_8033822C[1] == 0) {
            memset_like(base, 0, 0x8000);
            ((struct MenuState *)lbl_80338100)->resource = fn_8000AC3C(lbl_80204968, lbl_802D0C60, 1);
            lbl_8033822C[1]++;
        } else if (fn_80008058()) {
            fn_8011A628(2, 0);
        }
        break;
    case 12:
        for (i = ((struct MenuState *)lbl_80338100)->slot; i < 10; i++) {
            if (!fn_80008F38(i)) {
                *(int *)(lbl_80338100 + 0x68) = i;
                fn_8011A628(10, 0);
                break;
            }
            *(struct SaveBlock *)(lbl_802D3420 + (i << 10)) =
                *(struct SaveBlock *)(*(unsigned char **)(lbl_80338100 + 0x58) + ((i << 10) + 0x2800));
        }
        if (i == 10) {
            {
                struct MenuControl *reset = (struct MenuControl *)lbl_8033822C;
                reset->first = 0;
                reset->scroll = 0.0f;
                ((struct MenuControl *)lbl_8033822C)->selected = 0;
            }
            fn_8011A628(3, 0);
        }
        break;
    case 13: fn_8011930C(); break;
    }
    fn_8011A63C(0);
    for (draw_slot = 0; draw_slot < 10; draw_slot++) {
        if (lbl_8033822C[0] != 0 && lbl_8033822C[0] != 1 && lbl_8033822C[0] != 13) {
            fn_8011A884(lbl_802D3420 + (draw_slot << 10), draw_slot == (signed char)lbl_8033822C[4],
                         (float)draw_slot * 86.0f + *(float *)(lbl_8033822C + 0xc));
        }
    }
    *(short *)(lbl_80338100 + 0xe) = 0;
    return 0;
}

int fn_80118BC0(int channel)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_8033822C;
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_803381B4;
    extern int lbl_8026E958[], lbl_8026E960[];
    extern signed char lbl_802D0C20[];
    extern unsigned char lbl_802D3420[], lbl_802D0C60[];
    extern char lbl_80204968[];
    extern void fn_8011B8BC(int);
    extern void *memset_like();
    extern unsigned int fn_80009080(unsigned int *, int);
    extern unsigned int fn_8000AC3C(void *, void *, int);
    extern int fn_80008058(void);
    extern int fn_80007A84(void);
    extern void fn_8011A628(int, int);
    extern int fn_801E385C(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_80119B30(void);
    extern int fn_80129D10(int, int);
    extern void fn_800D868C(void);
    extern void fn_800E3380(void (*)(void));
    extern void fn_80119788(void), fn_801198BC(void), fn_80119984(void);
    extern void fn_8011960C(void), fn_801193A0(void);
    extern int fn_80008F38(int);
    extern void fn_8011A63C(int);
    extern void fn_8011A884(void *, int, float);
    struct SaveBlock {
        unsigned int timestamp[2], checksum;
        signed char character, slot;
        unsigned char pad[0x3f2];
    };
    struct SaveBuffer { unsigned char pad[0x2800]; struct SaveBlock slots[10]; };
    struct MenuControl {
        signed char mode, submode;
        char pad[2];
        signed char selected, first;
        short pad6;
        int result;
        float scroll;
    };
    struct MenuState {
        char pad0[4];
        unsigned int resource;
        char pad8[0xc];
        int entries[8];
        int channel;
        char pad38[0x20];
        void *buffer;
        char pad5c[0xc];
        int slot;
    };
    struct MenuState *state;
    struct MenuControl *menu;
    struct SaveBuffer *buffer;
    int i, draw_slot, result;
    float target;

    fn_8011B8BC(0);
    state = (struct MenuState *)lbl_80338100;
    state->channel = channel;
    switch ((signed char)lbl_8033822C[0]) {
    case 0:
        if (((struct MenuControl *)lbl_8033822C)->submode == 0) {
            state->slot = 0;
            buffer = (struct SaveBuffer *)lbl_802D0C20;
            memset_like(buffer, 0, 0x8000);
            for (i = 0; i < 10; i++) {
                buffer->slots[i].slot = i;
                buffer->slots[i].character = -1;
                buffer->slots[i].checksum = fn_80009080((unsigned int *)&buffer->slots[i], 0x400);
            }
            memset_like(*(void **)(lbl_80338100 + 0x58), 0, 0x8000);
            ((struct MenuState *)lbl_80338100)->resource = fn_8000AC3C(lbl_80204968, lbl_802D0C60, 1);
            lbl_8033822C[1]++;
        } else if (fn_80008058()) {
            fn_8011A628(2, 0);
        }
        break;
    case 2:
        result = fn_80007A84();
        *(int *)(lbl_8033822C + 8) = result;
        switch (result) {
        case 0: default: break;
        case 1: fn_8011A628(12, 0); break;
        case 2: case -4: case -7: case -8: case -9: case -10: case -11: case -12: case -14:
            fn_8011A628(3, 0);
            ((struct MenuControl *)lbl_8033822C)->scroll = 0.0f;
            ((struct MenuControl *)lbl_8033822C)->first = 0;
            ((struct MenuControl *)lbl_8033822C)->selected = 0;
            break;
        case -128: case -2: case -5: fn_8011A628(6, 0); break;
        case -3: fn_8011A628(5, 0); break;
        case -6: case -13: fn_8011A628(7, 0); break;
        case -50: fn_8011A628(8, 0); break;
        }
        break;
    case 1:
        if (lbl_8033822C[1] == 0) {
            fn_801E385C(0);
            fn_801E385C(1);
            fn_800E28FC(0, 0, 255, 10, 0);
            lbl_8033822C[1]++;
        } else if (fn_800E2A20(0)) {
            fn_800E28FC(0, 255, 0, 10, 0);
            fn_80119B30();
            return 1;
        }
        break;
    case 3:
        if (((struct MenuState *)lbl_80338100)->entries[((struct MenuState *)lbl_80338100)->channel] == -3) {
            fn_8011A628(5, 0);
            break;
        }
        if (lbl_8026E960[0] & 0x90009) {
            lbl_8033822C[4]--;
            if ((signed char)lbl_8033822C[4] < 0)
                lbl_8033822C[4] = 0;
            else
                fn_80129D10(1, 0);
        } else if (lbl_8026E960[0] & 0x60006) {
            lbl_8033822C[4]++;
            if ((signed char)lbl_8033822C[4] > 9)
                lbl_8033822C[4] = 9;
            else
                fn_80129D10(1, 0);
        }
        if ((signed char)lbl_8033822C[5] < (signed char)lbl_8033822C[4] &&
            (signed char)lbl_8033822C[4] - (signed char)lbl_8033822C[5] > 3) {
            lbl_8033822C[5]++;
        } else if ((signed char)lbl_8033822C[5] > (signed char)lbl_8033822C[4]) {
            lbl_8033822C[5] = lbl_8033822C[4];
        }
        menu = (struct MenuControl *)lbl_8033822C;
        target = -((float)(signed char)menu->first * 86.0f);
        if (target > menu->scroll) {
            menu->scroll += 36.0f;
            if (target < menu->scroll)
                menu->scroll = target;
        } else if (target < menu->scroll) {
            menu->scroll -= 36.0f;
            if (target > menu->scroll)
                menu->scroll = target;
        }
        if ((lbl_8026E958[0] & 0x100) && *(float *)(lbl_8033822C + 0xc) == target) {
            ((struct MenuState *)lbl_80338100)->slot = (signed char)lbl_8033822C[4];
            if (((struct SaveBuffer *)lbl_802D0C20)->slots[(signed char)lbl_8033822C[4]].character < 0) {
                fn_80129D10(1, 6);
            } else {
                fn_80129D10(1, 11);
                fn_8011A628(4, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 4);
            fn_8011A628(1, 0);
        }
        break;
    case 4:
        if (lbl_8033822C[1] == 0) {
            fn_800E28FC(0, 0, 255, 60, 0);
            lbl_8033822C[1]++;
        } else if (fn_800E2A20(0)) {
            *(signed char *)(lbl_803381B0 + 0xd8) = -1;
            *(signed char *)(lbl_803381B0 + 0xd9) = -1;
            {
                unsigned int *flags = &lbl_803381B4;
                *flags |= 0x800000;
            }
            fn_800E3380(fn_800D868C);
        }
        break;
    case 5: fn_80119788(); break;
    case 6: fn_801198BC(); break;
    case 7: fn_80119984(); break;
    case 8: fn_8011960C(); break;
    case 9: fn_801193A0(); break;
    case 10: case 11: case 13: break;
    case 12:
        for (i = state->slot; i < 10; i++) {
            if (!fn_80008F38(i)) {
                *(int *)(lbl_80338100 + 0x68) = i;
                fn_8011A628(9, 0);
                break;
            }
            *(struct SaveBlock *)(lbl_802D3420 + (i << 10)) =
                *(struct SaveBlock *)(*(unsigned char **)(lbl_80338100 + 0x58) + ((i << 10) + 0x2800));
        }
        if (i == 10) {
            fn_8011A628(3, 0);
            ((struct MenuState *)lbl_80338100)->slot = 0;
            ((struct MenuControl *)lbl_8033822C)->scroll = 0.0f;
            ((struct MenuControl *)lbl_8033822C)->first = 0;
            ((struct MenuControl *)lbl_8033822C)->selected = 0;
            ((struct MenuState *)lbl_80338100)->slot = 0;
        }
        break;
    }
    fn_8011A63C(1);
    for (draw_slot = 0; draw_slot < 10; draw_slot++) {
        if (lbl_8033822C[0] != 0 && lbl_8033822C[0] != 1 && lbl_8033822C[0] != 13) {
            fn_8011A884(lbl_802D3420 + (draw_slot << 10), draw_slot == (signed char)lbl_8033822C[4],
                         (float)draw_slot * 86.0f + *(float *)(lbl_8033822C + 0xc));
        }
    }
    *(short *)(lbl_80338100 + 0xe) = 0;
    return 0;
}

void fn_8011930C(void)
{
    extern int fn_80009728(int mode);
    extern signed char *lbl_80338100;
    extern int lbl_8026E958[];
    extern int fn_80129D10(int, int);
    extern void fn_8011A628(int state, int substate);
    int result = fn_80009728(4);

    if (result == 0) {
        *(int *)(lbl_80338100 + 0x34) = result;
        fn_8011A628(11, 0);
    } else if (result == 1) {
        *(int *)(lbl_80338100 + 0x34) = result;
        fn_8011A628(11, 0);
    }
    if (lbl_8026E958[0] & 0x200) {
        fn_80129D10(1, 4);
        *(int *)(lbl_80338100 + 0x34) = -1;
        fn_8011A628(1, 0);
    }
}

void fn_801193A0(void)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_8033822C;
    extern int lbl_8026E958[];
    extern void fn_8011A628(int state, int substate);
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern void fn_80119F50(void);
    extern unsigned int fn_80009080(unsigned int *data, int size);
    extern int fn_801E4E8C(void *file, void *data, int size, int offset, void (*callback)(int, int));
    extern int fn_801E1658(int channel);
    extern int fn_80129D10(int, int);
    extern void fn_80119B30(void);
    struct MenuState {
        unsigned char pad[0x14];
        int entries[8];
        int selection;
    };
    struct SaveBlock { unsigned int words[0x100]; };
    struct MenuState *state = (struct MenuState *)lbl_80338100;
    int channel = state->selection;
    signed char *base = *(signed char **)(lbl_80338100 + 0x58);
    int result;
    unsigned int checksum;
    signed char *save_state;

    if (state->entries[channel] == -3) {
        fn_8011A628(5, 0);
    } else {
        switch ((signed char)lbl_8033822C[1]) {
        case 0:
            lbl_80338100[3] = 1;
            lbl_8033822C[1]++;
        case 1:
            fn_80009384(26);
            result = fn_80009728(5);
            if (result == -1) {
                break;
            } else if (result == 0) {
                fn_80119F50();
                *(base + (*(int *)(lbl_80338100 + 0x68) << 10) + 0x280d) = lbl_80338100[0x6b];
                *(base + (*(int *)(lbl_80338100 + 0x68) << 10) + 0x280c) = -1;
                checksum = fn_80009080((unsigned int *)(base + ((*(int *)(lbl_80338100 + 0x68) << 10) + 0x2800)), 0x400);
                save_state = lbl_80338100;
                *(unsigned int *)(base + (*(int *)(save_state + 0x68) << 10) + 0x2808) = checksum;
                *(struct SaveBlock *)(base + ((*(int *)(save_state + 0x68) << 10) + 0x5400)) =
                    *(struct SaveBlock *)(base + ((*(int *)(save_state + 0x68) << 10) + 0x2800));
                fn_801E4E8C(lbl_80338100 + 0x44, *(void **)(lbl_80338100 + 0x58), 0x8000, 0, 0);
                lbl_8033822C[1]++;
            } else if (result == 1) {
                (*(int *)(lbl_80338100 + 0x68))++;
                fn_8011A628(12, 0);
                break;
            }
            break;
        case 2:
            result = fn_801E1658(channel);
            switch (result) {
            case -1:
                fn_80009384(5);
                break;
            case 0:
                *(int *)(lbl_80338100 + 0x68) = result;
                fn_8011A628(2, 0);
                break;
            default:
                lbl_8033822C[1]++;
                break;
            }
            break;
        case 3:
            fn_80009384(25);
            if (lbl_8026E958[0] & 0x100) {
                fn_80129D10(1, 6);
                fn_80119B30();
            }
            break;
        }
    }
}

void fn_8011960C(void)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_8033822C;
    extern int lbl_8026E958[];
    extern char lbl_802049A8[];
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern int fn_80129D10(int, int);
    extern void fn_8011A628(int state, int substate);
    extern void fn_80119B30(void);
    extern int fn_801E5044(int channel, const char *name, void (*callback)(int channel, int result));
    extern int fn_801E1658(int channel);
    struct MenuState {
        unsigned char pad[0x14];
        int entries[8];
        int selection;
    };
    struct MenuState *state = (struct MenuState *)lbl_80338100;
    int channel = state->selection;
    int result;

    if (state->entries[channel] == -3) {
        fn_8011A628(5, 0);
    } else {
        switch ((signed char)lbl_8033822C[1]) {
        case 0:
            fn_80009384(2);
            if (lbl_8026E958[0] & 0x100) {
                fn_80129D10(1, 6);
                lbl_80338100[3] = 1;
                lbl_8033822C[1]++;
            }
            break;
        case 1:
            fn_80009384(9);
            result = fn_80009728(5);
            if (result == 0) {
                fn_801E5044(*(int *)(lbl_80338100 + 0x34), lbl_802049A8, 0);
                lbl_8033822C[1]++;
            } else if (result == 1) {
                if (*(int *)(lbl_80338100 + 8) == 1) {
                    fn_8011A628(3, 0);
                } else {
                    fn_80119B30();
                }
            }
            break;
        case 2:
            result = fn_801E1658(channel);
            switch (result) {
            case -1:
                fn_80009384(5);
                break;
            case -5:
            case -128:
                lbl_8033822C[1]++;
                break;
            default:
                fn_80119B30();
                break;
            }
            break;
        case 3:
            fn_80009384(3);
            if (lbl_8026E958[0] & 0x100) {
                fn_80129D10(1, 6);
                fn_80119B30();
            }
            break;
        }
    }
}

void fn_80119788(void)
{
    extern signed char *lbl_80338100;
    extern int lbl_8026E958[];
    extern void fn_80119B30(void);
    extern void fn_80009384(int message);
    extern int fn_80129D10(int, int);
    extern void fn_8011A628(int state, int substate);

    struct MenuState {
        unsigned char pad[0x14];
        int entries[8];
        int selection;
    };
    struct MenuState *state = (struct MenuState *)lbl_80338100;

    if (state->entries[state->selection] != -3) {
        fn_80119B30();
    } else {
        fn_80009384(0);
        if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            fn_8011A628(1, 0);
        }
    }
}

void fn_801197F8(void)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_8033822C;
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern void fn_80119B94(int slot);
    extern void fn_8011A628(int state, int substate);
    struct MenuState {
        unsigned char pad[0x14];
        int entries[8];
        int selection;
    };
    struct MenuState *state = (struct MenuState *)lbl_80338100;
    int result;

    if (state->entries[state->selection] == -3) {
        fn_8011A628(5, 0);
    } else {
        switch ((signed char)lbl_8033822C[1]) {
        case 0:
            lbl_80338100[3] = 1;
            lbl_8033822C[1]++;
        case 1:
            fn_80009384(27);
            result = fn_80009728(1);
            if (result == 0) {
                fn_80119B94((signed char)lbl_8033822C[4]);
                fn_8011A628(4, 0);
            } else if (result == 1) {
                fn_8011A628(3, 0);
            }
            break;
        }
    }
}

void fn_801198BC(void)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_8033822C;
    extern int lbl_8026E958[];
    extern void fn_80009384(int message);
    extern int fn_80129D10(int, int);
    extern void fn_8011A628(int state, int substate);
    struct MenuState {
        unsigned char pad[0x14];
        int entries[8];
        int selection;
    };
    struct MenuState *state = (struct MenuState *)lbl_80338100;
    int result;

    if (state->entries[state->selection] == -3) {
        fn_8011A628(5, 0);
    } else {
        result = *(int *)(lbl_8033822C + 8);
        if (result == -2) {
            fn_80009384(4);
        } else if (result == -5 || result == -128) {
            fn_80009384(3);
        } else if (result == -9 || result == -8) {
            fn_80009384(32);
        } else {
            fn_80009384(25);
        }
        if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            fn_8011A628(1, 0);
        }
    }
}

void fn_80119984(void)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_8033822C;
    extern int lbl_8026E958[];
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern int fn_80129D10(int, int);
    extern void fn_8011A628(int state, int substate);
    extern void fn_80119B30(void);
    extern int fn_801E40A4(int channel, void (*callback)(int channel, int result));
    extern int fn_801E1658(int channel);
    struct MenuState {
        unsigned char pad[0x14];
        int entries[8];
        int selection;
    };
    struct MenuState *state = (struct MenuState *)lbl_80338100;
    int channel = state->selection;
    int result;

    if (state->entries[channel] == -3) {
        fn_8011A628(5, 0);
    } else {
        switch ((signed char)lbl_8033822C[1]) {
        case 0:
            lbl_80338100[3] = 1;
            lbl_8033822C[1]++;
        case 1:
            fn_80009384(1);
            result = fn_80009728(5);
            if (result == 0) {
                lbl_8033822C[1]++;
                lbl_80338100[3] = 1;
            } else if (result == 1) {
                fn_8011A628(1, 0);
            }
            break;
        case 2:
            fn_80009384(8);
            result = fn_80009728(5);
            if (result == 0) {
                fn_801E40A4(*(int *)(lbl_80338100 + 0x34), 0);
                lbl_8033822C[1]++;
            } else if (result == 1) {
                fn_8011A628(1, 0);
            }
            break;
        case 3:
            result = fn_801E1658(channel);
            switch (result) {
            case -1:
                fn_80009384(5);
                break;
            case 0:
                fn_80119B30();
                fn_8011A628(2, 0);
                break;
            default:
                lbl_8033822C[1]++;
                break;
            }
            break;
        case 4:
            fn_80009384(10);
            if (lbl_8026E958[0] & 0x100) {
                fn_80129D10(1, 6);
                fn_80119B30();
                if (*(int *)(lbl_80338100 + 8) != 1) {
                    fn_8011A628(11, 0);
                }
            }
            break;
        }
    }
}

void fn_80119B30(void)
{
    extern unsigned char lbl_802D0C00[];
    extern unsigned char *lbl_8033822C;
    extern signed char *lbl_80338100;
    extern void *memset_like();

    signed char *state;

    lbl_8033822C = lbl_802D0C00;
    memset_like(lbl_8033822C, 0, 0x10);
    state = lbl_80338100;
    state[2] = 0;
    state[1] = 0;
    state[0] = 0;
    lbl_80338100[3] = 0;
    *(int *)(lbl_80338100 + 4) = -1;
}

void fn_80119B94(int slot)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_803381B4;
    extern long long fn_801C3FC0(void);
    extern void fn_801C41E0(long long ticks, void *calendar);
    extern long long fn_801C43E4(void *calendar);
    extern void *memset_like();
    extern void *func_801B89C8();
    extern unsigned int fn_80009080(unsigned int *data, int size);
    extern int func_801B7EE4(char *, const char *, ...);
    extern char lbl_802049B8[];
    extern char lbl_802049C8[];
    extern unsigned char lbl_802D0C60[];
    extern void func_801BEECC(void *, unsigned int);
    struct Calendar {
        int sec, min, hour, day, month, year, weekday, yearday, msec, usec;
    } time;
    struct SavedBlock { unsigned int words[16]; };
    struct SaveBlock { unsigned int words[0x100]; };
    struct Icon { unsigned int words[0x800]; };
    unsigned char *base = *(unsigned char **)(lbl_80338100 + 0x58);
    unsigned char *save;
    unsigned char *header;
    unsigned char *context;

    fn_801C41E0(fn_801C3FC0(), &time);
    save = base + ((slot << 10) + 0x2800);
    memset_like(save, 0, 0x3b0);
    save[0xd] = slot;
    {
        signed char character;
        switch ((signed char)lbl_803381B0[0x160]) {
        case 0:
        default: character = 0; break;
        case 6: character = 1; break;
        case 7: character = 2; break;
        case 8: character = 3; break;
        }
        save[0xc] = character;
    }
    {
        long long ticks = fn_801C43E4(&time);
        context = lbl_803381B0;
        *(long long *)save = ticks;
    }
    *(unsigned int *)(save + 0x10) = *(unsigned int *)(context + 0xd4) & 0xffff0000;
    *(unsigned int *)(save + 0x14) = *(unsigned int *)(context + 0xdc);
    func_801B89C8(save + 0x18, context + 0xe0, 0x24);
    func_801B89C8(save + 0x7c, lbl_803381B0 + 0x14c, 0x18);
    func_801B89C8(save + 0x94, lbl_803381B0 + 0x730, 0x318);
    *(struct SavedBlock *)(save + 0x3c) = *(struct SavedBlock *)(lbl_803381B0 + 0x104);
    save[0xe] = lbl_803381B0[0x15a];
    save[0xf] = lbl_803381B0[0x15b];
    *(unsigned int *)(save + 8) = 0;
    *(unsigned int *)(save + 8) = fn_80009080((unsigned int *)save, 0x400);
    *(struct SaveBlock *)(base + ((slot << 10) + 0x5400)) = *(struct SaveBlock *)save;
    header = base + 0x2400;
    *(unsigned int *)(header + 8) |= *(unsigned short *)(lbl_803381B0 + 0xd6);
    {
        unsigned int *flags = &lbl_803381B4;
        header[0xd] = ((*flags ^ 0x04000000) >> 26) & 1;
        header[0xc] = (*flags & 0x40000) ? 0 :
                      ((*flags & 0x20000) ? 1 : 2);
    }
    *(unsigned int *)header = 0;
    *(unsigned int *)header = fn_80009080((unsigned int *)header, 0x400);
    *(struct SaveBlock *)(base + 0x5000) = *(struct SaveBlock *)header;
    func_801B7EE4((char *)base, lbl_802049B8);
    func_801B7EE4((char *)base + 0x20, lbl_802049C8,
                 time.month + 1, time.day, time.year,
                 time.hour, time.min, time.sec);
    *(struct Icon *)(base + 0x40) = *(struct Icon *)lbl_802D0C60;
    func_801BEECC(base, 0x8000);
}

void fn_80119F50(void)
{
    extern signed char *lbl_80338100;
    extern long long fn_801C3FC0(void);
    extern void fn_801C41E0(long long ticks, void *calendar);
    extern int func_801B7EE4(char *, const char *, ...);
    extern char lbl_802049B8[];
    extern char lbl_802049C8[];
    extern unsigned char lbl_802D0C60[];
    extern void func_801BEECC(void *, unsigned int);
    struct Calendar {
        int sec, min, hour, day, month, year, weekday, yearday, msec, usec;
    } time;
    struct Icon { unsigned int words[0x800]; };
    char *save = *(char **)(lbl_80338100 + 0x58);

    fn_801C41E0(fn_801C3FC0(), &time);
    func_801B7EE4(save, lbl_802049B8);
    func_801B7EE4(save + 0x20, lbl_802049C8,
                 time.month + 1, time.day, time.year,
                 time.hour, time.min, time.sec);
    *(struct Icon *)(save + 0x40) = *(struct Icon *)lbl_802D0C60;
    func_801BEECC(save, 0x8000);
}

void fn_8011A03C(void)
{
    extern signed char *lbl_80338100;
    extern unsigned char *lbl_803381B0;
    extern void *func_801B89C8();
    struct SavedBlock { unsigned int words[16]; };
    unsigned char *base = *(unsigned char **)(lbl_80338100 + 0x58);
    unsigned char *context;
    unsigned char *save = base + 0x2800 + (*(int *)(lbl_80338100 + 0x68) << 10);

    func_801B89C8(lbl_803381B0 + 0xe0, save + 0x18, 0x24);
    func_801B89C8(lbl_803381B0 + 0x14c, save + 0x7c, 0x18);
    func_801B89C8(lbl_803381B0 + 0x730, save + 0x94, 0x318);
    *(struct SavedBlock *)(lbl_803381B0 + 0x104) =
        *(struct SavedBlock *)(save + 0x3c);
    context = lbl_803381B0;
    *(unsigned int *)(context + 0xd4) =
        *(unsigned short *)(context + 0xd6) +
        (*(unsigned int *)(save + 0x10) & 0xffff0000);
    *(unsigned int *)(context + 0xdc) = *(unsigned int *)(save + 0x14);
    *(unsigned int *)(context + 0xd4) |= *(unsigned short *)(base + 0x240a);
}

void fn_8011A15C(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802D8C20[];
    extern void *func_801B89C8();
    extern void fn_8011A244(void);
    struct SavedBlock { unsigned int words[16]; };
    unsigned char *save = lbl_802D8C20;

    func_801B89C8(save + 0x18, lbl_803381B0 + 0xe0, 0x24);
    func_801B89C8(save + 0x7c, lbl_803381B0 + 0x14c, 0x18);
    func_801B89C8(save + 0x94, lbl_803381B0 + 0x730, 0x318);
    *(struct SavedBlock *)(save + 0x3c) =
        *(struct SavedBlock *)(lbl_803381B0 + 0x104);
    fn_8011A244();
}

void fn_8011A244(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802D8FD0[];
    extern void *func_801B89C8();
    struct SavedBlock { unsigned int words[16]; };
    unsigned char *save = lbl_802D8FD0;

    func_801B89C8(save + 0x18, lbl_803381B0 + 0xe0, 0x24);
    func_801B89C8(save + 0x7c, lbl_803381B0 + 0x14c, 0x18);
    func_801B89C8(save + 0x94, lbl_803381B0 + 0x730, 0x318);
    *(struct SavedBlock *)(save + 0x3c) =
        *(struct SavedBlock *)(lbl_803381B0 + 0x104);
}

void fn_8011A328(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802D8C20[];
    extern void *func_801B89C8();
    struct SavedBlock { unsigned int words[16]; };
    unsigned char *save = lbl_802D8C20;
    unsigned char *context = lbl_803381B0;
    unsigned char *context1, *context2, *context3;

    *(unsigned short *)(context + 0xe2) = *(unsigned short *)(save + 0x1a);
    *(unsigned short *)(context + 0xe0) = *(unsigned short *)(save + 0x18);
    func_801B89C8(context + 0x14c, save + 0x7c, 0x18);
    func_801B89C8(lbl_803381B0 + 0x730, save + 0x94, 0x318);
    *(struct SavedBlock *)(lbl_803381B0 + 0x104) = *(struct SavedBlock *)(save + 0x3c);
    context1 = lbl_803381B0;
    *(signed char *)(context1 + 0x57c) = -1;
    *(int *)(context1 + 0x148) = 0;
    context2 = lbl_803381B0;
    *(int *)(context1 + 0x144) = 0;
    if (context2[0xf1] == 0) {
        *(short *)(context2 + 0xf2) = 4;
    } else {
        *(short *)(context2 + 0xf2) = 2;
    }
    context3 = lbl_803381B0;
    *(unsigned short *)(context3 + 0xe4) = *(unsigned short *)(context3 + 0xe6);
    *(int *)(context3 + 0xa64) = 0;
    *(int *)(context3 + 0xa68) = 0;
    *(int *)(context3 + 0xa6c) = 0;
    if ((signed char)context3[0x15f] < 100) {
        context3[0x15f]++;
    }
}

struct SavedWords {
    unsigned int words[16];
};

struct RestoreOptions {
    unsigned char pad00[0x0c];
    unsigned char mode158, mode159;
    unsigned short active;
    unsigned char pad10, mode15d, pad12, count;
    unsigned char pad14[4];
};

struct RestoreContext {
    unsigned char pad00[0xe0];
    unsigned short value_e0, value_e2, value_e4, value_e6;
    unsigned char pad_e8[9], mode_f1;
    short value_f2;
    unsigned char pad_f4[0x10];
    struct SavedWords words104;
    int value144, value148;
    struct RestoreOptions options;
    unsigned char pad164[0x418];
    signed char field57c;
    unsigned char pad57d[0x1b3];
    unsigned char data730[0x318];
    unsigned char pad_a48[0x1c];
    int value_a64, value_a68, value_a6c;
};

struct SavedHeader {
    unsigned char pad00[0x18];
    unsigned short value18, value1a;
    unsigned char pad1c[0x20];
    struct SavedWords words3c;
    struct RestoreOptions options;
    unsigned char data94[0x318];
};

void fn_8011A468(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_803381B4;
    extern unsigned char lbl_802D8FD0[], lbl_802C6280[];
    extern unsigned char lbl_802D8CAF[], lbl_802D905F[];
    extern void *func_801B89C8();
    extern void fn_800E0E2C(void);
    register struct SavedHeader *save asm("r31") = (struct SavedHeader *)lbl_802D8FD0;
    struct RestoreContext *context = (struct RestoreContext *)lbl_803381B0;
    struct RestoreContext *context1, *context2, *context3;
    register int raw_value asm("r9") = context->options.mode15d;
    register int changed asm("r30") = raw_value == 4;

    context->value_e2 = save->value1a;
    context->value_e0 = save->value18;
    func_801B89C8(&context->options, &save->options, sizeof(context->options));
    func_801B89C8(((struct RestoreContext *)lbl_803381B0)->data730, save->data94, sizeof(context->data730));
    {
        register struct SavedWords *block asm("r4") = &save->words3c;
        /* Preserve the copy-source lifetime without emitting instructions. */
        asm("" : "+r"(block));
        ((struct RestoreContext *)lbl_803381B0)->words104 = *block;
    }
    context1 = (struct RestoreContext *)lbl_803381B0;
    context1->field57c = -1;
    context1->value148 = 0;
    context2 = (struct RestoreContext *)lbl_803381B0;
    context1->value144 = 0;
    if (context2->mode_f1 == 0) {
        context2->value_f2 = 4;
    } else {
        context2->value_f2 = 2;
    }
    context3 = (struct RestoreContext *)lbl_803381B0;
    context3->value_e4 = context3->value_e6;
    context3->value_a64 = 0;
    context3->value_a68 = 0;
    context3->value_a6c = 0;
    {
        unsigned char *player = lbl_802C6280;
        *(short *)(player + 0x112a) = 0;
    }
    if ((signed char)context3->options.count < 100) {
        context3->options.count++;
    }
    {
        struct RestoreContext *context_a = (struct RestoreContext *)lbl_803381B0;
        register struct RestoreContext *context_b asm("r11");
        register struct RestoreContext *context_c asm("r10");
        unsigned char count;
        /* Retail reuses the saved header register for both counter mirrors. */
        register unsigned long mirror_page asm("r31");
        register unsigned int active asm("r9");

        asm volatile("lis %0,%1@ha"
                     : "=b"(mirror_page) : "i"(lbl_802D8CAF) : "memory");
        count = context_a->options.count;
        asm("" : "+r"(context_a) : "r"(count));
        context_b = context_a;
        asm("" : "+r"(context_b) : "r"(context_a));
        context_c = context_a;
        asm volatile("stb %0,%1@l(%2)"
                     : : "r"(count), "i"(lbl_802D8CAF),
                         "b"(mirror_page) : "memory");
        asm volatile("lis %0,%1@ha"
                     : "=b"(mirror_page) : "i"(lbl_802D905F) : "memory");
        asm volatile("stb %0,%1@l(%2)"
                     : : "r"(context_b->options.count), "i"(lbl_802D905F),
                         "b"(mirror_page) : "memory");
        active = context_c->options.active;
        if (active) {
            if (changed) fn_800E0E2C();
            ((struct RestoreContext *)lbl_803381B0)->options.mode158 = 8;
            ((struct RestoreContext *)lbl_803381B0)->options.mode159 = 0;
            { unsigned int *flags = &lbl_803381B4; *flags |= 0x100000; }
        }
    }
}

extern unsigned char *lbl_8033822C;

void fn_8011A628(int state, int substate)
{
    lbl_8033822C[0] = state;
    lbl_8033822C[1] = substate;
}

void fn_8011A63C(int mode)
{
    extern void *fn_800C5228(int, int, float *, int);
    float position[3];
    unsigned char *effect;

    position[0] = 256.0f;
    position[1] = 224.0f;
    position[2] = 0.0f;
    if (mode) {
        effect = fn_800C5228(0x333, 0, position, 21);
    } else {
        effect = fn_800C5228(0x334, 0, position, 21);
    }
    *(float *)(effect + 0xa8) = *(float *)(effect + 0xac) =
        *(float *)(effect + 0xb0) = 128.0f;
    position[0] = 256.0f;
    position[1] = 224.0f;
    position[2] = 0.0f;
    effect = fn_800C5228(0x1c3, 0, position, 17);
    *(float *)(effect + 0x98) = *(float *)(effect + 0x90) = 8.0f;
    *(unsigned int *)(effect + 0x10c) = 0x1000500;
    position[0] = 126.0f;
    position[1] = 24.0f;
    position[2] = 0.0f;
    fn_800C5228(0x1a4, 0, position, 16);
    position[0] = 281.0f;
    position[1] = 24.0f;
    position[2] = 0.0f;
    fn_800C5228(0x35, 0, position, 16);
    position[0] = 288.0f;
    position[1] = 42.0f;
    position[2] = 0.0f;
    fn_800C5228(0x36, 0, position, 15);
    position[0] = 365.0f;
    position[1] = 26.0f;
    position[2] = 0.0f;
    fn_800C5228(0x37, 0, position, 16);
    position[0] = 382.0f;
    position[1] = 34.0f;
    position[2] = 0.0f;
    fn_800C5228(0x38, 0, position, 15);
    position[0] = 435.0f;
    position[1] = 26.0f;
    position[2] = 0.0f;
    fn_800C5228(0x39, 0, position, 16);
    position[0] = 478.0f;
    position[1] = 26.0f;
    position[2] = 0.0f;
    fn_800C5228(0x1d2, 0, position, 15);
    position[0] = 259.0f;
    position[1] = 415.0f;
    position[2] = 0.0f;
    fn_800C5228(0x1a7, 0, position, 16);
}

void fn_8011A884(void *entry, int input_mode, float y)
{
    extern signed char *lbl_80338100;
    extern unsigned int lbl_803381B4;
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_801C41E0(long long, void *);
    extern long long fn_801C43E4(void *);
    extern int func_801B7EE4(char *, const char *, ...);
    extern void fn_8011B688(signed char *, int, int, int, float, void **);
    struct MenuWidgetColorNode;
    extern void fn_8011B53C(struct MenuWidgetColorNode **, float, float, float, float);
    extern void *lbl_802C7260[], *lbl_802C729C[], *lbl_802C72D8[];
    extern char lbl_80204A2C[], lbl_80204A3C[], lbl_80204AFC[];
    extern unsigned short lbl_8023AFBC[], lbl_8023AFC4[];
    struct IconTable {
        int ids[45];
    };
    extern const struct IconTable lbl_80204A48[];
    float position[4];
    const float zero = 0.0f;
    char text[16];
    struct Calendar {
        int sec, min, hour, day, month, year, weekday, yearday, msec, usec;
    } calendar;
    struct IconTable icons;
    struct SaveRecord {
        long long ticks;
        unsigned int checksum;
        signed char character, slot, stage, variant;
        unsigned int flags;
        char pad14[0x15];
        signed char difficulty;
        char pad2a[0x65];
        signed char count, hero;
    };
    struct SaveRecord *save = entry;
    struct Effect {
        char pad[0x90];
        float sx, sy, sz;
        char pad9c[12];
        float r, g, b;
    };
    struct Effect *effect;
    unsigned int brightness;
    float color;
    /* Retain the original entry-save order while keeping the public ABI. */
    register int mode asm("r24") = input_mode;
    int slot_icon;
    int character, label, second, status;

    if (*(short *)(lbl_80338100 + 0xe) && mode)
        mode = 2;
    if (mode == 0)
        brightness = 45;
    else if (mode == 1)
        brightness = 255;
    else
        brightness = 90;
    if (save->character < 0)
        character = 0;
    else
        character = save->character;
    position[0] = 257.0f;
    position[1] = y + 84.0f;
    position[2] = zero;
    effect = fn_800C5228(character + 0x1c7, 0, position, 19);
    color = (float)brightness;
    effect->r = effect->g = effect->b = color;
    position[0] = save->slot * 41 + 102;
    position[1] = 408.0f;
    position[2] = zero;
    slot_icon = mode ? 0x1b2 : 0x1a8;
    fn_800C5228(slot_icon + save->slot, 0, position, 15);
    position[0] = 31.0f;
    position[1] = y + 108.0f;
    position[2] = zero;
    effect = fn_800C5228(0x1a5, 0, position, 18);
    effect->r = effect->g = effect->b = color;
    position[0] = 62.0f;
    position[1] = y + 105.0f;
    position[2] = zero;
    if (mode) {
        effect = fn_800C5228(save->slot + 0x1b2, 0, position, 17);
        effect->r = effect->g = effect->b = color;
    } else {
        /* This unused hint retains li r4,0 instead of copying the zero mode. */
        register int zero_argument asm("r4") = 0;
        effect = fn_800C5228(save->slot + 0x1a8, 0, position, 17);
        effect->r = effect->g = effect->b = color;
    }
    if (save->character >= 0) {
        fn_801C41E0(save->ticks, &calendar);
        func_801B7EE4(text, lbl_80204A2C, calendar.month + 1, calendar.day, calendar.year);
        fn_8011B688((signed char *)text, 150, (int)(y + 62.0f), 18, 0.2f, lbl_802C7260);
        func_801B7EE4(text, lbl_80204A3C, calendar.hour, calendar.min);
        fn_8011B688((signed char *)text, 290, (int)(y + 62.0f), 18, 0.2f, lbl_802C729C);
        if (mode == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C7260, 43.0f, 38.0f, 14.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C729C, 43.0f, 38.0f, 14.0f, 255.0f);
        } else if (mode == 1) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C7260, 250.0f, 221.0f, 85.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C729C, 250.0f, 221.0f, 85.0f, 255.0f);
        } else if (mode == 2) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C7260, 87.0f, 77.0f, 29.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C729C, 87.0f, 77.0f, 29.0f, 255.0f);
        }
        save->ticks = fn_801C43E4(&calendar);
        icons = lbl_80204A48[0];
        if (save->stage == 5) {
            label = icons.ids[save->variant != 1 ? 26 : 25];
            second = icons.ids[save->variant != 1 ? 28 : 27];
        } else if (save->stage == 0) {
            label = icons.ids[(save->variant == 0 || save->variant == 4) ? 0 : 1];
            second = icons.ids[2 + ((save->variant == 0 || save->variant == 4) ? 0 : 1)];
        } else {
            label = icons.ids[save->stage * 5 + (save->variant ? 1 : 0)];
            second = icons.ids[save->stage * 5 + (save->variant ? 3 : 2)];
        }
        status = icons.ids[save->stage * 5 + 4];
        if (save->stage == 0) {
            if (save->hero == 6) {
                if (save->variant == 0 || save->variant == 4) label = 0x3ad;
                else label = 0x3ae;
            } else if (save->hero == 8) {
                if (save->variant == 0 || save->variant == 4) label = 0x3b1;
                else label = 0x3b2;
            } else if (save->hero == 7) {
                if (save->variant == 0 || save->variant == 4) label = 0x3b5;
                else label = 0x3b6;
            }
        } else if (save->stage == 6) {
            if (save->hero == 6) label = save->variant == 0 ? 0x3af : 0x3b0;
            else if (save->hero == 8) label = save->variant == 0 ? 0x3b3 : 0x3b4;
            else if (save->hero == 7) label = save->variant == 0 ? 0x3b7 : 0x3b8;
        }
        position[0] = 160.0f;
        position[1] = y + 98.0f;
        position[2] = zero;
        effect = fn_800C5228(status, 0, position, 18);
        if (save->hero == 0 ? (save->flags & 0x10000) :
            save->hero == 6 ? (save->flags & 0x20000) :
            save->hero == 7 ? (save->flags & 0x80000) :
            save->hero == 8 ? (save->flags & 0x40000) : 0) {
            effect->b = effect->r = (float)brightness;
            effect->g = (float)(int)(brightness >> 1);
        } else {
            effect->r = effect->g = effect->b = (float)brightness;
        }
        position[0] = 403.0f;
        position[1] = y + 85.0f;
        position[2] = zero;
        effect = fn_800C5228(second, 0, position, 18);
        color = (float)brightness;
        effect->r = effect->g = effect->b = color;
        /* Keep this indirect access shape for the original load scheduling. */
        if (!(*(unsigned int *)(void *)&lbl_803381B4 & 0x80000) || ((unsigned short *)&save->flags)[1] != 0xffff) {
            position[0] = 245.0f;
            position[1] = y + 98.0f;
            position[2] = zero;
            effect = fn_800C5228(label, 0, position, 18);
            effect->r = effect->g = effect->b = color;
        } else {
            position[0] = 245.0f;
            position[1] = y + 98.0f;
            position[2] = zero;
            effect = fn_800C5228(0x3eb, 0, position, 18);
            effect->r = effect->g = effect->b = color;
        }
        func_801B7EE4(text, lbl_80204AFC, save->count);
        fn_8011B688((signed char *)text, 468, (int)(y + 102.0f), 18, 0.3f, lbl_802C72D8);
        if (mode == 0)
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C72D8, 43.0f, 38.0f, 14.0f, 255.0f);
        else if (mode == 1)
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C72D8, 250.0f, 221.0f, 85.0f, 255.0f);
        else
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_802C72D8, 87.0f, 77.0f, 29.0f, 255.0f);
        position[0] = 107.0f;
        position[1] = y + 98.0f;
        position[2] = zero;
        effect = fn_800C5228(lbl_8023AFBC[save->character], 0, position, 18);
        effect->r = effect->g = effect->b = (float)brightness;
        position[0] = 44.0f;
        position[1] = y + 78.0f;
        position[2] = zero;
        effect = fn_800C5228(lbl_8023AFC4[save->difficulty], 0, position, 18);
        effect->r = effect->g = effect->b = (float)brightness;
        if (save->flags & 0x10000000) {
            position[0] = 107.0f;
            position[1] = y + 62.0f;
            position[2] = zero;
            effect = fn_800C5228(0x1a6, 0, position, 18);
            effect->r = effect->g = effect->b = (float)brightness;
        }
        if (save->count) {
            position[0] = 474.0f;
            position[1] = y + 65.0f;
            position[2] = zero;
            effect = fn_800C5228(0x121, 0, position, 18);
            effect->r = effect->g = effect->b = (float)brightness;
            effect->sz = 0.7f;
        }
    }
}
