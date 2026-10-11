#include "include_asm.h"

typedef struct AuxEffectState {
    unsigned short flags;
    short bus;
    short effect;
    unsigned short pad;
    unsigned int allocation_size;
    unsigned char work[0x6A8 - 12];
} AuxEffectState;

typedef struct SoundControl {
    unsigned char unknown[0x5C];
    unsigned int allocation_size;
    unsigned char rest[0xA4 - 0x60];
} SoundControl;

extern AuxEffectState lbl_802D9664[2];

extern SoundControl lbl_802D95C0;

/* Only +0/+4 are pointers ("AUX A -> ", "AUX B -> "). The recorded
 * 0x18-byte .sdata symbol also spans four non-pointer words at +8..+20:
 * 0x00131307, 0, 0x00060503, 0x09050000. */
extern char *lbl_80337830[2];

extern char *lbl_8023B804[8];

extern char lbl_80205220[];

extern char lbl_80205244[];

extern char lbl_80205248[];

extern void debug_printf(const char *, ...);

extern void fn_8011FED4(AuxEffectState *);

extern void fn_8011FF98(AuxEffectState *);

extern int fn_8012005C(AuxEffectState *, int);

extern int fn_801201AC(AuxEffectState *, int);

extern void fn_8012024C(AuxEffectState *, int);

void fn_8011FD08(void) {
    /* The split BSS labels are interior aliases of these two 0x6A8-byte
     * records; the second starts at lbl_802D9D0C (base + 0x6A8). */
    unsigned int i;

    for (i = 0; i < 2; ++i) {
        AuxEffectState *state = &lbl_802D9664[i];
        unsigned char *bytes = (unsigned char *)state;
        unsigned int count = sizeof(*state);

        do {
            *bytes++ = 0;
        } while (--count);
        state->bus = i;
        state->effect = 0;
    }
}


int fn_8011FD58(int bus, int effect) {
    AuxEffectState *state = &lbl_802D9664[bus];
    SoundControl *control = &lbl_802D95C0;
    int result;
    if (effect == 0) {
        fn_8011FED4(state);
    } else if (effect == 6) {
        fn_8011FF98(state);
    } else {
        control->allocation_size = 0;
        if (state->flags & 1) {
            if (effect == state->effect) {
                result = fn_801201AC(state, effect);
            } else {
                result = fn_8012005C(state, effect);
                fn_8012024C(state, state->effect);
            }
        } else {
            result = fn_8012005C(state, effect);
        }
        if (result == 1) {
            debug_printf(lbl_80205220, effect);
            state->flags = 0;
            state->allocation_size = control->allocation_size;
            state->effect = 7;
            return 1;
        }
        state->flags = 1;
        state->effect = effect;
        state->allocation_size = effect == 3 ? 0x1680 : control->allocation_size;
        debug_printf(lbl_80205244, lbl_80337830[state->bus]);
        debug_printf(lbl_80205244, lbl_8023B804[state->effect]);
        debug_printf(lbl_80205248, state->allocation_size, state->allocation_size);
    }
    return 0;
}

extern char lbl_80205258[];

extern void fn_801D3F18(void (*callback)(void *, void *), void *context);

extern void fn_801D3F24(void (*callback)(void *, void *), void *context);

void fn_8011FED4(AuxEffectState *state)
{
    if (state->flags & 3) {
        if (state->bus == 0) {
            fn_801D3F18(0, 0);
        } else {
            fn_801D3F24(0, 0);
        }
        if (state->flags & 1) {
            fn_8012024C(state, state->effect);
        }
    }
    state->flags = 0;
    state->effect = 0;
    debug_printf(lbl_80205244, lbl_80337830[state->bus]);
    debug_printf(lbl_80205258, lbl_8023B804[state->effect]);
}

extern void fn_801202D4(void *buffers, void *context);
extern void fn_801D3F18(void (*callback)(void *, void *), void *context);
extern void fn_801D3F24(void (*callback)(void *, void *), void *context);
extern void fn_8012024C(AuxEffectState *state, int effect);
extern char *lbl_80337830[2];
extern char *lbl_8023B804[];
extern char lbl_80205244[];
extern char lbl_80205258[];

void fn_8011FF98(AuxEffectState *state)
{
    if (state->flags & 1) {
        if (state->bus == 0) {
            fn_801D3F18(fn_801202D4, 0);
        } else {
            fn_801D3F24(fn_801202D4, 0);
        }
        fn_8012024C(state, state->effect);
        state->flags = 2;
        state->effect = 6;
    }
    debug_printf(lbl_80205244, lbl_80337830[state->bus]);
    debug_printf(lbl_80205258, lbl_8023B804[state->effect]);
}
