#include "include_asm.h"

extern signed char *lbl_80338100;
extern int fn_80007B0C(void);

int fn_80007A40(void)
{
    int result;
    *(int *)(lbl_80338100 + 8) = 2;
    result = fn_80007B0C();
    if (result != 0) {
        signed char *state = lbl_80338100;
        state[2] = 0;
        state[1] = 0;
    }
    return result;
}

int fn_80007A84(void)
{
    extern signed char *lbl_80338100;
    extern int fn_80007B0C(void);
    int result;
    signed char *state;

    *(int *)(lbl_80338100 + 8) = 1;
    result = fn_80007B0C();
    if (result) {
        state = lbl_80338100;
        state[2] = 0;
        state[1] = 0;
    }
    return result;
}

extern signed char *lbl_80338100;

extern int fn_80007B0C(void);

int fn_80007AC8(void)
{
    int result;
    *(int *)(lbl_80338100 + 8) = 3;
    result = fn_80007B0C();
    if (result) {
        signed char *state = lbl_80338100;
        state[2] = 0;
        state[1] = 0;
    }
    return result;
}

int fn_80007B0C(void)
{
    extern int fn_800092BC(int channel, int active);
    extern int fn_801E3620(int channel, void *work, void (*detach)(int, int), void (*callback)(int, int));
    extern int fn_801E1658(int channel);
    extern int fn_801E2E3C(int channel);
    extern int CARDOpen(int channel, const char *name, void *file);
    extern int CARDFreeBlocks(int channel, int *bytes, int *files);
    extern int CARDCreateAsync(int channel, const char *name, unsigned int size, void *file, void (*callback)(int, int));
    extern int fn_801E4E8C(void *file, void *buffer, int size, int offset, void (*callback)(int, int));
    extern int fn_801E4B24(void *file, void *buffer, int size, int offset, void (*callback)(int, int));
    extern int fn_801E534C(int channel, int file, void *status);
    extern int fn_801E5478(int channel, int file, void *status, void (*callback)(int, int));
    extern int fn_80009050(void);
    extern int fn_80008E1C(void);
    extern void fn_800090C0(int channel, int result);
    extern int fn_80007FB8(int channel, int result);
    extern void fn_80007FE8(void);
    extern void memset_like(void *, int, int, ...);
    extern char lbl_801F6E38[];
    extern unsigned int lbl_803381B4;
    typedef struct CardState {
        signed char state, substate;
        unsigned char pad02[0x12];
        int probe[2];
        int entries[2];
        unsigned char pad24[0x10];
        int channel;
    } CardState;
    int result;
    fn_800092BC(*(int *)(lbl_80338100 + 0x34), 0);
    switch (lbl_80338100[1]) {
    case 0:
        result = ((CardState *)lbl_80338100)->probe[*(int *)(lbl_80338100 + 0x34)];
        if (result == 0) {
            fn_801E3620(*(int *)(lbl_80338100 + 0x34), *(void **)(lbl_80338100 + 0x5c), 0, 0);
            lbl_80338100[1]++;
        } else {
            return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
        }
        break;
    case 1:
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        if (result != -6 && result != 0)
            return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
        {
            signed char *state = lbl_80338100;
            *(int *)(state + 0x1c) = -1;
            fn_801E2E3C(*(int *)(state + 0x34));
        }
        lbl_80338100[1]++;
        break;
    case 2:
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        if (result == 0)
            lbl_80338100[1]++;
        else
            return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
        break;
    case 3:
        result = CARDOpen(*(int *)(lbl_80338100 + 0x34), lbl_801F6E38, lbl_80338100 + 0x44);
        switch (result) {
        case -4:
            if (*(int *)(lbl_80338100 + 8) == 3) {
                signed char *state = lbl_80338100;
                *(int *)(state + 0x40) = 0;
                *(int *)(state + 0x3c) = 0;
                state[1]++;
            } else {
                return 2;
            }
            break;
        case 0: {
            signed char *state = lbl_80338100;
            *(int *)(state + 0x38) = *(int *)(state + 0x48);
            if (*(int *)(state + 8) == 3) {
                unsigned int *flags = &lbl_803381B4;
                *flags |= 0x20000000;
                fn_801E4E8C(state + 0x44, *(void **)(state + 0x58), 0x8000, 0, 0);
                lbl_80338100[1] = 8;
            } else {
                fn_801E4B24(state + 0x44, *(void **)(state + 0x58), 0x8000, 0, 0);
                lbl_80338100[1] = 9;
            }
            break;
        }
        default:
            return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
        }
        break;
    case 4:
        result = CARDFreeBlocks(*(int *)(lbl_80338100 + 0x34), (int *)(lbl_80338100 + 0x3c), (int *)(lbl_80338100 + 0x40));
        switch (result) {
        case -1:
            break;
        case 0: {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            if (*(int *)(lbl_80338100 + 0x3c) <= 0x7fff || *(int *)(lbl_80338100 + 0x40) <= 0)
                return -9;
            ((CardState *)lbl_80338100)->entries[*(int *)(lbl_80338100 + 0x34)] = 2;
            *flags |= 0x20000000;
            CARDCreateAsync(*(int *)(lbl_80338100 + 0x34), lbl_801F6E38, 0x8000, lbl_80338100 + 0x44, 0);
            lbl_80338100[1]++;
            goto done;
        }
        default: {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            break;
        }
        }
        return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
    case 5:
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        switch (result) {
        case -1:
            break;
        case 0: {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x20000000;
            fn_801E4E8C(lbl_80338100 + 0x44, *(void **)(lbl_80338100 + 0x58), 0x8000, 0, 0);
            lbl_80338100[1]++;
            goto done;
        }
        default: {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            break;
        }
        }
        return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
    case 6:
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        switch (result) {
        case -1:
            break;
        case 0: {
            unsigned int *flags = &lbl_803381B4;
            signed char *state = lbl_80338100;
            *flags &= ~0x20000000;
            *(int *)(state + 0x38) = *(int *)(state + 0x48);
            memset_like(*(void **)(state + 0x60), 0, 0x6c);
            fn_80007FE8();
            fn_801E5478(*(int *)(lbl_80338100 + 0x34), *(int *)(lbl_80338100 + 0x38), *(void **)(lbl_80338100 + 0x60), 0);
            lbl_80338100[1]++;
            goto done;
        }
        default: {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            break;
        }
        }
        return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
    case 7: {
        unsigned int *flags = &lbl_803381B4;
        *flags &= ~0x20000000;
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        if (result != 0)
            return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
        ((CardState *)lbl_80338100)->entries[*(int *)(lbl_80338100 + 0x34)] = 1;
        return 1;
    }
    case 8:
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        switch (result) {
        case -1:
            break;
        case 0: {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            return 1;
        }
        default: {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            break;
        }
        }
        return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
    case 9:
        result = fn_801E534C(*(int *)(lbl_80338100 + 0x34), *(int *)(lbl_80338100 + 0x38), *(void **)(lbl_80338100 + 0x60));
        if (result == 0) {
            if (fn_80009050() == 0)
                return -50;
            fn_801E4B24(lbl_80338100 + 0x44, *(void **)(lbl_80338100 + 0x58), 0x8000, 0, 0);
            ((CardState *)lbl_80338100)->entries[*(int *)(lbl_80338100 + 0x34)] = 1;
            lbl_80338100[1]++;
        } else {
            fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
        }
    case 10:
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        if (result == 0) {
            if (fn_80008E1C() == 0)
                return -50;
            return 1;
        }
        return fn_80007FB8(*(int *)(lbl_80338100 + 0x34), result);
    }
done:
    return 0;
}

int fn_80007FB8(int channel, int result)
{
    switch (result) {
    case 0:
    case -1:
        return 0;
    case -3:
        return -3;
    default:
        return result;
    }
}

void fn_80007FE8(void)
{
    extern void func_801BEEFC(void *address, unsigned int size);
    unsigned int new_speed;
    unsigned char *stat = *(unsigned char **)(lbl_80338100 + 0x60);
    unsigned int banner = stat[0x2e];
    unsigned short format = *(unsigned short *)(stat + 0x34);
    unsigned short speed = *(unsigned short *)(stat + 0x36);
    banner = (banner | 2) & 0xfa;
    format = (format & 0xfffc) | 2;
    new_speed = speed | 3;
    new_speed &= ~12;
    *(unsigned int *)(stat + 0x38) = 0;
    *(unsigned int *)(stat + 0x30) = 0x40;
    *(unsigned short *)(stat + 0x34) = format;
    *(unsigned short *)(stat + 0x36) = new_speed;
    stat[0x2e] = banner;
    func_801BEEFC(stat, 0x6c);
}

int fn_80008058(void)
{
    extern int fn_8000B844(int, unsigned int *, unsigned int *, unsigned int *);
    extern unsigned int fn_80009080(unsigned int *data, int size);
    typedef struct SaveBlock { unsigned int words[256]; } SaveBlock;
    signed char *state = lbl_80338100;
    signed char *base = *(signed char **)(state + 0x58);
    int i;
    goto check;
fail:
    return 0;
check:
    if (fn_8000B844(*(int *)(state + 4), 0, 0, 0) != 1)
        goto fail;
    *(unsigned int *)(base + 0x2404) = 0x19711019;
    *(unsigned int *)(base + 0x2408) = 0;
    *(unsigned int *)(base + 0x2400) = fn_80009080((unsigned int *)(base + 0x2400), 0x400);
    *(SaveBlock *)(base + 0x5000) = *(SaveBlock *)(base + 0x2400);
    for (i = 0; i < 10; i++) {
        *(base + (i << 10) + 0x280d) = i;
        *(base + (i << 10) + 0x280c) = -1;
        *(unsigned int *)(base + (i << 10) + 0x2808) = fn_80009080((unsigned int *)(base + ((i << 10) + 0x2800)), 0x400);
        *(SaveBlock *)(base + ((i << 10) + 0x5400)) = *(SaveBlock *)(base + ((i << 10) + 0x2800));
    }
    *(int *)(lbl_80338100 + 4) = -1;
    return 1;
}

int fn_800081F4(void)
{
    extern int (*lbl_8020E4A0[])(void);
    typedef struct SaveCardDispatchState {
        signed char state;
        unsigned char pad01[0x13];
        int entries[8];
        int channel;
    } SaveCardDispatchState;
    SaveCardDispatchState *state = (SaveCardDispatchState *)lbl_80338100;
    if (state->entries[state->channel] == -1 && lbl_80338100[0] != 8)
        return 0;
    return lbl_8020E4A0[lbl_80338100[0]]();
}

extern signed char *lbl_80338100;

void fn_80008264(int state, int substate)
{
    lbl_80338100[0] = state;
    lbl_80338100[1] = substate;
}

int fn_80008278(void)
{
    extern int fn_800092BC(int channel, int active);
    extern void fn_80008264(int state, int substate);
    extern unsigned char lbl_802C8C00[];
    extern unsigned char lbl_80257CA0[];
    extern unsigned char lbl_80261CA0[];
    extern unsigned int lbl_803381B4;

    signed char *state;

    if (lbl_80338100[1] < 60) {
        lbl_80338100[1]++;
        fn_800092BC(*(int *)(lbl_80338100 + 0x34), 0);
    }
    state = lbl_80338100;
    *(void **)(state + 0x58) = lbl_802C8C00;
    *(void **)(state + 0x5c) = lbl_80257CA0;
    *(void **)(state + 0x60) = lbl_80261CA0;
    *(short *)(state + 0x0c) = 0;
    *(int *)(state + 0x34) = 0;
    *(int *)(state + 0x10) = 0;
    state[3] = 0;
    if (!(lbl_803381B4 & 0x2000)) {
        fn_80008264(1, 0);
        return 0;
    }
    return 1;
}

int fn_8000831C(void)
{
    extern void fn_80008264(int state, int substate);

    typedef struct SaveCardStartState {
        signed char prefix[3];
        signed char flag;
        signed char pad04[0x0c];
        int field10;
        signed char pad14[0x20];
        int channel;
    } SaveCardStartState;

    SaveCardStartState *state = (SaveCardStartState *)lbl_80338100;
    state->channel = 1;
    state->field10 = 0;
    state->flag = 0;
    fn_80008264(3, 0);
    return 0;
}

int fn_80008360(void)
{
    extern int fn_800092BC(int channel, int active);
    extern int fn_801E3620(int channel, void *work, void (*detach)(int, int), void (*callback)(int, int));
    extern int fn_801E1658(int channel);
    extern int fn_801E2E3C(int channel);
    extern int CARDOpen(int channel, const char *name, void *file);
    extern int CARDFreeBlocks(int channel, int *bytes, int *files);
    extern int fn_801E534C(int channel, int file, void *status);
    extern int fn_80009050(void);
    extern int fn_801E4B24(void *file, void *buffer, int size, int offset, void (*callback)(int, int));
    extern int fn_80008E1C(void);
    extern void fn_80008264(int state, int substate);
    extern void fn_800090C0(int channel, int result);
    extern char lbl_801F6E38[];
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_803381B4;
    typedef struct CardState {
        signed char state, substate;
        unsigned char pad02[0x12];
        int probe[2];
        int entries[2];
        unsigned char pad24[0x10];
        int channel;
    } CardState;
    int result;
    int waiting = fn_800092BC(*(int *)(lbl_80338100 + 0x34), 1);
    if (waiting == 0) {
        switch (lbl_80338100[1]) {
        case 0:
            result = ((CardState *)lbl_80338100)->probe[*(int *)(lbl_80338100 + 0x34)];
            if (result == 0) {
                fn_801E3620(*(int *)(lbl_80338100 + 0x34), *(void **)(lbl_80338100 + 0x5c), 0, 0);
                lbl_80338100[1]++;
            } else {
                fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
            }
            break;
        case 1:
            result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
            if (result == -6 || result == 0) {
                signed char *state = lbl_80338100;
                *(int *)(state + 0x1c) = -1;
                fn_801E2E3C(*(int *)(state + 0x34));
                lbl_80338100[1]++;
            } else {
                fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
            }
            break;
        case 2:
            result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
            if (result == 0)
                lbl_80338100[1]++;
            else
                fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
            break;
        case 3:
            result = CARDOpen(*(int *)(lbl_80338100 + 0x34), lbl_801F6E38, lbl_80338100 + 0x44);
            switch (result) {
            case -4: {
                signed char *state = lbl_80338100;
                *(int *)(state + 0x40) = waiting;
                *(int *)(state + 0x3c) = waiting;
                state[1]++;
                break;
            }
            case 0: {
                signed char *state = lbl_80338100;
                *(int *)(state + 0x38) = *(int *)(state + 0x48);
                state[1] += 2;
                break;
            }
            default:
                fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
                break;
            }
            break;
        case 4:
            result = CARDFreeBlocks(*(int *)(lbl_80338100 + 0x34), (int *)(lbl_80338100 + 0x3c), (int *)(lbl_80338100 + 0x40));
            if (result == 0) {
                if (*(int *)(lbl_80338100 + 0x3c) <= 0x7fff || *(int *)(lbl_80338100 + 0x40) <= 0) {
                    fn_80008264(5, 0);
                } else {
                    ((CardState *)lbl_80338100)->entries[*(int *)(lbl_80338100 + 0x34)] = 2;
                    fn_80008264(4, 0);
                }
            } else {
                fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
            }
            break;
        case 5:
            result = fn_801E534C(*(int *)(lbl_80338100 + 0x34), *(int *)(lbl_80338100 + 0x38), *(void **)(lbl_80338100 + 0x60));
            if (result == 0) {
                if (fn_80009050()) {
                    fn_801E4B24(lbl_80338100 + 0x44, *(void **)(lbl_80338100 + 0x58), 0x8000, 0, 0);
                    lbl_80338100[1]++;
                } else {
                    fn_80008264(7, 0);
                }
            } else {
                fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
            }
            break;
        case 6:
            result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
            if (result == 0) {
                if (fn_80008E1C() == 0) {
                    fn_80008264(7, 0);
                } else {
                    signed char *state = lbl_80338100;
                    unsigned char *buffer = *(unsigned char **)(state + 0x58);
                    *(unsigned int *)(lbl_803381B0 + 0xd4) |= *(unsigned short *)(buffer + 0x240a);
                    if (*(short *)(state + 0x0c) == 0) {
                        if (buffer[0x240d] == 0) {
                            unsigned int *flags = &lbl_803381B4;
                            *flags |= 0x04000000;
                        } else {
                            unsigned int *flags = &lbl_803381B4;
                            *flags &= ~0x04000000;
                        }
                        if (buffer[0x240c] == 0) {
                            unsigned int *flags = &lbl_803381B4;
                            *flags |= 0x40000;
                            *flags &= ~0x30000;
                        } else if (buffer[0x240c] == 1) {
                            unsigned int *flags = &lbl_803381B4;
                            *flags &= ~0x40000;
                            *flags |= 0x20000;
                            *flags &= ~0x10000;
                        } else if (buffer[0x240c] == 2) {
                            unsigned int *flags = &lbl_803381B4;
                            *flags &= ~0x60000;
                            *flags |= 0x10000;
                        }
                        *(short *)(lbl_80338100 + 0x0c) = 1;
                    }
                    ((CardState *)lbl_80338100)->entries[*(int *)(lbl_80338100 + 0x34)] = 1;
                    fn_80008264(4, 0);
                }
            } else {
                fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
            }
            break;
        }
    }
    return 0;
}

int fn_800086A4(void)
{
    extern int fn_801E385C(int channel);
    extern unsigned int lbl_803381B4;

    fn_801E385C(0);
    fn_801E385C(1);
    {
        unsigned int *flags = &lbl_803381B4;
        *flags |= 0x2000;
    }
    *(int *)(lbl_80338100 + 0x34) = 0;
    return 1;
}

int fn_800086F0(void)
{
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern void fn_80008264(int state, int substate);
    extern int fn_80129D10(int bus, int sound);
    extern unsigned int lbl_803381B4;
    extern unsigned int lbl_8026E958[];
    typedef struct SaveCardPromptState {
        unsigned char pad00[0x14];
        int probe[2];
        int result[2];
        unsigned char pad24[0x10];
        int channel;
    } SaveCardPromptState;
    int result;

    if (*(int *)(lbl_80338100 + 0x34) == 1 &&
        (*(int *)(lbl_80338100 + 0x1c) == 1 ||
         *(int *)(lbl_80338100 + 0x1c) == 2)) {
        fn_80008264(4, 0);
        return 0;
    } else if (((SaveCardPromptState *)lbl_80338100)->probe[*(int *)(lbl_80338100 + 0x34)] == -3) {
        int next;
        if (*(int *)(lbl_80338100 + 0x34) == 0) {
            next = 0;
        } else {
            next = 2;
            /* Preserve this setup before the shared transition call. */
            asm("");
        }
        fn_80008264(next, 0);
        return 0;
    } else {
        fn_80009384(6);
        result = fn_80009728(2);
        if (result == 0) {
            if (*(int *)(lbl_80338100 + 0x34) == 0)
                fn_80008264(2, 0);
            else
                fn_80008264(8, 0);
            return 0;
        } else if (result == 1) {
            if (*(int *)(lbl_80338100 + 0x34) == 0)
                fn_80008264(0, 0);
            else
                fn_80008264(2, 0);
            return 0;
        } else if (result == 2) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x82000000;
            return 0;
        } else if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            if (*(int *)(lbl_80338100 + 0x34) == 0)
                fn_80008264(2, 0);
            else
                fn_80008264(8, 0);
        }
    }
    return 0;
}

int fn_80008820(void)
{
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern void fn_80008264(int state, int substate);
    typedef struct SaveCardPromptState {
        signed char state, substate;
        unsigned char pad02[0x12];
        int probe[2];
        int entries[2];
        unsigned char pad24[0x10];
        int channel;
    } SaveCardPromptState;
    int result;

    if (*(int *)(lbl_80338100 + 0x34) == 1 &&
        (*(int *)(lbl_80338100 + 0x1c) == 1 ||
         *(int *)(lbl_80338100 + 0x1c) == 2)) {
        fn_80008264(4, 0);
    } else if (((SaveCardPromptState *)lbl_80338100)->probe[*(int *)(lbl_80338100 + 0x34)] == -3) {
        int next;
        if (*(int *)(lbl_80338100 + 0x34) == 0) {
            next = 0;
        } else {
            next = 2;
            /* Preserve this setup before the shared transition call. */
            asm("");
        }
        fn_80008264(next, 0);
    } else {
        switch (lbl_80338100[1]) {
        case 0:
            fn_80009384(1);
            result = fn_80009728(3);
            if (result == 0) {
                if (*(int *)(lbl_80338100 + 0x34) == 0)
                    fn_80008264(2, 0);
                else
                    fn_80008264(8, 0);
            } else if (result == 1) {
                if (*(int *)(lbl_80338100 + 0x34) == 0)
                    fn_80008264(0, 0);
                else
                    fn_80008264(2, 0);
            } else if (result == 2) {
                lbl_80338100[3] = 1;
                lbl_80338100[1]++;
            }
            break;
        case 1:
            fn_80009384(8);
            result = fn_80009728(5);
            if (result == 0) {
                fn_80008264(13, 0);
            } else if (result == 1) {
                if (*(int *)(lbl_80338100 + 0x34) == 0)
                    fn_80008264(2, 0);
                else
                    fn_80008264(8, 0);
            }
            break;
        default:
            break;
        }
    }
    return 0;
}

int fn_80008980(void)
{
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern void fn_80008264(int state, int substate);
    extern int fn_80129D10(int bus, int sound);
    extern unsigned int lbl_8026E958[];
    typedef struct SaveCardConfirmState {
        signed char state, substate;
        unsigned char pad02[0x12];
        int probe[2];
        int result[2];
        unsigned char pad24[0x10];
        int channel;
    } SaveCardConfirmState;
    int result;

    if (*(int *)(lbl_80338100 + 0x34) == 1 &&
        (*(int *)(lbl_80338100 + 0x1c) == 1 ||
         *(int *)(lbl_80338100 + 0x1c) == 2)) {
        fn_80008264(4, 0);
        return 0;
    }
    if (((SaveCardConfirmState *)lbl_80338100)->probe[*(int *)(lbl_80338100 + 0x34)] == -3) {
        int next;
        if (*(int *)(lbl_80338100 + 0x34) == 0) {
            next = 0;
        } else {
            next = 2;
            /* Preserve this setup before the shared transition call. */
            asm("");
        }
        fn_80008264(next, 0);
        return 0;
    }
    {
        switch (lbl_80338100[1]) {
        case 0:
            fn_80009384(2);
            if (lbl_8026E958[0] & 0x100) {
                fn_80129D10(1, 6);
                lbl_80338100[3] = 1;
                lbl_80338100[1]++;
            }
            break;
        case 1:
            fn_80009384(9);
            result = fn_80009728(5);
            if (result == 0)
                fn_80008264(12, 0);
            else if (result == 1) {
                if (*(int *)(lbl_80338100 + 0x34) == 0)
                    fn_80008264(2, 0);
                else
                    fn_80008264(8, 0);
            }
            break;
        }
    }
    return 0;
}

int fn_80008AAC(void)
{
    extern void fn_80009384(int message);
    extern int fn_80009728(int mode);
    extern void fn_80008264(int state, int substate);
    int result;

    if (*(int *)(lbl_80338100 + 0x1c) == 1 ||
        *(int *)(lbl_80338100 + 0x1c) == 2 ||
        *(int *)(lbl_80338100 + 0x20) == 1 ||
        *(int *)(lbl_80338100 + 0x20) == 2) {
        fn_80008264(4, 0);
    } else {
        fn_80009384(7);
        result = fn_80009728(0);
        if (result == 0)
            fn_80008264(4, 0);
        else if (result == 1)
            fn_80008264(0, 0);
    }
    return 0;
}

int fn_80008B30(void)
{
    extern void fn_80009384(int message);
    extern void fn_80008264(int state, int substate);
    extern int fn_80129D10(int, int);
    extern unsigned int lbl_8026E958[];
    typedef struct SaveCardProbeState {
        unsigned char pad00[0x14];
        int probe[2];
        int result[2];
        unsigned char pad24[0x10];
        int channel;
    } SaveCardProbeState;

    if (*(int *)(lbl_80338100 + 0x34) == 1) {
        if (*(int *)(lbl_80338100 + 0x1c) == 1 ||
            *(int *)(lbl_80338100 + 0x1c) == 2) {
            fn_80008264(4, 0);
            return 0;
        }
    } else if (*(int *)(lbl_80338100 + 0x34) == 0) {
        *(int *)(lbl_80338100 + 0x1c) = 0;
        fn_80008264(2, 0);
        return 0;
    }
    if (((SaveCardProbeState *)lbl_80338100)->probe[*(int *)(lbl_80338100 + 0x34)] != -3) {
        int next;
        if (*(int *)(lbl_80338100 + 0x34) == 0) {
            next = 0;
        } else {
            next = 2;
            /* Preserve this setup before the shared transition call. */
            asm("");
        }
        fn_80008264(next, 0);
        return 0;
    } else {
        if (*(int *)(lbl_80338100 + 0x1c) == -2) {
            *(int *)(lbl_80338100 + 0x34) = 0;
            fn_80009384(0);
            *(int *)(lbl_80338100 + 0x34) = 1;
        } else {
            fn_80009384(0);
        }
        if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            if (*(int *)(lbl_80338100 + 0x34) == 0)
                fn_80008264(2, 0);
            else
                fn_80008264(8, 0);
        }
    }
    return 0;
}

int fn_80008C38(void)
{
    extern void fn_80009384(int message);
    extern void fn_80008264(int state, int substate);
    extern unsigned int lbl_8026E958[];
    typedef struct SaveCardCheckState {
        unsigned char state;
        unsigned char pad01[0x13];
        int probe[2];
        int result[2];
        unsigned char pad24[0x10];
        int channel;
    } SaveCardCheckState;

    if (*(int *)(lbl_80338100 + 0x34) == 1 &&
        (*(int *)(lbl_80338100 + 0x1c) == 1 ||
         *(int *)(lbl_80338100 + 0x1c) == 2)) {
        fn_80008264(4, 0);
    } else if (((SaveCardCheckState *)lbl_80338100)->probe[*(int *)(lbl_80338100 + 0x34)] == -3) {
        if (*(int *)(lbl_80338100 + 0x34) == 0)
            fn_80008264(0, 0);
        else
            fn_80008264(2, 0);
    } else {
        if ((unsigned char)lbl_80338100[0] == 10)
            fn_80009384(4);
        else
            fn_80009384(3);
        if (lbl_8026E958[0] & 0x100) {
            if (*(int *)(lbl_80338100 + 0x34) == 0)
                fn_80008264(2, 0);
            else if (*(int *)(lbl_80338100 + 0x1c) == 0 ||
                     *(int *)(lbl_80338100 + 0x1c) == -2 ||
                     *(int *)(lbl_80338100 + 0x1c) == -1)
                fn_80008264(8, 0);
            else
                fn_80008264(4, 0);
        }
    }
    return 0;
}

int fn_80008D30(void)
{
    extern int fn_800092BC(int channel, int active);
    extern int fn_801E5044(int channel, const char *name, void (*callback)(int channel, int result));
    extern int fn_801E40A4(int channel, void (*callback)(int channel, int result));
    extern int fn_801E1658(int channel);
    extern void fn_80008264(int state, int substate);
    extern void fn_800090C0(int channel, int result);
    extern char lbl_801F6E38[];
    typedef struct SaveCardOperationState {
        signed char state, substate;
        unsigned char pad02[0x1a];
        int entries[2];
        unsigned char pad24[0x10];
        int channel;
    } SaveCardOperationState;
    int result;

    fn_800092BC(*(int *)(lbl_80338100 + 0x34), 0);
    switch (lbl_80338100[1]) {
    case 0:
        if ((unsigned char)lbl_80338100[0] == 12)
            fn_801E5044(*(int *)(lbl_80338100 + 0x34), lbl_801F6E38, 0);
        else
            fn_801E40A4(*(int *)(lbl_80338100 + 0x34), 0);
        lbl_80338100[1]++;
        break;
    case 1:
        result = fn_801E1658(*(int *)(lbl_80338100 + 0x34));
        if (result == 0) {
            int next = 0;
            ((SaveCardOperationState *)lbl_80338100)->entries[((SaveCardOperationState *)lbl_80338100)->channel] = result;
            if (*(int *)(lbl_80338100 + 0x34) != 0)
                next = 2;
            fn_80008264(next, 0);
        } else {
            fn_800090C0(*(int *)(lbl_80338100 + 0x34), result);
        }
        break;
    }
    return 0;
}

int fn_80008E1C(void)
{
    extern void func_801BEEA0(void *address, unsigned int size);
    extern unsigned int fn_80009080(unsigned int *data, int size);
    extern int func_801B7E38(const char *, ...);
    extern char lbl_801F6E48[];
    typedef struct SaveCardChecksumBlock {
        unsigned int checksum;
        unsigned int payload[255];
    } SaveCardChecksumBlock;
    unsigned char *buffer;
    SaveCardChecksumBlock *primary, *backup;
    unsigned int checksum;

    func_801BEEA0(*(void **)(lbl_80338100 + 0x58), 0x8000);
    buffer = *(unsigned char **)(lbl_80338100 + 0x58);
    primary = (SaveCardChecksumBlock *)(buffer + 0x2400);
    checksum = primary->checksum;
    primary->checksum = 0;
    if (fn_80009080((unsigned int *)primary, 0x400) == checksum) {
        primary->checksum = checksum;
        return 1;
    }
    backup = (SaveCardChecksumBlock *)(buffer + 0x5000);
    checksum = backup->checksum;
    backup->checksum = 0;
    if (fn_80009080((unsigned int *)backup, 0x400) == checksum) {
        backup->checksum = checksum;
        *primary = *backup;
        func_801B7E38(lbl_801F6E48);
        return 1;
    }
    return 0;
}

int fn_80008F38(int slot)
{
    extern unsigned int fn_80009080(unsigned int *data, int size);
    extern int func_801B7E38(const char *format, ...);
    extern char lbl_801F6E60[];
    typedef struct SaveBlock { unsigned int words[256]; } SaveBlock;
    signed char *base = *(signed char **)(lbl_80338100 + 0x58);
    int offset = slot << 10;
    unsigned int checksum = *(unsigned int *)(base + offset + 0x2808);
    *(unsigned int *)(base + offset + 0x2808) = 0;
    if (fn_80009080((unsigned int *)(base + (offset + 0x2800)), 0x400) == checksum) {
        *(unsigned int *)(base + offset + 0x2808) = checksum;
        return 1;
    }
    checksum = *(unsigned int *)(base + offset + 0x5408);
    *(unsigned int *)(base + offset + 0x5408) = 0;
    if (fn_80009080((unsigned int *)(base + (offset + 0x5400)), 0x400) == checksum) {
        *(unsigned int *)(base + offset + 0x5408) = checksum;
        *(SaveBlock *)(base + (offset + 0x2800)) = *(SaveBlock *)(base + (offset + 0x5400));
        func_801B7E38(lbl_801F6E60, slot);
        return 1;
    }
    return 0;
}

int fn_80009050(void)
{
    int *status = *(int **)(lbl_80338100 + 0x60);
    if (status[0x30 / 4] == -1 || status[0x38 / 4] == -1)
        return 0;
    return 1;
}

unsigned int fn_80009080(unsigned int *data, int size)
{
    unsigned int checksum = 0x20030528;
    int i;
    for (i = 0; i < size / 4; i++) {
        checksum ^= *data++;
    }
    return checksum;
}

void fn_800090C0(int channel, int result)
{
    extern void fn_80008264(int state, int substate);
    switch (result) {
    case 0:
    case -1: break;
    case -4: break;
    case -7: break;
    case -12: break;
    case -14: break;
    case -2: fn_80008264(10, 0); break;
    case -3: fn_80008264(9, 0); break;
    case -5: fn_80008264(11, 0); break;
    case -6: fn_80008264(6, 0); break;
    case -8:
    case -9: fn_80008264(5, 0); break;
    case -13: fn_80008264(6, 0); break;
    case -10:
    case -11:
    case -50: fn_80008264(7, 0); break;
    case -128: fn_80008264(11, 0); break;
    }
}

void fn_80009194(void)
{
    extern signed char lbl_80261D0C[];
    extern void memset_like(void *, int, int, ...);
    extern void fn_801E1450(void);

    lbl_80338100 = lbl_80261D0C;
    memset_like(lbl_80338100, 0, 0x6c);
    fn_801E1450();
}

int fn_800091D4(void)
{
    extern int fn_801E2F5C(int channel, int *memory_size, int *sector_size);
    int result;
    signed char *state;

    result = fn_801E2F5C(0, (int *)(lbl_80338100 + 0x24),
                         (int *)(lbl_80338100 + 0x2c));
    switch (result) {
    default:
        state = lbl_80338100;
        *(int *)(state + 0x1c) = 0;
        break;
    case -3:
        state = lbl_80338100;
        *(int *)(state + 0x1c) = -2;
        break;
    case 0:
        state = lbl_80338100;
        if (*(int *)(state + 0x2c) != 0x2000) {
            *(int *)(state + 0x14) = -2;
            goto done0;
        }
        break;
    }
    *(int *)(state + 0x14) = result;
done0:

    result = fn_801E2F5C(1, (int *)(lbl_80338100 + 0x28),
                         (int *)(lbl_80338100 + 0x30));
    switch (result) {
    default:
        state = lbl_80338100;
        *(int *)(state + 0x20) = 0;
        break;
    case -3:
        state = lbl_80338100;
        *(int *)(state + 0x20) = -2;
        break;
    case 0:
        state = lbl_80338100;
        if (*(int *)(state + 0x30) != 0x2000) {
            *(int *)(state + 0x18) = -2;
            goto done1;
        }
        break;
    }
    *(int *)(state + 0x18) = result;
done1:
    return 0;
}

int fn_800092BC(int channel, int active)
{
    extern void fn_80009384(int message);

    fn_80009384(5);
    if (active == 1) {
        if (++*(int *)(lbl_80338100 + 0x10) <= 29)
            return 1;
    }
    return 0;
}

void *fn_80009314(int id, float x, float y, int layer)
{
    extern void *fn_800C5228(int, int, float *, int);
    float position[3];
    void *effect;

    position[0] = x;
    position[1] = y;
    position[2] = 0.0f;
    effect = fn_800C5228(id, 0, position, layer);
    if (effect && x != 256.0f)
        *(unsigned int *)((unsigned char *)effect + 0xd0) |= 0x20;
    return effect;
}

typedef struct SaveMessage {
    short x, y;
    int id;
    unsigned int flags;
    short dx, dy;
} SaveMessage;

extern SaveMessage lbl_8020E4D8[];

extern unsigned char *lbl_803381B0;

extern void *fn_80009314(int id, float x, float y, int layer);

void fn_80009384(int message)
{
    signed char offsets[4] = {0, -1, -2, -1};
    void *effect;
    *(short *)(lbl_80338100 + 0xe) = 1;
    effect = fn_80009314(lbl_8020E4D8[message].id,
        lbl_8020E4D8[message].x, lbl_8020E4D8[message].y, 11);
    if (lbl_8020E4D8[message].flags & 0x10) {
        *(float *)((unsigned char *)effect + 0xb0) = 128.0f;
        *(float *)((unsigned char *)effect + 0xac) = 128.0f;
        *(float *)((unsigned char *)effect + 0xa8) = 128.0f;
    }
    if (lbl_8020E4D8[message].flags & 1) {
        float x = lbl_8020E4D8[message].x + lbl_8020E4D8[message].dx;
        float y = lbl_8020E4D8[message].y + lbl_8020E4D8[message].dy;
        int id = 0x352;
        if (*(int *)(lbl_80338100 + 0x34) == 0)
            id = 0x351;
        fn_80009314(id, x, y, 11);
    }
    if (lbl_8020E4D8[message].flags & 0x100) {
        fn_80009314(0x36d, 250.0f,
            (lbl_8020E4D8[message].y + 26) +
            offsets[*(unsigned int *)(lbl_803381B0 + 0xb4) & 3], 11);
    }
    if (lbl_8020E4D8[message].flags & 0x200) {
        fn_80009314(0x36d, 250.0f,
            (lbl_8020E4D8[message].y + 52) +
            offsets[*(unsigned int *)(lbl_803381B0 + 0xb4) & 3], 11);
    }
    if (lbl_8020E4D8[message].flags & 0x400) {
        fn_80009314(0x36d, 250.0f,
            (lbl_8020E4D8[message].y + 158) +
            offsets[*(unsigned int *)(lbl_803381B0 + 0xb4) & 3], 11);
    }
    if (lbl_8020E4D8[message].flags & 4) {
        float x = lbl_8020E4D8[message].x + lbl_8020E4D8[message].dx;
        float y = lbl_8020E4D8[message].y + lbl_8020E4D8[message].dy;
        fn_80009314(*(int *)(lbl_80338100 + 0x68) + 0x363, x, y, 11);
    }
    if (lbl_8020E4D8[message].flags & 8) {
        float x = lbl_8020E4D8[message].x + lbl_8020E4D8[message].dx;
        float y = lbl_8020E4D8[message].y + lbl_8020E4D8[message].dy;
        fn_80009314(*(int *)(lbl_80338100 + 0x68) + 0x363, x, y, 11);
    }
}

int fn_80009728(int mode)
{
    extern void fn_80009384(int message);
    extern int fn_80129D10(int channel, int sound);
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E960[];
    int maximum = 0;

    switch (mode) {
    case 0:
        maximum = 1;
        if (lbl_80338100[3] == 0) {
            fn_80009384(11);
            fn_80009384(14);
        } else {
            fn_80009384(12);
            fn_80009384(13);
        }
        break;
    case 1:
    case 5:
        maximum = 1;
        if (lbl_80338100[3] == 0) {
            fn_80009384(11);
            fn_80009384(16);
        } else {
            fn_80009384(12);
            fn_80009384(15);
        }
        break;
    case 2:
        maximum = 2;
        if (lbl_80338100[3] == 0) {
            fn_80009384(23);
            fn_80009384(14);
            fn_80009384(20);
        } else if (lbl_80338100[3] == 1) {
            fn_80009384(24);
            fn_80009384(13);
            fn_80009384(20);
        } else {
            fn_80009384(24);
            fn_80009384(14);
            fn_80009384(19);
        }
        break;
    case 3:
        maximum = 2;
        if (lbl_80338100[3] == 0) {
            fn_80009384(21);
            fn_80009384(14);
            fn_80009384(18);
        } else if (lbl_80338100[3] == 1) {
            fn_80009384(22);
            fn_80009384(13);
            fn_80009384(18);
        } else {
            fn_80009384(22);
            fn_80009384(14);
            fn_80009384(17);
        }
        break;
    case 4:
        maximum = 1;
        if (lbl_80338100[3] == 0) {
            fn_80009384(28);
            fn_80009384(31);
        } else {
            fn_80009384(29);
            fn_80009384(30);
        }
        break;
    }

    if (lbl_8026E940[6] & 0x100) {
        int result;
        fn_80129D10(1, 2);
        result = lbl_80338100[3];
        lbl_80338100[3] = 0;
        return result;
    } else if (lbl_8026E940[6] & 0x200) {
        if (mode == 1) {
            fn_80129D10(1, 4);
            lbl_80338100[3] = 0;
            return 1;
        }
    } else if ((lbl_8026E940[8] & 0x80008) && mode != 4) {
        if (lbl_80338100[3] != 0) {
            fn_80129D10(1, 0);
            lbl_80338100[3]--;
        }
    } else if ((lbl_8026E960[0] & 0x40004) && mode != 4) {
        if (lbl_80338100[3] != maximum) {
            fn_80129D10(1, 0);
            lbl_80338100[3]++;
        }
    } else if ((lbl_8026E960[0] & 0x20002) && mode == 4) {
        if (lbl_80338100[3] != maximum) {
            fn_80129D10(1, 0);
            lbl_80338100[3]++;
        }
    } else if ((lbl_8026E960[0] & 0x10001) && mode == 4) {
        if (lbl_80338100[3] != 0) {
            fn_80129D10(1, 0);
            lbl_80338100[3]--;
        }
    }
    return -1;
}

extern void *fn_80009314(int id, float x, float y, int layer);

void fn_80009A7C(void)
{
    fn_80009314(0x3F4, 100.0f, 200.0f, 11);
}
