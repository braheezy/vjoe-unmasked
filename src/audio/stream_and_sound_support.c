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

typedef struct StreamCleanupEntry {
    unsigned short flags;
    unsigned char pad02[7];
    unsigned char state;
    unsigned char pad0A[0x62];
    unsigned int buffer_start;
    unsigned int buffer_end;
    unsigned int doubled_start;
    unsigned int doubled_end;
    unsigned char pad7C[0xD0];
} StreamCleanupEntry;

extern StreamCleanupEntry lbl_802EACE4[4];

void fn_80124320(int index, int start) {
    StreamCleanupEntry *stream = &lbl_802EACE4[index];
    stream->buffer_start = start;
    stream->buffer_end = start + 0x8000;
    stream->doubled_start = start * 2;
    stream->doubled_end = (start + 0x8000) * 2;
}

extern struct SoundControl lbl_802D95C0;

extern void fn_80125BD4(void *state);

extern void fn_8012468C(void *state);

extern void fn_80125D74(void *state);

extern void (*lbl_8023B854[])(void *state);

void fn_80124354(void)
{
    unsigned char *control = (unsigned char *)&lbl_802D95C0;
    StreamCleanupEntry *stream;
    unsigned int i;
    if (*(int *)(control + 0x14) != -1)
        *(int *)(control + 0x14) = 0;
    if (*(unsigned short *)(control + 0x20) & 1)
        *(unsigned short *)(control + 0x20) |= 0x20;
    for (i = 0; i < 4; ++i) {
        stream = &lbl_802EACE4[i];
        if (stream->flags != 0) {
            fn_80125BD4(stream);
            fn_8012468C(stream);
            lbl_8023B854[(signed char)stream->state](stream);
            fn_80125D74(stream);
        }
    }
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

struct StreamPrepareState;
extern void fn_80124768(struct StreamPrepareState *stream);
extern void fn_8012478C(void *state);
extern void fn_801247F4(void *state);
extern void fn_80124810(void *state, int duration, int target);

void fn_8012468C(void *state)
{
    unsigned char *bytes = state;
    if (*(unsigned short *)((unsigned char *)&lbl_802D95C0 + 0x20) & 0x20)
        return;
    if (*(unsigned short *)bytes & 0x8000)
        return;
    if (*(unsigned int *)(bytes + 0x20) == 0)
        return;
    if (*(unsigned int *)(bytes + 0x20) & 1) {
        fn_80124768(state);
    } else if (*(unsigned short *)bytes & 2) {
        if (*(unsigned int *)(bytes + 0x20) & 2) {
            fn_8012478C(state);
        } else if (*(unsigned short *)bytes & 0x10) {
            if (*(unsigned int *)(bytes + 0x20) & 0x10) {
                *(unsigned int *)(bytes + 0x20) &= ~0x10U;
                fn_801247F4(state);
            } else if (*(unsigned int *)(bytes + 0x20) & 4) {
                *(unsigned int *)(bytes + 0x20) &= ~4U;
                fn_80124810(state, *(short *)(bytes + 0x48), *(short *)(bytes + 0x4A));
            } else if (*(unsigned int *)(bytes + 0x20) & 8) {
                *(unsigned int *)(bytes + 0x20) &= ~8U;
                fn_80124810(state, 50, 0);
            }
        }
    }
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

extern void fn_80124C60(int result, void *file);
extern int fn_801C9870(void *file, void *buffer, unsigned int size, unsigned int offset,
                      void (*callback)(int, void *), int priority);

void fn_80124A30(void *state)
{
    unsigned char *bytes = state;
    if (bytes[0x98] == 0 || bytes[0x96] != 0)
        return;
    if (bytes[0x9B] == 1 && bytes[0x9C] != 0)
        return;
    --bytes[0x98];
    fn_801C9870(bytes + 0xD0,
               *(unsigned char **)(bytes + 0x14) + (signed char)bytes[0x99] * *(unsigned int *)(bytes + 0x68),
               *(unsigned int *)(bytes + 0x68),
               *(unsigned int *)(bytes + 0x54) + *(unsigned int *)(bytes + 0x58),
               fn_80124C60, 0);
    bytes[0x96] = 1;
    *(unsigned int *)(bytes + 0x58) += *(unsigned int *)(bytes + 0x68);
    if (*(unsigned int *)(bytes + 0x58) >= *(unsigned int *)(bytes + 0x5C)) {
        if (!(*(unsigned int *)(bytes + 0x1C) & 4))
            bytes[0x97] = 1;
        else
            *(unsigned int *)(bytes + 0x58) = ((*(unsigned int *)(bytes + 0x88) >> 1) / *(unsigned int *)(bytes + 0x60)) * *(unsigned int *)(bytes + 0x68);
    }
}

extern void fn_80124CEC(void *request);

extern void fn_801D3414(void *request, unsigned int owner, unsigned int type,
                      unsigned int priority, void *source, unsigned int destination,
                      unsigned int length, void (*callback)(void *));

void fn_80124B18(void *state)
{
    unsigned char *bytes = state;
    unsigned int offset;
    unsigned char *source;
    if (bytes[0x9D] == 0 || bytes[0x9C] != 0)
        return;
    if (bytes[0x9B] == 1 && bytes[0x96] != 0)
        return;
    --bytes[0x9D];
    source = *(unsigned char **)(bytes + 0x14);
    source += (signed char)bytes[0x9A] * *(unsigned int *)(bytes + 0x68);
    offset = (signed char)bytes[0x9E] * *(unsigned int *)(bytes + 0x60);
    if (*(unsigned int *)(bytes + 0x1C) & 1) {
        fn_801D3414(bytes + 0x10C, 0, 0, 1, source,
                   *(unsigned int *)(bytes + 0x6C) + offset,
                   *(unsigned int *)(bytes + 0x60), 0);
        fn_801D3414(bytes + 0x12C, 0, 0, 1, source + 0x2000,
                   *(unsigned int *)(bytes + 0x70) + offset,
                   *(unsigned int *)(bytes + 0x60), fn_80124CEC);
    } else {
        fn_801D3414(bytes + 0x10C, 0, 0, 1, source,
                   *(unsigned int *)(bytes + 0x6C) + offset,
                   *(unsigned int *)(bytes + 0x60), fn_80124CEC);
    }
    bytes[0x9C] = 1;
    if (bytes[0x9E] == 0) {
        *(unsigned short *)(bytes + 0xBC) = source[0];
        if (!(*(unsigned int *)(bytes + 0x1C) & 2))
            *(unsigned short *)(bytes + 0xBE) = source[0x2000];
    }
}


void fn_80124CEC(void *request)
{
    unsigned char *stream = 0;
    int i;
    signed char count;
    for (i = 0; i < 4; ++i) {
        stream = (unsigned char *)&lbl_802EACE4[i];
        if (*(unsigned int *)(stream + 0x1C) & 1) {
            if (stream + 0x12C == request)
                break;
        } else {
            if (stream + 0x10C == request)
                break;
        }
    }
    stream[0x9C] = 0;
    stream[0x9F] = stream[0x9E];
    if (++((signed char *)stream)[0x9E] == ((signed char *)stream)[0xA0])
        stream[0x9E] = 0;
    if (*(unsigned short *)stream & 2)
        return;
    if (stream[0x27] & 1)
        count = *(unsigned int *)(stream + 0x5C) / *(unsigned int *)(stream + 0x68) - 1;
    else
        count = stream[0xA0] - 1;
    if (((signed char *)stream)[0x9F] == count)
        *(unsigned short *)stream = (*(unsigned short *)stream & ~4) | 2;
    else
        ++stream[0x98];
}

extern void fn_80124E84(void *state);

void fn_80124DD8(void *state)
{
    unsigned char *bytes = state;
    unsigned short old = *(unsigned short *)(bytes + 0x90);
    if ((short)old != -1) {
        unsigned int position = *(unsigned int *)(*(unsigned char **)(bytes + 0xC8) + 0x1B2) - *(unsigned int *)(bytes + 0x74);
        *(short *)(bytes + 0x92) = old;
        *(unsigned int *)(bytes + 0x7C) = position;
        *(short *)(bytes + 0x90) = position / *(unsigned int *)(bytes + 0x64);
        if (bytes[0x27] & 1) {
            *(unsigned int *)(bytes + 0x80) = position;
        } else {
            if (*(short *)(bytes + 0x90) != (short)old)
                fn_80124E84(state);
            *(unsigned int *)(bytes + 0x80) = *(short *)(bytes + 0x94) * *(unsigned int *)(bytes + 0x64) + *(unsigned int *)(bytes + 0x7C) % *(unsigned int *)(bytes + 0x64);
        }
    }
}

extern void fn_80124FA0(void *state);

extern void fn_801250C4(void *state);

extern void fn_80125158(void *state);

extern void fn_80124E84(void *state);
extern void fn_80124FA0(void *state);
extern void fn_801250C4(void *state);
extern void fn_80125158(void *state);

void fn_80124E84(void *state)
{
    unsigned char *bytes = state;
    unsigned int offset;
    if (bytes[0x26]) {
        bytes[0x26] = 0;
        *(short *)(bytes + 0x94) = *(unsigned int *)(bytes + 0x88) / *(unsigned int *)(bytes + 0x64);
        *(unsigned int *)(bytes + 0x84) = *(short *)(bytes + 0x94) * *(unsigned int *)(bytes + 0x64);
    } else {
        ++*(short *)(bytes + 0x94);
    }
    *(unsigned int *)(bytes + 0x84) += *(unsigned int *)(bytes + 0x64);
    if (*(unsigned int *)(bytes + 0x84) >= *(unsigned int *)(bytes + 0x8C)) {
        offset = *(short *)(bytes + 0x90) * *(unsigned int *)(bytes + 0x64) + *(unsigned int *)(bytes + 0x8C) % *(unsigned int *)(bytes + 0x64);
        *(unsigned int *)(bytes + 0xB4) = *(unsigned int *)(bytes + 0x74) + offset;
        *(unsigned int *)(bytes + 0xB8) = *(unsigned int *)(bytes + 0x78) + offset;
        if (*(unsigned int *)(bytes + 0x1C) & 4) {
            ++bytes[0x98];
            fn_80124FA0(state);
        } else {
            fn_801250C4(state);
        }
    } else {
        if (*(short *)(bytes + 0x90) == (signed char)bytes[0xA0] - 1)
            fn_80125158(state);
        if (!bytes[0x97])
            ++bytes[0x98];
    }
}

extern void fn_801D6374(void *voice, unsigned short *values);

extern void fn_801D5E90(void *voice, unsigned short enabled);

extern void fn_801D60F8(void *voice, unsigned int address);

extern void fn_801D614C(void *voice, unsigned int address);

void fn_80124FA0(void *state)
{
    unsigned char *bytes = state;
    unsigned char *header;
    short next = *(short *)(bytes + 0x90) + 1;
    unsigned int offset;
    unsigned short values[3];
    bytes[0x26] = 1;
    header = *(unsigned char **)(bytes + 0xC);
    if (next == (signed char)bytes[0xA0])
        next = 0;
    offset = next * *(unsigned int *)(bytes + 0x64) + *(unsigned int *)(bytes + 0x88) % *(unsigned int *)(bytes + 0x64);
    *(unsigned int *)(bytes + 0xAC) = *(unsigned int *)(bytes + 0x74) + offset;
    *(unsigned int *)(bytes + 0xB0) = *(unsigned int *)(bytes + 0x78) + offset;
    values[0] = *(unsigned short *)(header + 0x70);
    values[1] = *(unsigned short *)(header + 0x74);
    values[2] = *(unsigned short *)(header + 0x78);
    fn_801D6374(*(void **)(bytes + 0xC8), values);
    fn_801D5E90(*(void **)(bytes + 0xC8), 0);
    fn_801D60F8(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0xAC));
    fn_801D614C(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0xB4));
    if (!(*(unsigned int *)(bytes + 0x1C) & 2)) {
        values[0] = *(unsigned short *)(header + 0x72);
        values[1] = *(unsigned short *)(header + 0x76);
        values[2] = *(unsigned short *)(header + 0x7A);
        fn_801D6374(*(void **)(bytes + 0xCC), values);
        fn_801D5E90(*(void **)(bytes + 0xCC), 0);
        fn_801D60F8(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0xB0));
        fn_801D614C(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0xB8));
    }
}

extern unsigned int lbl_802D95CC __attribute__((section(".bss")));
extern void fn_801D60AC(void *voice, unsigned short enabled);
extern void fn_801D60F8(void *voice, unsigned int address);
extern void fn_801D614C(void *voice, unsigned int address);

void fn_801250C4(void *state)
{
    unsigned char *bytes = state;
    unsigned int start = lbl_802D95CC * 2 + 2;
    bytes[9] = 3;
    fn_801D60AC(*(void **)(bytes + 0xC8), 0);
    fn_801D60F8(*(void **)(bytes + 0xC8), start);
    fn_801D614C(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0xB4));
    if (!(*(unsigned int *)(bytes + 0x1C) & 2)) {
        fn_801D60AC(*(void **)(bytes + 0xCC), 0);
        fn_801D60F8(*(void **)(bytes + 0xCC), start);
        fn_801D614C(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0xB8));
    }
}

extern void fn_801D6374(void *voice, unsigned short *values);
extern void fn_801D5E90(void *voice, unsigned short enabled);

void fn_80125158(void *state)
{
    unsigned char *bytes = state;
    unsigned int length = 0x1FFFF;
    unsigned short values[3];
    *(unsigned int *)(bytes + 0xAC) = *(unsigned int *)(bytes + 0x74) + 2;
    *(unsigned int *)(bytes + 0xB0) = *(unsigned int *)(bytes + 0x78) + 2;
    if (*(unsigned int *)(bytes + 0x1C) & 1)
        length = 0xFFFF;
    *(unsigned int *)(bytes + 0xB4) = *(unsigned int *)(bytes + 0x74) + length;
    *(unsigned int *)(bytes + 0xB8) = *(unsigned int *)(bytes + 0x78) + length;
    values[0] = *(unsigned short *)(bytes + 0xBC);
    values[1] = 0;
    values[2] = 0;
    fn_801D6374(*(void **)(bytes + 0xC8), values);
    fn_801D5E90(*(void **)(bytes + 0xC8), 1);
    fn_801D60F8(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0xAC));
    fn_801D614C(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0xB4));
    if (!(*(unsigned int *)(bytes + 0x1C) & 2)) {
        values[0] = *(unsigned short *)(bytes + 0xBE);
        values[1] = 0;
        values[2] = 0;
        fn_801D6374(*(void **)(bytes + 0xCC), values);
        fn_801D5E90(*(void **)(bytes + 0xCC), 1);
        fn_801D60F8(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0xB0));
        fn_801D614C(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0xB8));
    }
}

extern int fn_80125648(void *state, int index);
extern void fn_8012532C(void *state);
extern void fn_801252E4(void *state);
extern void fn_80125390(void *state);

int fn_80125254(void *state, int index)
{
    struct StreamPositions {
        unsigned char pad00[0x27];
        unsigned char flags;
        unsigned char pad28[0x4C];
        unsigned int base0;
        unsigned int base1;
        unsigned int offset;
        unsigned char pad80[0x24];
        unsigned int position0;
        unsigned int position1;
    };
    struct StreamPositions *stream = state;
    if (fn_80125648(state, index) == 1)
        return 1;
    stream->position0 = stream->base0 + 2;
    stream->position1 = stream->base1 + 2;
    if (stream->flags & 1)
        fn_8012532C(state);
    else
        fn_801252E4(state);
    stream->offset = stream->position0 - stream->base0;
    fn_80125390(state);
    return 0;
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

typedef struct StreamVoiceAddress {
    unsigned short loop, format;
    unsigned short loop_hi, loop_lo;
    unsigned short end_hi, end_lo;
    unsigned short current_hi, current_lo;
} StreamVoiceAddress;

typedef struct StreamVoiceSrc {
    unsigned short ratio_hi, ratio_lo, fraction, last[4];
} StreamVoiceSrc;

typedef struct StreamVoiceAdpcm {
    unsigned short coef[8][2];
    unsigned short gain, pred, yn1, yn2;
} StreamVoiceAdpcm;

extern void fn_801D5F9C(void *voice, StreamVoiceAddress *address);

extern void fn_801D61A0(void *voice, StreamVoiceAdpcm *adpcm);

extern void fn_801D6244(void *voice, StreamVoiceSrc *src);

extern void fn_801D5D70(void *voice, unsigned int type);

typedef struct StreamVoiceHeader {
    unsigned char reserved00[0x20];
    unsigned short coef_left[16], coef_right[16];
    unsigned short gain[2], pred[2], yn1[2], yn2[2];
} StreamVoiceHeader;

void fn_80125390(void *state)
{
    unsigned char *bytes = state;
    StreamVoiceHeader *header = *(StreamVoiceHeader **)(bytes + 0xC);
    StreamVoiceAddress address;
    StreamVoiceSrc src;
    StreamVoiceAdpcm adpcm;
    unsigned int ratio;
    unsigned int loop;
    int src_type;
    int i;

    ratio = (*(float *)(bytes + 0x30) / 32000.0f) * 65536.0f;
    src_type = *(float *)(bytes + 0x30) != 32000.0f;
    if (bytes[0x27] & 4)
        loop = 0;
    else
        loop = 1;
    src.ratio_hi = ratio >> 16;
    src.ratio_lo = ratio;
    src.fraction = 0;
    src.last[0] = 0;
    src.last[1] = 0;
    src.last[2] = 0;
    src.last[3] = 0;
    address.loop = loop;
    address.format = 0;
    address.loop_hi = (*(unsigned int *)(bytes + 0xAC) >> 16);
    address.loop_lo = *(unsigned int *)(bytes + 0xAC);
    address.end_hi = (*(unsigned int *)(bytes + 0xB4) >> 16);
    address.end_lo = *(unsigned int *)(bytes + 0xB4);
    address.current_hi = (*(unsigned int *)(bytes + 0xA4) >> 16);
    address.current_lo = *(unsigned int *)(bytes + 0xA4);
    for (i = 0; i < 8; ++i) {
        adpcm.coef[i][0] = header->coef_left[i];
        adpcm.coef[i][1] = header->coef_left[i + 8];
    }
    adpcm.gain = header->gain[0];
    adpcm.pred = header->pred[0];
    adpcm.yn1 = header->yn1[0];
    adpcm.yn2 = header->yn2[0];
    if (loop == 1)
        fn_801D5E90(*(void **)(bytes + 0xC8), 1);
    else
        fn_801D5E90(*(void **)(bytes + 0xC8), 0);
    fn_801D5F9C(*(void **)(bytes + 0xC8), &address);
    fn_801D61A0(*(void **)(bytes + 0xC8), &adpcm);
    fn_801D6244(*(void **)(bytes + 0xC8), &src);
    fn_801D5D70(*(void **)(bytes + 0xC8), src_type);
    if (!(*(unsigned int *)(bytes + 0x1C) & 2)) {
        address.loop = loop;
        address.format = 0;
        address.loop_hi = (*(unsigned int *)(bytes + 0xB0) >> 16);
        address.loop_lo = *(unsigned int *)(bytes + 0xB0);
        address.end_hi = (*(unsigned int *)(bytes + 0xB8) >> 16);
        address.end_lo = *(unsigned int *)(bytes + 0xB8);
        address.current_hi = (*(unsigned int *)(bytes + 0xA8) >> 16);
        address.current_lo = *(unsigned int *)(bytes + 0xA8);
        for (i = 0; i < 8; ++i) {
            adpcm.coef[i][0] = header->coef_right[i];
            adpcm.coef[i][1] = header->coef_right[i + 8];
        }
        adpcm.gain = header->gain[1];
        adpcm.pred = header->pred[1];
        adpcm.yn1 = header->yn1[1];
        adpcm.yn2 = header->yn2[1];
        if (loop == 1)
            fn_801D5E90(*(void **)(bytes + 0xCC), 1);
        else
            fn_801D5E90(*(void **)(bytes + 0xCC), 0);
        fn_801D5F9C(*(void **)(bytes + 0xCC), &address);
        fn_801D61A0(*(void **)(bytes + 0xCC), &adpcm);
        fn_801D6244(*(void **)(bytes + 0xCC), &src);
        fn_801D5D70(*(void **)(bytes + 0xCC), src_type);
    }
}

typedef struct StreamAcquireState {
    unsigned char reserved00[0x1C];
    unsigned int format_flags;
    unsigned char reserved20[0xA0];
    void *left_record, *right_record;
    void *left_voice, *right_voice;
} StreamAcquireState;

extern void *fn_801262CC(void *state, int index);

extern void *fn_801D3884(unsigned int priority, void (*callback)(void *), unsigned int user_context);

extern void debug_printf(const char *, ...);

extern const char lbl_802054D0[], lbl_802054F4[], lbl_80205518[], lbl_8020553C[];

int fn_80125648(void *state, int channel) {
    StreamAcquireState *stream = state;
    void *record = fn_801262CC(state, channel);
    if (record == 0) {
        debug_printf(lbl_802054D0);
        return 1;
    }
    stream->left_record = record;
    stream->left_voice = fn_801D3884(31, 0, 0);
    if (stream->left_voice == 0) {
        debug_printf(lbl_802054F4);
        return 1;
    }
    if (stream->format_flags & 2) goto success;
    record = fn_801262CC(state, (signed char)(channel + 1));
    if (record == 0) {
        debug_printf(lbl_80205518);
        return 1;
    }
    stream->right_record = record;
    stream->right_voice = fn_801D3884(31, 0, 0);
    if (stream->right_voice != 0) {
success:
        return 0;
    }
    debug_printf(lbl_8020553C);
    return 1;
}

extern void fn_80125AD4(void *state);

extern void fn_80125B94(void *state);

extern int fn_80125F9C(int index);

extern void fn_801DA0B4(void *voice, unsigned int mode, int volume, int aux_a, int aux_b, int pan, int span, int fader);

extern void fn_801D5E34(void *voice, unsigned short active);

void fn_80125724(void *state)
{
    unsigned char *bytes = state;
    if (*(short *)(bytes + 0x48) == 0) {
        *(short *)(bytes + 0x46) = bytes[0x2A] << 8;
    } else {
        *(short *)(bytes + 0x46) = 0;
        *(short *)(bytes + 0x4E) = *(unsigned short *)(bytes + 0x4A) << 8;
        *(short *)(bytes + 0x4C) = *(short *)(bytes + 0x4E) / *(short *)(bytes + 0x48);
        *(unsigned short *)bytes |= 0x100;
    }
    fn_80125AD4(state);
    bytes[0x40] = bytes[0x29];
    fn_80125B94(state);
    *(int *)(bytes + 0x38) = fn_80125F9C((signed char)bytes[0x2C]);
    *(int *)(bytes + 0x3C) = fn_80125F9C((signed char)bytes[0x2D]);
    if (*(unsigned int *)(bytes + 0x1C) & 1) {
        fn_801DA0B4(*(void **)(bytes + 0xC8), 0, *(int *)(bytes + 0x34), *(int *)(bytes + 0x38), *(int *)(bytes + 0x3C), 0, (signed char)bytes[0x41], 0);
        fn_801DA0B4(*(void **)(bytes + 0xCC), 0, *(int *)(bytes + 0x34), *(int *)(bytes + 0x38), *(int *)(bytes + 0x3C), 127, (signed char)bytes[0x41], 0);
        fn_801D5E34(*(void **)(bytes + 0xC8), 1);
        fn_801D5E34(*(void **)(bytes + 0xCC), 1);
    } else {
        fn_801DA0B4(*(void **)(bytes + 0xC8), 0, *(int *)(bytes + 0x34), *(int *)(bytes + 0x38), *(int *)(bytes + 0x3C), (signed char)bytes[0x28], (signed char)bytes[0x41], 0);
        fn_801D5E34(*(void **)(bytes + 0xC8), 1);
    }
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

void *fn_80125A48(unsigned int handle)
{
    int i;
    if (handle == 0)
        return 0;
    for (i = 0; i < 4; ++i) {
        StreamCleanupEntry *stream = &lbl_802EACE4[i];
        if (stream->flags != 0 && *(unsigned int *)((unsigned char *)stream + 4) == handle)
            return stream;
    }
    return 0;
}

void fn_80124C60(int result, void *file)
{
    StreamCleanupEntry *stream = lbl_802EACE4;
    StreamCleanupEntry *cursor;
    unsigned char *bytes;
    if ((unsigned char *)stream + 0xD0 != file) {
        cursor = lbl_802EACE4;
        for (;;) {
            ++cursor;
            if ((int)cursor > (int)&lbl_802EACE4[3])
                break;
            stream = cursor;
            if ((unsigned char *)stream + 0xD0 == file)
                break;
        }
    }
    bytes = (unsigned char *)stream;
    bytes[0x96] = 0;
    switch (result) {
    case -1:
    case -2:
    case -3:
        return;
    }
    bytes[0x9A] = bytes[0x99];
    if (++((signed char *)bytes)[0x99] == ((signed char *)bytes)[0x9B])
        bytes[0x99] = 0;
    ++bytes[0x9D];
}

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

extern int fn_80125F9C(int index);

void fn_80125AD4(void *state)
{
    unsigned char *bytes = state;
    unsigned char *control = (unsigned char *)&lbl_802D95C0;
    if (bytes[8] == 1)
        *(short *)(bytes + 0x44) = (*(short *)(control + 0x30) / 127) * (*(short *)(control + 0x38) >> 8);
    else
        *(short *)(bytes + 0x44) = (*(short *)(control + 0x2E) / 127) * (*(short *)(control + 0x36) >> 8);
    *(short *)(bytes + 0x44) = (*(short *)(bytes + 0x44) / 127) * (*(short *)(bytes + 0x46) >> 8);
    *(int *)(bytes + 0x34) = fn_80125F9C(*(short *)(bytes + 0x44) >> 8);
}

extern int fn_8012272C(void);

void fn_80125B94(void *state)
{
    unsigned char *bytes = state;
    bytes[0x41] = fn_8012272C() == 2 ? bytes[0x40] : 0x7F;
}

extern int DVDGetCommandBlockStatus(void *file);

void fn_80125BD4(void *state)
{
    unsigned char *bytes = state;
    unsigned char *control = (unsigned char *)&lbl_802D95C0;
    bytes[0x24] = 0;
    *(int *)(bytes + 0x18) = DVDGetCommandBlockStatus(bytes + 0xD0);
    switch (*(unsigned int *)(bytes + 0x18)) {
    case -1:
        bytes[0x24] |= 1;
        break;
    case 4:
    case 5:
    case 6:
    case 11:
        bytes[0x24] |= 2;
        break;
    }
    if (((signed char *)bytes)[0x98] > 2)
        bytes[0x24] |= 4;
    if (bytes[0x24] != 0) {
        *(unsigned short *)bytes |= 0x8000;
        if (*(int *)(control + 0x14) != -1) {
            switch (*(unsigned int *)(bytes + 0x18)) {
            case -1:
            case 4:
            case 5:
            case 6:
            case 11:
                *(int *)(control + 0x14) = *(int *)(bytes + 0x18);
                break;
            }
        }
    }
}

extern int fn_80125F9C(int index);

void fn_80125CD0(void *state)
{
    unsigned char *bytes = state;
    int volume = fn_80125F9C(0);
    if (*(int *)(bytes + 0x34) != volume) {
        *(int *)(bytes + 0x34) = volume;
        bytes[0xB] |= 5;
    }
    if (bytes[0x98] != 0) {
        if (!(*(unsigned short *)bytes & 0x200))
            *(unsigned short *)(bytes + 0x52) = *(unsigned short *)(bytes + 0x46);
        *(short *)(bytes + 0x50) = *(short *)(bytes + 0x52) / 100;
        fn_8012587C(state);
        bytes[0xA] = bytes[9];
        bytes[9] = 6;
    }
}

extern void fn_80125B94(void *state);
extern void fn_801DAFD4(void *voice, int pan);
extern void fn_801DB040(void *voice, int value);

void fn_80125D74(void *state)
{
    unsigned char *bytes = state;
    if (*(void **)(bytes + 0xC8) == 0) {
        bytes[0xB] = 0;
        return;
    }
    if (bytes[0xB] & 1) {
        if (!(bytes[0xB] & 4))
            fn_80125AD4(state);
        fn_801DAF50(*(void **)(bytes + 0xC8), *(unsigned int *)(bytes + 0x34));
        if (*(unsigned int *)(bytes + 0x1C) & 1)
            fn_801DAF50(*(void **)(bytes + 0xCC), *(unsigned int *)(bytes + 0x34));
    }
    if (bytes[0xB] & 2) {
        fn_80125B94(state);
        if (*(unsigned int *)(bytes + 0x1C) & 1) {
            fn_801DAFD4(*(void **)(bytes + 0xC8), 0);
            fn_801DAFD4(*(void **)(bytes + 0xCC), 127);
            fn_801DB040(*(void **)(bytes + 0xC8), (signed char)bytes[0x41]);
            fn_801DB040(*(void **)(bytes + 0xCC), (signed char)bytes[0x41]);
        } else {
            fn_801DAFD4(*(void **)(bytes + 0xC8), (signed char)bytes[0x28]);
            fn_801DB040(*(void **)(bytes + 0xC8), (signed char)bytes[0x41]);
        }
    }
    bytes[0xB] = 0;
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

extern const char lbl_80205560[];

extern void debug_printf(const char *, ...);

int fn_80125FB0(int value)
{
    int i;
    if (value <= -904)
        return 0;
    for (i = 1; i < 128; ++i) {
        if (value <= lbl_8023B870[i])
            return i;
    }
    debug_printf(lbl_80205560);
    return -1;
}

unsigned char fn_80126028(void)
{
    struct SeedControl {
        unsigned char pad[0x26];
        unsigned short value;
    };
    struct SeedControl *control = (struct SeedControl *)&lbl_802D95C0;
    register unsigned short next asm("r3") = control->value;
    register short previous asm("r10") = next;
    int step = (short)((short)next * 3) >> 8;
    register unsigned short low asm("r0") = previous + step;
    register unsigned short packed asm("r9") = (unsigned char)step;

    packed <<= 8;
    packed = (unsigned char)low | packed;
    next = packed;
    if ((unsigned short)previous == (short)next) {
        register short increment asm("r0") = previous + 1;
        control->value = increment;
    } else {
        control->value = packed;
    }
    return next & 0xFF;
}

extern unsigned char fn_80126028(void);

short fn_8012608C(void *state)
{
    short low = *(short *)((unsigned char *)state + 0xA);
    short high = *(short *)((unsigned char *)state + 0xC);
    short range;
    short offset;
    if (low == high)
        return low;
    range = high - low;
    if (range <= 16)
        offset = fn_80126028() % (range + 1);
    else {
        offset = (unsigned char)(fn_80126028() % 17);
        offset *= range / 16;
    }
    return offset + low;
}

extern unsigned char lbl_8030B220[];
extern const unsigned short lbl_80205578 __attribute__((section(".rodata")));

void fn_80126138(void)
{
    unsigned char *p = lbl_8030B220;
    unsigned char *state;
    unsigned int *words;
    unsigned int i;
    for (i = 0; i < 0x860; ++i)
    {
        *p++ = 0;
    }

    state = lbl_8030B220;
    state[1] = 0;
    *(unsigned short *)(state + 0x9C) = lbl_80205578;
    *(unsigned short *)(state + 0xC) = 1;
    *(unsigned short *)(state + 0xE) = 7;
    state[3] = 0;
    *(unsigned short *)(state + 0x18) = 32;
    *(unsigned short *)(state + 0x1A) = 4;
    *(unsigned short *)(state + 0x19C) = lbl_80205578;
    words = (unsigned int *) (state + 0x51C);
    for (i = 0; i < 32; ++i)
    {
        *words++ = 0;
    }

    for (i = 0; i < 4; ++i)
    {
        ((unsigned int *)(state + 0x59C))[i] = 0;
    }

    *(unsigned int *)(state + 0x758) = lbl_802D95CC;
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


extern SoundVoiceRecord *fn_801263E4(void *state, int priority);

SoundVoiceRecord *fn_80126350(void *state, int priority)
{
    unsigned char *bytes = state;
    SoundVoiceRecord *record = fn_801263E4(*(void **)(bytes + 0x316C), priority);
    unsigned char *p = (unsigned char *)record;
    if (!record)
        return 0;
    record->request_id = *(int *)(bytes + 4);
    if (bytes[8] == 1)
        p[9] = 2;
    else
        p[9] = 1;
    record->type = 2;
    p[8] = 0;
    *(unsigned int *)(p + 0x14) = *(unsigned int *)(p + 0xC) = 0;
    *(short *)(p + 0x1A) = *(short *)(p + 0x18) = -1;
    record->flags = 1;
    return record;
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

extern void fn_80126248(SoundVoiceRecord *record);

SoundVoiceRecord *fn_801263E4(void *state, int priority)
{
    signed char *bytes = state;
    SoundVoiceRecord *record;
    SoundVoiceRecord *selected;
    int i;
    int lowest;
    unsigned int greatest;
    for (i = 0; i <= bytes[3]; ++i) {
        record = (SoundVoiceRecord *)&lbl_802DB7B4[bytes[2] + i];
        if (record->flags == 0)
            return record;
    }
    lowest = 127;
    for (i = 0; i <= bytes[3]; ++i) {
        record = (SoundVoiceRecord *)&lbl_802DB7B4[bytes[2] + i];
        if (lowest >= record->priority)
            lowest = record->priority;
    }
    if (lowest > priority || (lowest == priority && !(*(unsigned short *)(bytes + 0x16) & 0x4000)))
        return 0;
    selected = 0;
    greatest = 0;
    for (i = 0; i <= bytes[3]; ++i) {
        record = (SoundVoiceRecord *)&lbl_802DB7B4[bytes[2] + i];
        if (lowest == record->priority && greatest <= (unsigned int)record->field0c) {
            selected = record;
            greatest = record->field0c;
        }
    }
    if (!selected)
        return 0;
    if (*(unsigned short *)(bytes + 0x16) & 4) {
        if (selected->type != 2)
            return 0;
    } else {
        if (selected->type != 1)
            return 0;
    }
    if (selected->flags & 2)
        return 0;
    fn_80126248(selected);
    return selected;
}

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

typedef struct SupportVoice {
    unsigned short flags;
    unsigned char unknown02[0x7A];
} SupportVoice;

extern SupportVoice lbl_802DBFB4[64];

extern void fn_80126740(void);

int fn_80126698(void *state)
{
    unsigned char *bytes = state;
    int offset;
    int address;
    if (*(unsigned short *)(bytes + 0x20) & 0x10)
        return 1;
    if (*(unsigned short *)(bytes + 0x20) & 1) {
        fn_80126740();
        offset = 0;
        address = (int)lbl_802DBFB4;
        do {
            if (*(unsigned short *)((unsigned char *)lbl_802DBFB4 + offset))
                fn_80121E50((void *)address, 1);
            offset += 0x7C;
            address += 0x7C;
        } while (address <= (int)&lbl_802DBFB4[63]);
        *(unsigned short *)(bytes + 0x22) = 0;
        *(unsigned short *)(bytes + 0x24) = 0;
        *(unsigned short *)(bytes + 0x20) |= 0x10;
        return 1;
    }
    return 0;
}


void fn_801267AC(void *state, void *record)
{
    unsigned char *src = state;
    struct Params {
        unsigned char pad00[0x14];
        unsigned short flags;
        unsigned char pad16[4];
        signed char value1A, value1B, value1C, value1D, value1E, value1F, value20;
        unsigned char pad21;
        unsigned short value22, value24, value26;
    };
    struct Params *dst = record;
    dst->value20 = dst->value1F = dst->value1E = dst->value1D = dst->value1C = dst->value1B = dst->value1A = -1;
    dst->value26 = dst->value24 = dst->value22 = 0;
    dst->flags = *(unsigned short *)(src + 0x48);
    if (dst->flags & 0x1)
        dst->value1A = src[0x3A];
    if (dst->flags & 0x2)
        dst->value1B = src[0x3B];
    if (dst->flags & 0x4)
        dst->value1C = src[0x3C];
    if (dst->flags & 0x8)
        dst->value1D = src[0x3D];
    if (dst->flags & 0x10)
        dst->value1E = src[0x3E];
    if (dst->flags & 0x20)
        dst->value1F = src[0x3F];
    if (dst->flags & 0x40)
        dst->value20 = src[0x40];
    if (dst->flags & 0x80)
        dst->value22 = *(unsigned short *)(src + 0x42);
    if (dst->flags & 0x100)
        dst->value24 = *(unsigned short *)(src + 0x44);
    if (dst->flags & 0x400)
        dst->value26 = *(unsigned short *)(src + 0x46);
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

extern SoundLinkBank *fn_80126A34(unsigned int bank, unsigned int index);
extern int fn_80125FB0(int value);

int fn_80126B14(unsigned int bank, unsigned int index, int mode)
{
    SoundLinkBank *link = fn_80126A34(bank, index);
    unsigned char *entry = fn_80126A70(bank, index);
    unsigned char *data = link->data;
    unsigned int id = *(unsigned short *)entry;
    unsigned char *table = data + *(unsigned int *)(data + 4);
    unsigned short *row = (unsigned short *)(table + (id & 0xFF00));
    unsigned char *records = data + *(unsigned int *)(data + 8);
    unsigned int selected = row[id & 0xFF];
    unsigned char *samples = data + *(unsigned int *)(data + 12);
    unsigned char *sample;
    records += selected * 24;
    sample = samples + *(unsigned int *)(records + 16) * 80;
    if (mode == 0)
        return (signed char)fn_80125FB0(*(int *)(records + 4) / 65536);
    return (signed char)sample[79];
}
