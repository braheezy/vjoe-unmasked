#include "include_asm.h"

INCLUDE_ASM(fn_801298D8)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_801298D8.s"
}

INCLUDE_ASM(fn_80129984)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129984.s"
}

extern unsigned short lbl_802D9608[];

extern void fn_80129C20(void);

extern int fn_8011FD58(int bus, int effect);

void fn_80129B5C(void)
{
    lbl_802D9608[0] = 0;
    fn_80129C20();
    fn_8011FD58(1, 0);
}

INCLUDE_ASM(fn_80129B94)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129B94.s"
}

typedef struct AuxEffectState {
    unsigned short flags;
    short bus;
    short effect;
    unsigned short pad;
    unsigned int allocation_size;
    unsigned char work[0x6A8 - 12];
} AuxEffectState;

extern AuxEffectState lbl_802D9664[2];

void fn_80129C20(void)
{
    unsigned char *state = (unsigned char *)&lbl_802D9664[0];
    *(int *)(state + 0x42c) = 0;
    *(int *)(state + 0x418) = 200;
    *(int *)(state + 0x41c) = 192;
    *(int *)(state + 0x420) = 10;
    *(int *)(state + 0x424) = 63;
    *(int *)(state + 0x428) = 61;
    *(int *)(state + 0x430) = 70;
    *(int *)(state + 0x434) = 71;
    *(int *)(state + 0x438) = 0;
    fn_8011FD58(0, 4);
}

extern unsigned char lbl_802D9D0C[];

void fn_80129C9C(void)
{
    unsigned char *state = lbl_802D9D0C;
    state[0x328] = 0;
    *(float *)(state + 0x33c) = 0.0f;
    *(float *)(state + 0x334) = 5.125f;
    *(float *)(state + 0x32c) = 0.5f;
    *(float *)(state + 0x338) = 0.125f;
    *(float *)(state + 0x330) = 0.75f;
    fn_8011FD58(1, 2);
}

INCLUDE_ASM(fn_80129D10)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129D10.s"
}

extern unsigned char *lbl_803381B0;

typedef struct StageAudioControl {
    unsigned char padding[0x46];
    unsigned short control;
    unsigned short flags;
} StageAudioControl;

extern StageAudioControl lbl_802D95C0;

extern int fn_8012032C(int bus, unsigned int sound, unsigned char *output);

int fn_80129DC8(int bus, unsigned int sound)
{
    StageAudioControl *audio = &lbl_802D95C0;
    int result;
    if (!(*(unsigned int *)(lbl_803381B0 + 0x574) & 0x08000000)) {
        audio->control = 1;
        audio->flags = 0x400;
        result = fn_8012032C(bus, sound, 0);
    } else {
        result = 0;
    }
    return result;
}
