#include "include_asm.h"

extern void *fn_80125A48(unsigned int handle);

int fn_8012426C(unsigned int handle)
{
    short *stream = fn_80125A48(handle);
    if (!stream)
        return -1;
    return *stream;
}

int fn_801242A0(unsigned int handle)
{
    unsigned char *stream = fn_80125A48(handle);
    if (!stream)
        return -1;
    if ((*(unsigned int *)(stream + 0x20) & 0xE) |
        (*(unsigned short *)stream & 0x100))
        return 1;
    return 0;
}

int fn_801242F0(int handle)
{
    if (fn_80125A48(handle) == 0) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM(fn_80124320)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124320.s"
}

INCLUDE_ASM(fn_80124354)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124354.s"
}

extern int fn_80124934(void* state);

void fn_80124408(void* state)
{
    if (((unsigned char*)state)[9] == 0) {
        fn_80124934(state);
    }
}

INCLUDE_ASM(fn_80124434)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124434.s"
}

INCLUDE_ASM(fn_801244B0)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801244B0.s"
}

INCLUDE_ASM(fn_8012453C)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_8012453C.s"
}

INCLUDE_ASM(fn_801245A4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801245A4.s"
}

INCLUDE_ASM(fn_80124604)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124604.s"
}

INCLUDE_ASM(fn_8012468C)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_8012468C.s"
}

typedef struct StreamPrepareState {
    unsigned short flags;
    unsigned char pad02[7];
    unsigned char state;
    unsigned char pad0A[0x16];
    unsigned int requests;
} StreamPrepareState;

void fn_80124768(StreamPrepareState* stream)
{
    stream->state = 1;
    stream->requests &= ~1U;
    stream->flags |= 4;
}

INCLUDE_ASM(fn_8012478C)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_8012478C.s"
}

void fn_801247F4(void *state)
{
    unsigned char *bytes = state;
    bytes[0x0B] |= 1;
    *(unsigned short *)(bytes + 0x46) = *(unsigned short *)(bytes + 0x42) << 8;
}

INCLUDE_ASM(fn_80124810)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124810.s"
}

INCLUDE_ASM(fn_80124870)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124870.s"
}

void fn_801248F8(void *state, int step, int target)
{
    unsigned char *bytes = state;
    int value = *(short *)(bytes + 0x46) + step;
    if (step > 0) {
        if (value > target)
            value = target;
    } else {
        if (value < target)
            value = target;
    }
    *(short *)(bytes + 0x46) = value;
    bytes[0x0B] |= 1;
}

extern unsigned short lbl_802D95E0[];
extern void fn_80124974(void *state);

int fn_80124934(void *state)
{
    if (lbl_802D95E0[0] & 0x20) {
        fn_80124974(state);
        return 1;
    }
    return 0;
}

extern int fn_801CBB00(void *, void (*)(void *, void *));
extern void fn_801249BC(void *state);

void fn_80124974(void *state)
{
    unsigned char *bytes = state;
    if (bytes[0x96] != 0) {
        fn_801CBB00(bytes + 0xD0, 0);
    }
    fn_801249BC(state);
}

extern void fn_8012587C(void *state);

void fn_801249BC(void *state)
{
    StreamPrepareState *stream = state;
    fn_8012587C(state);
    stream->state = 4;
    stream->flags &= ~0x10;
}

void fn_801249FC(void *state)
{
    unsigned char *bytes = state;
    if (bytes[0x24] != 0) {
        return;
    }
    if (bytes[0x96] != 0) {
        return;
    }
    if (bytes[0x98] != 0) {
        return;
    }
    *(unsigned short *)state &= 0x7FFF;
}

INCLUDE_ASM(fn_80124A30)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124A30.s"
}

INCLUDE_ASM(fn_80124B18)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124B18.s"
}

INCLUDE_ASM(fn_80124C60)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124C60.s"
}

INCLUDE_ASM(fn_80124CEC)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124CEC.s"
}

INCLUDE_ASM(fn_80124DD8)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124DD8.s"
}

INCLUDE_ASM(fn_80124E84)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124E84.s"
}

INCLUDE_ASM(fn_80124FA0)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80124FA0.s"
}

INCLUDE_ASM(fn_801250C4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801250C4.s"
}

INCLUDE_ASM(fn_80125158)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125158.s"
}

INCLUDE_ASM(fn_80125254)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125254.s"
}

void fn_801252E4(void *state)
{
    unsigned char *bytes = state;
    unsigned int offset = 0x1FFFF;
    *(unsigned int *)(bytes + 0xAC) = *(unsigned int *)(bytes + 0xA4);
    *(unsigned int *)(bytes + 0xB0) = *(unsigned int *)(bytes + 0xA8);
    if (*(unsigned int *)(bytes + 0x1C) & 1)
        offset = 0xFFFF;
    *(unsigned int *)(bytes + 0xB4) = *(unsigned int *)(bytes + 0x74) + offset;
    *(unsigned int *)(bytes + 0xB8) = *(unsigned int *)(bytes + 0x78) + offset;
}

INCLUDE_ASM(fn_8012532C)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_8012532C.s"
}

INCLUDE_ASM(fn_80125390)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125390.s"
}

INCLUDE_ASM(fn_80125648)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125648.s"
}

INCLUDE_ASM(fn_80125724)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125724.s"
}

INCLUDE_ASM(fn_8012587C)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_8012587C.s"
}

INCLUDE_ASM(fn_80125904)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125904.s"
}

INCLUDE_ASM(fn_80125978)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125978.s"
}

INCLUDE_ASM(fn_80125A48)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125A48.s"
}

typedef struct StreamCleanupEntry {
    unsigned short flags;
    unsigned char pad02[7];
    unsigned char state;
    unsigned char pad0A[0x142];
} StreamCleanupEntry;

extern StreamCleanupEntry lbl_802EACE4[4];

void fn_80125A00(void)
{
    unsigned int i;
    for (i = 0; i < 4; ++i) {
        StreamCleanupEntry *stream = &lbl_802EACE4[i];
        unsigned char *p = (unsigned char *)stream;
        unsigned int count;
        for (count = 0; count < sizeof(*stream); ++count)
            *p++ = 0;
        *(unsigned short *)((unsigned char *)stream + 2) = i;
    }
}


void fn_80125A98(void) {
    StreamCleanupEntry *stream = lbl_802EACE4;
    int i;
    for (i = 0; i < 4; ++i, ++stream) {
        if (stream->flags != 0 && stream->state == 5)
            stream->flags = 0;
    }
}

INCLUDE_ASM(fn_80125AD4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125AD4.s"
}

extern int fn_8012272C(void);

void fn_80125B94(void *state)
{
    unsigned char *bytes = state;
    bytes[0x41] = fn_8012272C() == 2 ? bytes[0x40] : 0x7F;
}

INCLUDE_ASM(fn_80125BD4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125BD4.s"
}

INCLUDE_ASM(fn_80125CD0)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125CD0.s"
}

INCLUDE_ASM(fn_80125D74)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125D74.s"
}

typedef struct SoundControl {
    unsigned char unknown[0x5C];
    unsigned int allocation_size;
    unsigned char rest[0xA4 - 0x60];
} SoundControl;

extern SoundControl lbl_802D95C0;

extern void fn_80124154(int mask);

void fn_80125E6C(void)
{
    struct ControlFlags {
        unsigned char pad[0x24];
        unsigned short flags;
    };
    struct ControlFlags *control = (struct ControlFlags *)&lbl_802D95C0;
    control->flags |= 0x10;
    fn_80124154(3);
}

extern void fn_80124130(int mask);
extern void fn_80122A08(int mask);

void fn_80125EA4(void)
{
    struct ControlFlags {
        unsigned char pad[0x24];
        unsigned short flags;
    };
    struct ControlFlags *control = (struct ControlFlags *)&lbl_802D95C0;
    control->flags |= 0x20;
    fn_80124130(3);
    fn_80122A08(3);
}

INCLUDE_ASM(fn_80125EE4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125EE4.s"
}

INCLUDE_ASM(fn_80125F40)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125F40.s"
}

extern int lbl_8023B870[];

int fn_80125F9C(int index)
{
    return lbl_8023B870[index];
}

INCLUDE_ASM(fn_80125FB0)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80125FB0.s"
}

INCLUDE_ASM(fn_80126028)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126028.s"
}

INCLUDE_ASM(fn_8012608C)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_8012608C.s"
}

INCLUDE_ASM(fn_80126138)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126138.s"
}

INCLUDE_ASM(fn_801261E4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801261E4.s"
}

INCLUDE_ASM(fn_80126248)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126248.s"
}

INCLUDE_ASM(fn_801262CC)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801262CC.s"
}

INCLUDE_ASM(fn_80126350)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126350.s"
}

INCLUDE_ASM(fn_801263E4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801263E4.s"
}

typedef struct SoundLookupEntry {
    unsigned short flags;
    unsigned short unknown02;
    unsigned int handle;
    unsigned char unknown08[2];
    unsigned char type;
    unsigned char unknown0B[0x15];
} SoundLookupEntry;

extern SoundLookupEntry lbl_802DB7B4[64];

void *fn_8012658C(unsigned int handle)
{
    SoundLookupEntry *entry = lbl_802DB7B4;
    int i;
    for (i = 0; i < 64; ++i, ++entry) {
        if (entry->flags != 0 && entry->type == 1 && entry->handle == handle)
            return entry;
    }
    return 0;
}

INCLUDE_ASM(fn_801265D4)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801265D4.s"
}

INCLUDE_ASM(fn_80126628)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126628.s"
}

INCLUDE_ASM(fn_80126698)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126698.s"
}

INCLUDE_ASM(fn_80126740)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126740.s"
}

INCLUDE_ASM(fn_801267AC)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801267AC.s"
}

INCLUDE_ASM(fn_801268AC)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801268AC.s"
}

INCLUDE_ASM(fn_80126908)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126908.s"
}

INCLUDE_ASM(fn_8012695C)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_8012695C.s"
}


typedef struct SoundSupportBank {
    unsigned int word0;
    unsigned char *entries;
    void *data;
    unsigned int wordC;
} SoundSupportBank;

extern SoundSupportBank lbl_802DE2B4[4];

void fn_80126A00(int bank, unsigned char *header)
{
    SoundSupportBank *dest = &lbl_802DE2B4[bank];
    dest->word0 = *(unsigned int *)header;
    dest->data = header + *(unsigned int *)(header + 4);
    dest->entries = header + *(unsigned int *)(header + 8);
}

typedef struct SoundLinkBank {
    unsigned int word0;
    unsigned char *entries;
    void *data;
    unsigned char unknown[0x14];
} SoundLinkBank;
extern SoundLinkBank lbl_802DDEB4[];

void fn_801269BC(int bank, void *buffer)
{
    unsigned char *header = buffer;
    unsigned int *offset = buffer;
    SoundLinkBank *dest = &lbl_802DDEB4[bank];
    dest->word0 = *offset++;
    dest->data = header + *offset++;
    dest->entries = header + *offset++;
    *(unsigned char **)dest->unknown = header + *offset;
}


SoundLinkBank *fn_80126A34(unsigned int bank, unsigned int index)
{
    unsigned char *entry;
    unsigned int link;
    for (;;) {
        entry = lbl_802DDEB4[bank].entries;
        entry += index * 24;
        link = *(unsigned short *)(entry + 14);
        if (link == 0)
            return &lbl_802DDEB4[bank];
        bank = link >> 12;
        index = link & 0xFFF;
    }
}

extern unsigned char lbl_802DDEB8[];

unsigned char *fn_80126A70(unsigned int bank, unsigned int index)
{
    unsigned char *entry;
    for (;;) {
        entry = *(unsigned char **)(lbl_802DDEB8 + bank * 32);
        entry += index * 24;
        index = *(unsigned short *)(entry + 14);
        if (index == 0)
            return entry;
        bank = index >> 12;
        index &= 0xFFF;
    }
}



unsigned char *fn_80126AA0(int bank, int entry)
{
    return lbl_802DE2B4[bank].entries + entry * 16;
}

INCLUDE_ASM(fn_80126AC0)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126AC0.s"
}

INCLUDE_ASM(fn_80126B14)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126B14.s"
}
