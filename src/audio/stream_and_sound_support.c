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

extern void fn_801249FC(void *state);

extern void fn_80124974(void *state);

extern void fn_80124A30(void *state);

extern void fn_80124B18(void *state);

void fn_80124434(void *state)
{
    unsigned char *bytes = state;
    if (fn_80124934(state) != 0)
        return;
    if (*(unsigned short *)bytes & 0x8000) {
        if (bytes[0x25] == 1)
            goto stop;
        fn_801249FC(state);
    }
    if (*(unsigned int *)(bytes + 0x20) & 8) {
stop:
        fn_80124974(state);
    } else {
        fn_80124A30(state);
        fn_80124B18(state);
    }
}

extern int fn_80124870(void *state);
extern void fn_80124DD8(void *state);
extern void fn_80125CD0(void *state);

void fn_801244B0(void *state)
{
    unsigned char *bytes = state;
    if (fn_80124934(state) != 0)
        return;
    if (fn_80124870(state) != 0)
        return;
    fn_80124DD8(state);
    if (*(unsigned short *)bytes & 0x8000) {
        if (bytes[0x25] == 1)
            fn_80124974(state);
        else
            fn_80125CD0(state);
    } else {
        fn_80124A30(state);
        fn_80124B18(state);
    }
}

extern int fn_80124870(void *state);
extern void fn_801249BC(void *state);
extern void fn_80124DD8(void *state);

void fn_8012453C(void *state)
{
    unsigned char *bytes = state;
    if (fn_80124934(state) != 0)
        return;
    if (fn_80124870(state) != 0)
        return;
    if (*(unsigned short *)(*(unsigned char **)(bytes + 0xC8) + 0x146) == 0)
        fn_801249BC(state);
    else
        fn_80124DD8(state);
}

extern int fn_801C9628(void *file);
extern void fn_80125978(void *state);

void fn_801245A4(void *state)
{
    unsigned char *bytes = state;
    if (bytes[0x96] == 0 && ((signed char *)bytes)[0x9C] == 0) {
        fn_801C9628(bytes + 0xD0);
        fn_80125978(state);
        bytes[0x0B] = 0;
        bytes[9] = 5;
    }
}

extern void fn_80125904(void *state);

void fn_80124604(void *state)
{
    unsigned char *bytes = state;
    if (fn_80124934(state) != 0)
        return;
    fn_801249FC(state);
    if (!(*(unsigned short *)bytes & 0x8000)) {
        if (bytes[0x25] == 2) {
            fn_80124974(state);
            return;
        }
        bytes[9] = bytes[0xA];
        fn_80125904(state);
        fn_80124DD8(state);
    }
    fn_80124A30(state);
    fn_80124B18(state);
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

extern void fn_80125724(void *state);

void fn_8012478C(void *state)
{
    struct StreamStartState {
        unsigned short flags;
        unsigned char pad02[7];
        unsigned char state;
        unsigned char pad0A[0x16];
        unsigned int requests;
        unsigned char pad24[3];
        unsigned char mode;
        unsigned char pad28[0x68];
        unsigned short counter90;
        unsigned char pad92[2];
        unsigned short counter94;
    };
    struct StreamStartState *stream = state;
    stream->requests &= ~2U;
    stream->counter90 = 0;
    stream->counter94 = 0;
    fn_80125724(state);
    if (stream->mode & 1)
        stream->state = 3;
    else
        stream->state = 2;
    stream->flags |= 0x30;
}

void fn_801247F4(void *state)
{
    unsigned char *bytes = state;
    bytes[0x0B] |= 1;
    *(unsigned short *)(bytes + 0x46) = *(unsigned short *)(bytes + 0x42) << 8;
}

void fn_80124810(void *state, int duration, int target)
{
    unsigned char *bytes = state;
    short difference;
    if (*(unsigned short *)bytes & 0x200)
        *(unsigned short *)bytes &= 0xFDFF;
    *(short *)(bytes + 0x4E) = target << 8;
    difference = (target << 8) - *(unsigned short *)(bytes + 0x46);
    *(short *)(bytes + 0x4C) = difference / duration;
    if (*(short *)(bytes + 0x4C) == 0)
        *(short *)(bytes + 0x4C) = difference > 0 ? 1 : -1;
    *(unsigned short *)bytes |= 0x100;
}

extern void fn_801248F8(void *state, int step, int target);

int fn_80124870(void *state)
{
    struct FadeState {
        unsigned short flags;
        unsigned char pad02[0x44];
        short current;
        unsigned char pad48[4];
        short step1, target1, step2, target2;
    };
    struct FadeState *stream = state;
    int step, target;
    if (stream->flags & 0x200) {
        if (stream->current == stream->target2) {
            stream->flags &= 0xFDFF;
            if (stream->target2 == 0) {
                fn_801249BC(state);
                return 1;
            }
        } else {
            step = stream->step2;
            target = stream->target2;
            goto update;
        }
    } else if (stream->flags & 0x100) {
        if (stream->current == stream->target1) {
            stream->flags &= 0xFEFF;
            if (stream->target1 == 0) {
                fn_801249BC(state);
                return 1;
            }
        } else {
            step = stream->step1;
            target = stream->target1;
update:
            fn_801248F8(state, step, target);
        }
    }
    return 0;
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

extern unsigned int lbl_802D95CC __attribute__((section(".bss")));

void fn_8012532C(void *state)
{
    struct StreamBounds {
        unsigned char pad00[0x27];
        unsigned char flags;
        unsigned char pad28[0x4C];
        unsigned int base0;
        unsigned int base1;
        unsigned char pad7C[0xC];
        unsigned int start_offset;
        unsigned int end_offset;
        unsigned char pad90[0x1C];
        unsigned int start0;
        unsigned int start1;
        unsigned int end0;
        unsigned int end1;
    };
    struct StreamBounds *stream = state;
    unsigned int fallback = lbl_802D95CC * 2 + 2;
    if (stream->flags & 2) {
        stream->start0 = stream->base0 + stream->start_offset;
        stream->start1 = stream->base1 + stream->start_offset;
    } else {
        stream->start1 = stream->start0 = fallback;
    }
    stream->end0 = stream->base0 + stream->end_offset;
    stream->end1 = stream->base1 + stream->end_offset;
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

extern void fn_80125AD4(void *state);
extern void fn_801DAF50(void *voice, unsigned int volume);
extern void fn_801D5E34(void *voice, unsigned short active);

void fn_8012587C(void *state)
{
    unsigned char *bytes = state;
    *(unsigned short *)(bytes + 0x46) = 0;
    fn_80125AD4(state);
    if (*(unsigned short *)(*(unsigned char **)(bytes + 0xC8) + 0x146) != 0) {
        fn_801DAF50(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0x34));
        fn_801D5E34(*(void **)(bytes + 0xC8), 0);
    }
    if (!(*(unsigned int *)(bytes + 0x1C) & 2)) {
        if (*(unsigned short *)(*(unsigned char **)(bytes + 0xCC) + 0x146) != 0) {
            fn_801DAF50(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0x34));
            fn_801D5E34(*(void **)(bytes + 0xCC), 0);
        }
    }
}

extern void fn_80125AD4(void *state);
extern void fn_801DAF50(void *voice, unsigned int volume);
extern void fn_801D5E34(void *voice, unsigned short active);

void fn_80125904(void *state)
{
    unsigned char *bytes = state;
    *(unsigned short *)bytes |= 0x200;
    fn_80125AD4(state);
    fn_801DAF50(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0x34));
    fn_801D5E34(*(void **)(bytes + 0xC8), 1);
    if (!(*(unsigned int *)(bytes + 0x1C) & 2)) {
        fn_801DAF50(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0x34));
        fn_801D5E34(*(void **)(bytes + 0xCC), 1);
    }
}

extern void fn_801DAF30(void *voice);
extern void fn_801D3804(void *voice);

void fn_80125978(void *state)
{
    struct StreamRelease {
        unsigned short flags;
        unsigned char pad02[0x1A];
        unsigned int mode;
        unsigned char pad20[0xA0];
        unsigned short *record0;
        unsigned short *record1;
        void *voice0;
        void *voice1;
    };
    struct StreamRelease *stream = state;
    unsigned short *record;
    if (stream->flags & 0x20)
        fn_801DAF30(stream->voice0);
    fn_801D3804(stream->voice0);
    record = stream->record0;
    stream->voice0 = 0;
    *record = 0;
    if (!(stream->mode & 2)) {
        if (stream->flags & 0x20)
            fn_801DAF30(stream->voice1);
        fn_801D3804(stream->voice1);
        record = stream->record1;
        stream->voice1 = 0;
        *record = 0;
    }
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

void fn_80125EE4(int mask, int value)
{
    short scaled = value << 8;
    unsigned char *control = (unsigned char *)&lbl_802D95C0;
    if (mask & 1)
        *(short *)(control + 0x2E) = scaled;
    if (mask & 2)
        *(short *)(control + 0x30) = scaled;
    if (mask & 4)
        *(short *)(control + 0x32) = scaled;
    if (mask & 8)
        *(short *)(control + 0x34) = scaled;
    if (mask & 0x10)
        *(short *)(control + 0x36) = scaled;
    if (mask & 0x20)
        *(short *)(control + 0x38) = scaled;
}

int fn_80125F40(int channel)
{
    unsigned char *control = (unsigned char *)&lbl_802D95C0;
    int value = 0;
    if (channel == 1)
        value = *(short *)(control + 0x2E);
    if (channel == 2)
        value = *(short *)(control + 0x30);
    if (channel == 4)
        value = *(short *)(control + 0x32);
    if (channel == 8)
        value = *(short *)(control + 0x34);
    if (channel == 16)
        value = *(short *)(control + 0x36);
    if (channel == 32)
        value = *(short *)(control + 0x38);
    return value >> 8;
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


typedef struct SoundVoiceRecord {
    unsigned short flags, index;
    int request_id;
    unsigned char field08, field09, type;
    unsigned char pad0b;
    int field0c;
    int release_mode;
    void *voice;
    unsigned short field18, field1a;
    signed char priority, midi_player, midi_channel, midi_note;
} SoundVoiceRecord;
typedef struct MidiPlayerStorage { unsigned char bytes[0x327c]; } MidiPlayerStorage;
extern MidiPlayerStorage lbl_802DE2F4[];
extern void fn_801238E8(void *, int, int, int);
extern void fn_80121E50(void *, int);

void fn_80126248(SoundVoiceRecord *record) {
    if (record->type == 2) {
        unsigned int player = (int)record->midi_player * 0x327c;
        player += (unsigned int)lbl_802DE2F4;
        fn_801238E8((void *)(player + 0x24), (unsigned char)record->midi_channel | 0x90,
                     (unsigned char)record->midi_note, 0);
        record->flags = 0;
        record->voice = 0;
    } else {
        fn_80121E50(record->voice, record->release_mode);
    }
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

void *fn_801262CC(void *state, int index)
{
    SoundLookupEntry *entry = &lbl_802DB7B4[index];
    unsigned char *bytes = (unsigned char *)entry;
    if (entry->flags != 0)
        return 0;
    entry->handle = *(unsigned int *)((unsigned char *)state + 4);
    if (((unsigned char *)state)[8] & 1)
        bytes[9] = 2;
    else
        bytes[9] = 1;
    entry->type = 3;
    bytes[8] = 0;
    *(unsigned int *)(bytes + 0x14) = *(unsigned int *)(bytes + 0xC) = 0;
    *(short *)(bytes + 0x1A) = *(short *)(bytes + 0x18) = -1;
    bytes[0x1C] = 0x7F;
    entry->flags = 1;
    return entry;
}

void fn_801261E4(void)
{
    unsigned int i;
    for (i = 0; i < 64; ++i) {
        SoundLookupEntry *entry = &lbl_802DB7B4[i];
        unsigned char *p = (unsigned char *)entry;
        unsigned int count;
        for (count = 0; count < sizeof(*entry); ++count)
            *p++ = 0;
        entry->unknown02 = i;
        ((unsigned char *)entry)[9] = 0;
        ((unsigned char *)entry)[0xA] = 0;
        ((unsigned char *)entry)[8] = 0;
        ((signed char *)entry)[0x1D] = -1;
        ((signed char *)entry)[0x1E] = -1;
        ((signed char *)entry)[0x1F] = -1;
    }
}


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

void *fn_801265D4(int bank, int index)
{
    SoundLookupEntry *entry = lbl_802DB7B4;
    int i;
    for (i = 0; i < 64; ++i, ++entry) {
        if (entry->flags != 0 && entry->type == 1 &&
            *(unsigned short *)((unsigned char *)entry + 0x18) == bank &&
            *(unsigned short *)((unsigned char *)entry + 0x1A) == index)
            return entry;
    }
    return 0;
}

void *fn_80126628(void *state, int first, int second)
{
    SoundLookupEntry *entry = lbl_802DB7B4;
    int i;
    for (i = 0; i < 64; ++i, ++entry) {
        if (entry->flags != 0 && entry->type == 2 &&
            ((signed char *)entry)[0x1D] == *(short *)((unsigned char *)state + 2) &&
            ((signed char *)entry)[0x1E] == first &&
            ((signed char *)entry)[0x1F] == second)
            return entry;
    }
    return 0;
}

INCLUDE_ASM(fn_80126698)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126698.s"
}


INCLUDE_ASM(fn_801267AC)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_801267AC.s"
}

typedef struct SoundBankLookupEntry {
    unsigned short flags;
    unsigned short unknown02;
    unsigned char type;
    unsigned char unknown05[7];
    unsigned int id;
    unsigned char unknown10[0x18];
} SoundBankLookupEntry;

extern SoundBankLookupEntry lbl_802DA3B4[2][64];

void fn_80126740(void)
{
    unsigned int bank;
    unsigned int i;
    for (bank = 0; bank < 2; ++bank) {
        for (i = 0; i < 64; ++i) {
            SoundBankLookupEntry *entry = &lbl_802DA3B4[bank][i];
            unsigned char *p = (unsigned char *)entry;
            unsigned int count;
            for (count = 0; count < sizeof(*entry); ++count)
                *p++ = 0;
            entry->unknown02 = i;
        }
    }
}

void *fn_801268AC(void)
{
    struct Control {
        unsigned char pad[0x18];
        unsigned int bank;
        unsigned char pad1C[4];
        unsigned short flags;
    };
    struct Control *control = (struct Control *)&lbl_802D95C0;
    SoundBankLookupEntry *entry;
    int i;
    if (control->flags & 0x10)
        return 0;
    entry = lbl_802DA3B4[control->bank];
    for (i = 0; i < 64; ++i, ++entry) {
        if (entry->flags == 0)
            return entry;
    }
    return 0;
}

void *fn_80126908(unsigned int bank, unsigned int id)
{
    SoundBankLookupEntry *entry = lbl_802DA3B4[bank];
    int i;
    for (i = 0; i < 64; ++i, ++entry) {
        if (entry->flags != 0 && entry->type == 2 && entry->id == id)
            return entry;
    }
    return 0;
}

void *fn_8012695C(unsigned int bank, int first, int second)
{
    SoundBankLookupEntry *entry = lbl_802DA3B4[bank];
    int i;
    for (i = 0; i < 64; ++i, ++entry) {
        if (entry->flags != 0 && entry->type == 2 &&
            *(unsigned short *)((unsigned char *)entry + 8) == first &&
            *(unsigned short *)((unsigned char *)entry + 10) == second)
            return entry;
    }
    return 0;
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

extern unsigned char *fn_80126A70(unsigned int bank, unsigned int index);
extern int fn_80126B14(unsigned int bank, unsigned int index, int mode);

int fn_80126AC0(unsigned int bank, unsigned int index)
{
    int value = (signed char)fn_80126A70(bank, index)[6];
    if (value >= 0)
        return value;
    return fn_80126B14(bank, index, 0);
}

INCLUDE_ASM(fn_80126B14)
{
#include "asm/nonmatchings/audio/stream_and_sound_support/fn_80126B14.s"
}
