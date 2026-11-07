#include "include_asm.h"

int fn_80129E1C(void *actor, int sound, int mode)
{
    typedef struct { float x, y, z; } Vec;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802D95C0[];
    extern const float lbl_802064F0[], lbl_802064F4[], lbl_802064F8[], lbl_802064FC[];
    extern void fn_801C8A50(float *, float *, float *);
    extern float func_801B5900(float);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern int fn_8012032C(int, unsigned int, unsigned char *);
    unsigned char *a = actor;
    unsigned char *control = lbl_802D95C0;
    Vec position;
    float x, y, z, distance;
    unsigned int attenuation;
    int volume;

    *(unsigned short *)(control + 0x48) = 0;
    if (*(unsigned int *)(lbl_803381B0 + 0x574) & 0x08000000) return 0;
    if (a[0x795] & 0x80) return 0;
    if ((*(unsigned int *)(a + 0x8c) & 3) != 3) return 0;
    if (!(mode & 4) && (*(unsigned int *)(a + 0x8c) & 0x80)) return 0;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)) {
        control[0x3f] = 0;
        *(unsigned short *)(control + 0x48) |= 0x20;
    }
    if (!(*(unsigned int *)(a + 0x174) & 0x80)) {
        control[0x40] = 0;
        *(unsigned short *)(control + 0x48) |= 0x40;
    }
    if (!(mode & 1)) {
        if (*(int *)(a + 0x250) == 0) {
            position = *(Vec *)(a + 0x19c);
        } else {
            fn_801C8A50(*(float **)(a + 0x254), (float *)(a + 0x60), (float *)&position);
        }
        x = *(float *)(lbl_803381B0 + 0x19e8) - position.x;
        y = *(float *)(lbl_803381B0 + 0x19ec) - position.y;
        z = *(float *)(lbl_803381B0 + 0x19f0) - position.z;
        distance = func_801B5900(__builtin_fabsf(x*x + y*y + z*z));
        if (distance >= lbl_802064F0[0]) {
            distance = (distance - lbl_802064F0[0]) / lbl_802064F4[0];
            attenuation = (unsigned char)distance;
            attenuation *= 10;
            if (attenuation > 128) return 0;
            volume = fn_80126AC0((unsigned short)*(signed char *)(a + 0x795), sound);
            control[0x3d] = 128 - attenuation;
            if (volume > (signed char)control[0x3d]) control[0x3d] = volume;
            *(unsigned short *)(control + 0x48) |= 8;
        }
        if (mode & 2) {
            distance = position.y - *(float *)(lbl_803381B0 + 0x19ec);
            if (distance >= lbl_802064F8[0]) {
                distance = (distance + lbl_802064FC[0]) / lbl_802064F4[0];
                attenuation = (unsigned char)distance;
                attenuation *= 3;
                if (attenuation > 128) return 0;
                volume = fn_80126AC0((unsigned short)*(signed char *)(a + 0x795), sound);
                control[0x3d] = 128 - attenuation;
                if (volume > (signed char)control[0x3d]) control[0x3d] = volume;
                *(unsigned short *)(control + 0x48) |= 8;
            }
        }
    }
    return fn_8012032C((unsigned short)*(signed char *)(a + 0x795), sound, 0);
}

extern int fn_801205AC(int handle, int command, int value);

int fn_8012A094(int handle, short value)
{
    return fn_801205AC(handle, 8, value) == 0;
}

extern int fn_801207B0(unsigned short group, int sound);

int fn_8012A0C4(unsigned short group, int sound) {
    return fn_801207B0(group, sound);
}

void fn_8012A0E4(int channel, int sound)
{
    typedef struct {
        unsigned char pad0[0x574];
        unsigned int flags;
        unsigned char pad578[0xc8c - 0x578];
        unsigned char stage;
        unsigned char padc8d[0x52434 - 0xc8d];
        int handles[2];
        unsigned short sounds[2];
        unsigned short previous[2];
    } StageBgmContext;
    extern unsigned char *lbl_803381B0;
    extern char lbl_80206510[];
    extern char lbl_8030BA80[];
    extern int fn_80123C44(int group, unsigned short sound, char *path);
    extern int fn_80124064(int handle, int command, int value, int duration);
    StageBgmContext *context = (StageBgmContext *)lbl_803381B0;
    int handle;

    if (!(context->flags & 0x10000000) && context->handles[channel] == 0) {
        __builtin_memcpy(lbl_8030BA80, lbl_80206510, 16);
        lbl_8030BA80[10] = context->stage + '0';
        handle = fn_80123C44(0, (unsigned short)sound, lbl_8030BA80);
        fn_80124064(handle, 3, 0, 0);
        ((StageBgmContext *)lbl_803381B0)->handles[channel] = handle;
        ((StageBgmContext *)lbl_803381B0)->previous[channel] = ((StageBgmContext *)lbl_803381B0)->sounds[channel];
        ((StageBgmContext *)lbl_803381B0)->sounds[channel] = sound;
    }
}

extern unsigned char *lbl_803381B0;
extern int fn_80124064(int handle, int command, int value, int duration);

void fn_8012A1C0(int channel)
{
    typedef struct {
        unsigned char padding[0x52434];
        int handles[2];
    } StageAudioHandles;

    fn_80124064(((StageAudioHandles *)lbl_803381B0)->handles[channel], 8, 0, 0);
}

int fn_8012A200(int channel)
{
    extern int fn_801242F0(int handle);
    typedef struct {
        unsigned char padding[0x52434];
        int handles[2];
    } StageAudioHandles;

    if (fn_801242F0(((StageAudioHandles *)lbl_803381B0)->handles[channel]) != 0) {
        return 0;
    } else {
        ((StageAudioHandles *)lbl_803381B0)->handles[channel] = 0;
        return 1;
    }
}

void fn_8012A260(int channel)
{
    extern int fn_801242F0(int handle);
    extern void fn_800E3330(int frames);
    typedef struct {
        unsigned char padding[0x52434];
        int handles[2];
    } StageAudioHandles;

    fn_80124064(((StageAudioHandles *)lbl_803381B0)->handles[channel], 8, 0, 0);
    while (fn_801242F0(((StageAudioHandles *)lbl_803381B0)->handles[channel]) != 0) {
        fn_800E3330(1);
    }
    ((StageAudioHandles *)lbl_803381B0)->handles[channel] = 0;
}

int fn_8012A2E8(int channel, int value, int duration)
{
    typedef struct {
        unsigned char padding[0x52434];
        int handles[2];
    } StageAudioHandles;

    fn_80124064(((StageAudioHandles *)lbl_803381B0)->handles[channel], 4, value, duration);
    return 0;
}

extern unsigned char *lbl_803381B0;
extern int fn_801242A0(unsigned int handle);

int fn_8012A32C(int index)
{
    typedef struct {
        unsigned char padding[0x52434];
        unsigned int handles[4];
    } StageAudioHandleTable;

    return fn_801242A0(((StageAudioHandleTable *)lbl_803381B0)->handles[index]) == 0;
}

void fn_8012A368(int sound)
{
    typedef struct {
        unsigned char pad0[0x160];
        unsigned char character;
        unsigned char pad161[0xc8c - 0x161];
        unsigned char stage;
        unsigned char padc8d[0x52444 - 0xc8d];
        int handle;
    } StageStreamContext;
    extern char lbl_80206520[];
    extern char lbl_8030BA80[];
    extern int fn_80123C44(int group, unsigned short sound, char *path);
    extern int fn_80123FD8(int handle, int flags, int value);
    extern int fn_8012426C(unsigned int handle);
    extern void fn_800E3330(int frames);
    StageStreamContext *context = (StageStreamContext *)lbl_803381B0;
    int handle;
    int status;

    if (context->handle == 0) {
        __builtin_memcpy(lbl_8030BA80, lbl_80206520, 18);
        lbl_8030BA80[9] = context->stage + '0';
        lbl_8030BA80[8] = context->character + '0';
        handle = fn_80123C44(1, (unsigned short)sound, lbl_8030BA80);
        ((StageStreamContext *)lbl_803381B0)->handle = handle;
        fn_80123FD8(handle, 0x800, 2);
        fn_80124064(handle, 1, 0, 0);
    }
    while (((status = fn_8012426C(((StageStreamContext *)lbl_803381B0)->handle)) & 2) == 0 && status != -1) {
        fn_800E3330(1);
    }
    fn_80124064(((StageStreamContext *)lbl_803381B0)->handle, 2, 0, 0);
}

extern unsigned char *lbl_803381B0;
extern int fn_80124064(int handle, int command, int value, int duration);

void fn_8012A478(void)
{
    fn_80124064(*(int *)(lbl_803381B0 + 0x52444), 8, 0, 0);
}

extern int fn_801242F0(int handle);

int fn_8012A4B0(void)
{
    if (fn_801242F0(*(int *)(lbl_803381B0 + 0x52444)) != 0) {
        return 0;
    } else {
        *(int *)(lbl_803381B0 + 0x52444) = 0;
        return 1;
    }
}

int fn_8012A4FC(int channel, int sound)
{
    extern void fn_8012A0E4(int channel, int sound);
    typedef struct {
        unsigned char padding[0x5243c];
        unsigned short sounds[2];
    } StageAudioSoundTable;

    if (((StageAudioSoundTable *)lbl_803381B0)->sounds[channel] != sound) {
        fn_8012A0E4(channel, sound);
        return 1;
    }
    return 0;
}

typedef struct StageAudioContext {
    unsigned char padding[0x5243c];
    unsigned short sounds[2];
} StageAudioContext;

extern void fn_8012A1C0(int channel);

void fn_8012A548(int channel, int sound)
{
    if (((StageAudioContext *)lbl_803381B0)->sounds[channel] != sound) {
        fn_8012A1C0(channel);
    }
}

extern int fn_8012A200(int channel);

int fn_8012A584(int channel, int sound)
{
    if (((StageAudioContext *)lbl_803381B0)->sounds[channel] != sound) {
        return (short)fn_8012A200(channel);
    }
    return 1;
}

void fn_8012A5D0(int channel, float seconds)
{
    unsigned char *context = lbl_803381B0;
    int offset = 20;

    if ((*(unsigned int *)(context + 0xc8c) & 0xffff0000) == 0x05050000) {
        offset = 0;
    }
    *(int *)(context + 0x52504) = (int)(seconds * 60.0f) - offset;
}

extern unsigned char *lbl_803381B0;

void fn_8012A620(void)
{
    *(int *)(lbl_803381B0 + 0x52504) = 0;
    fn_8012A478();
}

extern unsigned char *lbl_803381B0;

int fn_8012A650(void)
{
    return *(int *)(lbl_803381B0 + 0x52504) == 0;
}

void fn_8012A668(void) {
    if (*(int *)(lbl_803381B0 + 0x52504) > 0) {
        --*(int *)(lbl_803381B0 + 0x52504);
    }
}

extern int fn_801206C8(int handle);
extern int fn_80129E1C(void *actor, int sound, int mode);
extern int fn_8012A0C4(unsigned short group, int sound);

void fn_8012A688(int *handle, int sound, void *actor, int mode, int flags)
{
    if (*handle != 0 && fn_801206C8(*handle) != 0) {
        return;
    }
    if ((flags & 0x40) && fn_8012A0C4((unsigned short)*(signed char *)((unsigned char *)actor + 0x795), sound) != 0) {
        return;
    }
    *handle = fn_80129E1C(actor, sound, mode);
}

extern int fn_801206C8(int handle);
extern int fn_8012A0C4(unsigned short group, int sound);
extern int fn_80129D10(int group, int sound);

void fn_8012A710(int *handle, int group, int sound, int unused, int flags)
{
    if (*handle != 0 && fn_801206C8(*handle) != 0) {
        return;
    }
    if ((flags & 0x40) && fn_8012A0C4((unsigned short)group, sound) != 0) {
        return;
    }
    *handle = fn_80129D10((unsigned short)group, sound);
}

extern int fn_801208B0(int handle);

void fn_8012A78C(int *handle)
{
    if (*handle != 0) {
        fn_801208B0(*handle);
        *handle = 0;
    }
}

extern int fn_8012A094(int handle, short value);
extern float fn_8012A898(float *position, int flags);

void fn_8012A7CC(int *handle, void *position, int flags, int volume)
{
    float scale;

    if (*handle == 0) return;
    if (fn_801206C8(*handle) == 0) {
        /* Keep the explicit zero store in r0 under ProDG. */
        register int zero asm("r0") = 0;
        *handle = 0;
        return;
    }
    scale = fn_8012A898(position, flags);
    fn_8012A094(*handle, (short)(scale * volume));
    if ((flags & 0x10) && (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)) {
        fn_8012A094(*handle, 0);
    }
}

extern unsigned char lbl_802C6280[];

extern float fn_800E90EC(void *, void *);

extern float fn_800E90A4(float *, float *);

extern float func_801B5900(float);

float fn_8012A898(float *position, int flags)
{
    unsigned char *base = lbl_802C6280;
    float gain = 0.0f;
    float near_distance = 500.0f;
    float far_distance = 1500.0f;
    float distance;
    if (flags & 0x80) {
        near_distance *= 2.0f;
        far_distance *= 2.0f;
    }
    if (flags & 0x100) {
        near_distance *= 4.0f;
        far_distance *= 4.0f;
    }
    if (flags & 0x20) {
        distance = func_801B5900(fn_800E90EC(base + 0x19c, position));
    } else {
        distance = func_801B5900(fn_800E90A4((float *)(base + 0x19c), position));
    }
    if (distance < near_distance) gain = 1.0f;
    if (distance >= near_distance && distance < far_distance) {
        gain = ((far_distance - near_distance) - (distance - near_distance)) / (far_distance - near_distance);
    }
    if (distance >= far_distance) gain = 0.0f;
    return gain;
}
