#include "include_asm.h"

extern unsigned int lbl_8030BAA0[];
extern unsigned int fn_801D189C(unsigned int *work, unsigned int count);
extern void fn_801D33A4(void);
extern void fn_80122468(void);
extern void fn_80124320(int index, int start);
extern void fn_80125EE4(int mask, int value);

void fn_801298D8(void) {
    fn_801D189C(lbl_8030BAA0, 4);
    fn_801D33A4();
    fn_80122468();
    fn_80124320(0, 0xD00000);
    fn_80124320(1, 0xD10000);
    fn_80124320(2, 0xD20000);
    fn_80124320(3, 0xD30000);
    fn_80125EE4(1, 120);
    fn_80125EE4(2, 120);
    fn_80125EE4(4, 120);
    fn_80125EE4(8, 120);
    fn_80125EE4(16, 120);
    fn_80125EE4(32, 120);
}

void fn_80129984(void)
{
    extern unsigned char *lbl_803381B0;
    extern char lbl_8030BA80[];
    extern char lbl_802064A0[];
    extern char lbl_802064B0[];
    extern char lbl_802064C4[];
    extern char lbl_802064D0[];
    extern void *lbl_802DDEE4[];
    extern unsigned int fn_8000AC3C(void *name, void *destination, int mode);
    extern unsigned int fn_8000AC70(void *name, void *destination, int mode);
    extern void fn_80126A00(int bank, unsigned char *header);
    extern void fn_801269BC(int bank, void *buffer);
    typedef struct {
        unsigned char pad[0x580];
        unsigned char *main_buffer;
        unsigned char *secondary_buffer;
    } StageAudioBuffers;
    unsigned int size;

    __builtin_memcpy(lbl_8030BA80, lbl_802064A0, 16);
    lbl_8030BA80[10] = lbl_803381B0[0xc8c] + '0';
    size = (fn_8000AC3C(lbl_8030BA80, ((StageAudioBuffers *)lbl_803381B0)->main_buffer, 0) + 31) & ~31;
    fn_80126A00(0, ((StageAudioBuffers *)lbl_803381B0)->main_buffer);
    ((StageAudioBuffers *)lbl_803381B0)->main_buffer += size;

    __builtin_memcpy(lbl_8030BA80, lbl_802064B0, 18);
    lbl_8030BA80[9] = lbl_803381B0[0xc8c] + '0';
    lbl_8030BA80[8] = lbl_803381B0[0x160] + '0';
    size = (fn_8000AC3C(lbl_8030BA80, ((StageAudioBuffers *)lbl_803381B0)->main_buffer, 0) + 31) & ~31;
    fn_80126A00(1, ((StageAudioBuffers *)lbl_803381B0)->main_buffer);
    ((StageAudioBuffers *)lbl_803381B0)->main_buffer += size;

    __builtin_memcpy(lbl_8030BA80, lbl_802064C4, 12);
    lbl_8030BA80[6] = lbl_803381B0[0xc8c] + '0';
    lbl_802DDEE4[0] = ((StageAudioBuffers *)lbl_803381B0)->secondary_buffer;
    size = fn_8000AC70(lbl_8030BA80, ((StageAudioBuffers *)lbl_803381B0)->secondary_buffer, 0);
    ((StageAudioBuffers *)lbl_803381B0)->secondary_buffer += size;

    __builtin_memcpy(lbl_8030BA80, lbl_802064D0, 12);
    lbl_8030BA80[6] = lbl_803381B0[0xc8c] + '0';
    size = (fn_8000AC3C(lbl_8030BA80, ((StageAudioBuffers *)lbl_803381B0)->main_buffer, 0) + 31) & ~31;
    fn_801269BC(1, ((StageAudioBuffers *)lbl_803381B0)->main_buffer);
    ((StageAudioBuffers *)lbl_803381B0)->main_buffer += size;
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

extern unsigned char *lbl_803381B0;

extern void fn_80129C9C(void);

void fn_80129B94(void)
{
    unsigned char *context = lbl_803381B0;
    unsigned int stage;
    lbl_802D9608[0] = 0;
    *(short *)(context + 0x5243c) = -1;
    *(short *)(context + 0x52440) = -1;
    *(short *)(context + 0x5243e) = -1;
    *(short *)(context + 0x52442) = -1;
    fn_80129C20();
    stage = *(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000;
    if (stage == 0x05030000 || lbl_803381B0[0xc8c] == 2 || stage == 0x01000000) {
        fn_80129C9C();
    } else {
        fn_8011FD58(1, 0);
    }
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

extern unsigned char *lbl_803381B0;

typedef struct StageAudioControl {
    unsigned char padding[0x46];
    unsigned short control;
    unsigned short flags;
} StageAudioControl;

extern StageAudioControl lbl_802D95C0;

extern int fn_8012032C(int bus, unsigned int sound, unsigned char *output);

extern unsigned char lbl_802C6280[];

int fn_80129D10(int bus, int sound)
{
    StageAudioControl *audio = &lbl_802D95C0;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    audio->flags = 0;
    if (*(unsigned int *)(context + 0x574) & 0x08000000)
        return 0;
    if (bus == 0 && (unsigned int)sound <= 0x81) {
        if (*(unsigned int *)(context + 0xaa4) & 0x40000000)
            sound = (unsigned short)(sound + 200);
        else
            goto reset;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)) {
reset:
        ((unsigned char *)audio)[0x3f] = 0;
        audio->flags |= 0x20;
    }
    if (!(*(unsigned int *)(player + 0x174) & 0x80)) {
        ((unsigned char *)audio)[0x40] = 0;
        audio->flags |= 0x40;
    }
    return fn_8012032C(bus, sound, 0);
}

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
