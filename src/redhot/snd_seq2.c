#include "include_asm.h"

typedef struct AuxEffectState {
    unsigned short flags;
    short bus;
    short effect;
    unsigned short pad;
    unsigned int allocation_size;
    unsigned char work[0x6A8 - 12];
} AuxEffectState;

typedef void (*AuxCallback)(void *, void *);

extern int lbl_802D95C4[];

extern char lbl_8020525C[];

extern void debug_printf(const char *, ...);

extern void fn_801D3F18(AuxCallback callback, void *context);

extern void fn_801D3F24(AuxCallback callback, void *context);

extern int fn_801D72C8(void *);

extern void fn_801D73F8(void *, void *);

extern int fn_801D7FA0(struct SDKReverbStdWork *);

extern void fn_801D80C8(void *, void *);

extern int fn_801D847C(struct AXFXChorusInitView *);

extern void fn_801D8790(struct ChorusChannels *, struct ChorusState *);

extern int fn_801D8EB4(void *);

extern void fn_801D8AE0(struct DelayChannels *, struct DelayBufferUpdate *);

extern int fn_801D9BB0(struct ReverbInitState *);

extern void fn_801D9EA0(void *, void *);

int fn_8012005C(AuxEffectState *state, int effect)
{
    int result;
    AuxCallback callback;
    void *context;

    switch (effect) {
    case 1:
        result = fn_801D72C8(state->work);
        callback = fn_801D73F8;
        context = state->work;
        break;
    case 2:
        result = fn_801D7FA0((struct SDKReverbStdWork *)(state->work + 0x1e0));
        callback = fn_801D80C8;
        context = state->work + 0x1e0;
        break;
    case 3:
        result = fn_801D847C((struct AXFXChorusInitView *)(state->work + 0x334));
        callback = (AuxCallback)fn_801D8790;
        context = state->work + 0x334;
        break;
    case 4:
        result = fn_801D8EB4(state->work + 0x3d0);
        callback = (AuxCallback)fn_801D8AE0;
        context = state->work + 0x3d0;
        break;
    case 5:
        if (lbl_802D95C4[0] != 2) {
            debug_printf(lbl_8020525C);
            return 1;
        }
        result = fn_801D9BB0((struct ReverbInitState *)(state->work + 0x430));
        callback = fn_801D9EA0;
        context = state->work + 0x430;
        break;
    default:
        result = 0;
        callback = 0;
        context = 0;
        break;
    }
    if (result != 1)
        return 1;
    if (state->bus == 0)
        fn_801D3F18(callback, context);
    else
        fn_801D3F24(callback, context);
    return 0;
}

struct AuxEffectState;
struct ReverbHISettings;
struct AXFXChorusState;
struct AXFXDelayState;

extern int fn_801D7384(struct ReverbHISettings *state);
extern int fn_801D8058(void *state);
extern int fn_801D86CC(struct AXFXChorusState *state);
extern int fn_801D8CB0(struct AXFXDelayState *state);
extern int fn_801D9E30(void *state);

int fn_801201AC(struct AuxEffectState *state, int effect)
{
    unsigned char *bytes = (unsigned char *)state;
    int result;

    switch (effect) {
    case 1:
        result = fn_801D7384((struct ReverbHISettings *)(bytes + 0x0C));
        break;
    case 2:
        result = fn_801D8058(bytes + 0x1EC);
        break;
    case 3:
        result = fn_801D86CC((struct AXFXChorusState *)(bytes + 0x340));
        break;
    case 4:
        result = fn_801D8CB0((struct AXFXDelayState *)(bytes + 0x3DC));
        break;
    case 5:
        result = fn_801D9E30(bytes + 0x43C);
        break;
    default:
        result = 0;
        break;
    }
    return result != 1;
}

struct AuxEffectState;
struct Effect867C;
struct AXFXDelayState;
struct AXFXCleanupState;

extern int fn_801D7338(void *object);
extern int fn_801D800C(void *work);
extern int fn_801D867C(struct Effect867C *effect);
extern int fn_801D8EFC(struct AXFXDelayState *delay);
extern int fn_801D9C1C(struct AXFXCleanupState *state);

void fn_8012024C(struct AuxEffectState *state, int effect)
{
    unsigned char *base = (unsigned char *)state;

    switch (effect) {
    case 1:
        fn_801D7338(base + 0x0C);
        break;
    case 2:
        fn_801D800C(base + 0x1EC);
        break;
    case 3:
        fn_801D867C((struct Effect867C *)(base + 0x340));
        break;
    case 4:
        fn_801D8EFC((struct AXFXDelayState *)(base + 0x3DC));
        break;
    case 5:
        fn_801D9C1C((struct AXFXCleanupState *)(base + 0x43C));
        break;
    }
}

extern void *memset_like(void *dest, int value, unsigned int size);

void fn_801202D4(void *buffers, void *context)
{
    void **channels = (void **)buffers;
    memset_like(channels[0], 0, 0x280);
    memset_like(channels[1], 0, 0x280);
    memset_like(channels[2], 0, 0x280);
}

extern int fn_8012034C(unsigned short bus, unsigned short sound, unsigned char *output);

int fn_8012032C(unsigned short bus, unsigned short sound, unsigned char *output)
{
    return fn_8012034C(bus, sound, output);
}

extern struct SndSeq2RequestState_801209AC lbl_802D95C0;

extern struct SoundLinkBank lbl_802DDEB4[];

extern const char lbl_80205274[];

extern const char lbl_80205290[];

extern const char lbl_802052AC[];

extern void debug_printf(const char *format, ...);

extern void fn_80120484(unsigned char *state, const unsigned char *entry, unsigned char *output);

extern int fn_801204B4(unsigned char *state, const unsigned char *entry, unsigned short bus, unsigned short sound);

int fn_8012034C(unsigned short bus, unsigned short sound, unsigned char *output)
{
    unsigned char *state = (unsigned char *)&lbl_802D95C0;
    unsigned int handle;
    unsigned int count;

    __builtin_memcpy(&count, (const unsigned char *)lbl_802DDEB4 + bus * 0x20, sizeof(count));
    if (sound >= count) {
        debug_printf(lbl_80205274);
        debug_printf(lbl_80205290, bus, sound);
        return 0;
    }

    __builtin_memcpy(&handle, state + 8, sizeof(handle));
    ++handle;
    __builtin_memcpy(state + 8, &handle, sizeof(handle));
    if (handle == 0) {
        const unsigned int first = 1;
        __builtin_memcpy(state + 8, &first, sizeof(first));
    }

retry:
    const unsigned char *base = (const unsigned char *)lbl_802DDEB4;
    /* Materialize the entry-pointer field address before scaling the bank index. */
    base += 4;
    asm("" : "+r"(bus) : "r"(base));
    const unsigned char *entry = *(unsigned char *const *)(base + bus * 0x20);
    entry += sound * 0x18;
    if (*(const unsigned short *)(entry + 0x16) & 0x8000) {
        debug_printf(lbl_802052AC);
        debug_printf(lbl_80205290, bus, sound);
        return 0;
    }
    unsigned short link = *(const unsigned short *)(entry + 0x0e);
    if (link) {
        bus = link >> 12;
        sound = link & 0x0fff;
        goto retry;
    }
    fn_80120484(state, entry, output);
    if (fn_801204B4(state, entry, bus, sound) == 1)
        return 0;
    if (*(const unsigned short *)(entry + 0x16) & 0x2000) {
        ++sound;
        goto retry;
    }
    __builtin_memcpy(&handle, state + 8, sizeof(handle));
    return handle;
}

void fn_80120484(unsigned char *state, const unsigned char *entry, unsigned char *output)
{
    if (*(unsigned short *)(state + 0x48) & 0x200)
        state[0x2c] = state[0x41];
    else
        state[0x2c] = entry[0x10];
    if (output)
        *output = state[0x2c];
}

extern int fn_801C0D3C(void);

extern int fn_801C0D64(int level);

extern int fn_80120514(unsigned char *state, const unsigned char *entry, unsigned short bus, unsigned short sound);

int fn_801204B4(unsigned char *state, const unsigned char *entry, unsigned short bus, unsigned short sound)
{
    int level = fn_801C0D3C();
    int result = fn_80120514(state, entry, bus, sound);
    fn_801C0D64(level);
    return result;
}

extern void *fn_801268AC(void);
extern void fn_801267AC(void *state, void *record);

int fn_80120514(unsigned char *state, const unsigned char *entry, unsigned short bus, unsigned short sound)
{
    struct Request {
        unsigned short flags;
        unsigned short index;
        unsigned char type;
        unsigned char value;
        unsigned short command;
        unsigned short bus;
        unsigned short sound;
        unsigned int id;
        const unsigned char *entry;
    };
    Request *request = (Request *)fn_801268AC();
    if (!request)
        return 1;

    request->flags = 1;
    if (*(const unsigned short *)(entry + 0x16) & 0x100)
        request->type = 1;
    else
        request->type = 2;
    request->value = state[0x2c];
    request->bus = bus;
    request->sound = sound;
    request->id = *(unsigned int *)(state + 8);
    request->entry = entry;
    fn_801267AC(state, request);
    return 0;
}

extern int fn_801C0D3C(void);
extern int fn_80120604(int handle, int command, int value);
extern int fn_801C0D64(int level);

int fn_801205AC(int handle, int command, int value)
{
    int level = fn_801C0D3C();
    int result = fn_80120604(handle, command, value);
    fn_801C0D64(level);
    return result;
}

extern void *fn_801268AC(void);

int fn_80120604(int handle, int command, int value)
{
    struct Request {
        unsigned short active;
        unsigned short index;
        unsigned char type;
        unsigned char pad05;
        unsigned short field06;
        unsigned char pad08[4];
        int handle;
        unsigned char pad10[4];
        unsigned short command;
        unsigned char pad16[5];
        unsigned char value1B, value1C, value1D, value1E, value1F, value20;
        unsigned char pad21;
        unsigned short value22, value24;
    };
    Request *request = (Request *)fn_801268AC();
    if (!request)
        return 1;

    request->active = 1;
    request->type = 3;
    request->field06 = 1;
    request->handle = handle;
    request->command = command;
    if (command == 2)
        request->value1B = value;
    if (command == 4)
        request->value1C = value;
    if (command == 8)
        request->value1D = value;
    if (command == 0x10)
        request->value1E = value;
    if (command == 0x20)
        request->value1F = value;
    if (command == 0x40)
        request->value20 = value;
    if (command == 0x80)
        request->value22 = value;
    if (command == 0x100)
        request->value24 = value;
    return 0;
}

extern int fn_80120748(unsigned int handle);

extern void *fn_8012658C(unsigned int handle);

int fn_801206C8(int handle)
{
    int level = fn_801C0D3C();
    int status = fn_80120748(handle);
    fn_801C0D64(level);
    int result;
    if (status >= 0) {
        level = fn_801C0D3C();
        void *entry = fn_8012658C(handle);
        fn_801C0D64(level);
        if (entry)
            result = 1;
        else
            result = 0;
    } else {
        result = -1;
    }
    return result;
}

extern struct SndSeq2RequestState_801209AC lbl_802D95C0;

extern void *fn_80126908(unsigned int bank, unsigned int id);

int fn_80120748(unsigned int id)
{
    struct BankState {
        unsigned char pad[0x18];
        unsigned int banks[2];
    };
    const BankState *state = (const BankState *)&lbl_802D95C0;
    if (fn_80126908(state->banks[0], id))
        return -1;
    if (fn_80126908(state->banks[1], id))
        return -1;
    return 0;
}

extern int fn_8012083C(int group, int sound);

extern void *fn_801265D4(int bank, int index);

int fn_801207B0(unsigned short group, int sound)
{
    int status;
    int level = fn_801C0D3C();
    int result = fn_8012083C(group, sound);
    fn_801C0D64(level);
    if (result >= 0) {
        level = fn_801C0D3C();
        void *entry = fn_801265D4(group, sound);
        fn_801C0D64(level);
        if (entry)
            status = 1;
        else
            status = 0;
    } else {
        status = -1;
    }
    return status;
}

extern struct SndSeq2RequestState_801209AC lbl_802D95C0;

extern void *fn_8012695C(unsigned int bank, int first, int second);

int fn_8012083C(int group, int sound)
{
    const unsigned char *state = (const unsigned char *)&lbl_802D95C0;
    unsigned int bank;

    __builtin_memcpy(&bank, state + 0x18, sizeof(bank));
    if (fn_8012695C(bank, group, sound))
        return -1;
    __builtin_memcpy(&bank, state + 0x1c, sizeof(bank));
    if (fn_8012695C(bank, group, sound))
        return -1;
    return 0;
}

extern int fn_801C0D3C(void);

extern int fn_801C0D64(int level);

extern int fn_80120900(unsigned short command, int handle, unsigned short value);

int fn_801208B0(int handle)
{
    int level = fn_801C0D3C();
    int result = fn_80120900(0, handle, 0);
    fn_801C0D64(level);
    return result;
}

int fn_80120900(unsigned short command, int id, unsigned short value)
{
    struct Request {
        unsigned short flags;
        unsigned short index;
        unsigned char type;
        unsigned char pad05;
        unsigned short command;
        unsigned char pad08[4];
        int id;
        unsigned char pad10[6];
        unsigned short value;
    };
    Request *request = (Request *)fn_801268AC();
    if (!request)
        return 1;

    request->flags = 1;
    request->type = 3;
    request->command = command;
    request->id = id;
    request->value = value;
    return 0;
}

extern int fn_801209AC(unsigned short request, unsigned short value);

int fn_80120964(void)
{
    int level = fn_801C0D3C();
    int result = fn_801209AC(0x100, 0);
    fn_801C0D64(level);
    return result;
}

struct SndSeq2RequestState_801209AC {
    unsigned char pad[0x20];
    unsigned short status;
    unsigned short field_22;
    unsigned short requests;
    unsigned short field_26;
    unsigned short field_28;
    unsigned short request_200_value;
};

extern struct SndSeq2RequestState_801209AC lbl_802D95C0;

int fn_801209AC(unsigned short request, unsigned short value)
{
    if (lbl_802D95C0.status & 0x10)
        return 1;
    if (request == 0x200)
        lbl_802D95C0.request_200_value = value;
    lbl_802D95C0.requests = request | lbl_802D95C0.requests;
    return 0;
}

extern int fn_801C0D3C(void);
extern int fn_801C0D64(int level);
extern void fn_80120A6C(int command, int value);

void fn_801209EC(void)
{
    int level = fn_801C0D3C();
    fn_80120A6C(1, 0);
    fn_801C0D64(level);
}

extern int fn_801C0D3C(void);

extern int fn_801C0D64(int level);

extern void fn_80120A6C(int command, int value);

void fn_80120A2C(void)
{
    int enabled = fn_801C0D3C();
    fn_80120A6C(2, 0);
    fn_801C0D64(enabled);
}

void fn_80120A6C(int command, int value)
{
    struct SndSeq2RequestState_801209AC *state = &lbl_802D95C0;
    if (state->status & 0x10)
        return;

    switch (command) {
    case 1:
        state->requests |= 1;
        state->field_22 |= 1;
        break;
    case 2:
        state->requests |= 2;
        break;
    case 4:
        state->field_28 = value;
        state->requests |= 4;
        state->field_22 |= 2;
        break;
    case 8:
        state->requests |= 8;
        break;
    }
}

extern void fn_80121D4C(void);

extern int fn_80126698(void *state);

extern void fn_80120B54(struct SndSeq2RequestState_801209AC *state);

extern void fn_80120ED4(struct SndSeq2RequestState_801209AC *state);

extern void fn_80122110(void);

void fn_80120B00(void)
{
    struct SndSeq2RequestState_801209AC *state = &lbl_802D95C0;

    fn_80121D4C();
    if (fn_80126698(state) == 0) {
        fn_80120B54(state);
        fn_80120ED4(state);
    }
    fn_80122110();
}

extern void fn_80120C30(struct SndSeq2RequestState_801209AC *state, int mode);
extern void fn_80120CBC(struct SndSeq2RequestState_801209AC *state);
extern void fn_80120D54(struct SndSeq2RequestState_801209AC *state);
extern void fn_80120DBC(struct SndSeq2RequestState_801209AC *state);
extern void fn_80120E34(struct SndSeq2RequestState_801209AC *state);
extern void fn_80120E84(struct SndSeq2RequestState_801209AC *state, int mode);

void fn_80120B54(struct SndSeq2RequestState_801209AC *state)
{
    if (state->requests & 0x100)
        fn_80120C30(state, 0);
    if (state->requests & 0x200)
        fn_80120C30(state, 1);
    if (state->requests & 1)
        fn_80120CBC(state);
    if (state->requests & 2)
        fn_80120D54(state);
    if (state->requests & 4)
        fn_80120DBC(state);
    if (state->requests & 8)
        fn_80120E34(state);
    if (state->requests & 0x10)
        fn_80120E84(state, 2);
    if (state->requests & 0x20)
        fn_80120E84(state, 3);
    state->requests = 0;
}

struct SoundLookupView {
    unsigned short flags;
    unsigned short unknown02;
    unsigned int handle;
    unsigned char unknown08[2];
    unsigned char type;
    unsigned char unknown0B[0x15];
};

struct SoundLookupEntry;

extern struct SoundLookupEntry lbl_802DB7B4[64];

extern void fn_80121E50(void *, int);

void fn_80120C30(struct SndSeq2RequestState_801209AC *state, int mode)
{
    SoundLookupView *entry = (SoundLookupView *)lbl_802DB7B4;
    SoundLookupView *last = entry + 63;
    do {
        if (entry->flags && entry->type == 1) {
            unsigned char *bytes = (unsigned char *)entry;
            int release = *(int *)(bytes + 0x10);
            if (mode == 1 && (short)state->request_200_value < release)
                release = (short)state->request_200_value;
            fn_80121E50(*(void **)(bytes + 0x14), release);
        }
        ++entry;
    } while ((int)entry <= (int)last);
}

extern struct SndSeq2Voice lbl_802DBFB4[64];

typedef unsigned int SndSeq2Word_80120CBC __attribute__((aligned(2)));

struct SndSeq2Playback_80120CBC {
    unsigned char pad00[0x146];
    unsigned short field146;
    unsigned char pad148[0x5e];
    unsigned short field1A6;
    unsigned char pad1A8[6];
    SndSeq2Word_80120CBC position;
    SndSeq2Word_80120CBC start;
};

struct SndSeq2VoiceView_80120CBC {
    unsigned short flags;
    unsigned char pad02[8];
    unsigned short updates;
    unsigned short options;
    unsigned char pad0E[2];
    const struct SndSeq2Playback_80120CBC *playback;
    unsigned short *linkedFlags;
    unsigned char pad18[0x64];
};

void fn_80120CBC(struct SndSeq2RequestState_801209AC *state)
{
    for (int i = 0; i < 64; ++i) {
        SndSeq2VoiceView_80120CBC *voice = &((SndSeq2VoiceView_80120CBC *)lbl_802DBFB4)[i];
        if (!voice->flags || (voice->flags & 4) || (voice->options & 1))
            continue;

        const SndSeq2Playback_80120CBC *playback = voice->playback;
        if (!playback->field146)
            continue;
        if (!playback->field1A6) {
            unsigned int start = playback->start;
            if (playback->position - start <= 800)
                continue;
        }

        voice->flags |= 8;
        voice->updates |= 0x20;
        if (voice->linkedFlags)
            *voice->linkedFlags |= 2;
    }
}

void fn_80120D54(SndSeq2RequestState_801209AC *state)
{
    SndSeq2VoiceView_80120CBC *voice = (SndSeq2VoiceView_80120CBC *)lbl_802DBFB4;
    for (int i = 0; i < 64; ++i, ++voice) {
        if (voice->flags && (voice->flags & 8)) {
            voice->flags &= ~8;
            voice->updates |= 0x40;
            if (voice->linkedFlags)
                *voice->linkedFlags &= ~2;
        }
    }
    state->field_22 &= ~1;
}

struct SndSeq2Voice {
    unsigned short flags;
    unsigned char pad02[8];
    unsigned short updates;
    unsigned char pad0C[0x70];
};

extern struct SndSeq2Voice lbl_802DBFB4[64];

struct SndSeq2ScaleState;
extern void fn_80121FBC(struct SndSeq2ScaleState *state);

void fn_80120DBC(struct SndSeq2RequestState_801209AC *state)
{
    struct SndSeq2Voice *voice = lbl_802DBFB4;
    do {
        unsigned int flags = voice->flags;
        if (flags == 0)
            continue;

        asm("" : "+r"(flags));
        if (flags & 4)
            continue;

        if (*(unsigned short *)voice->pad0C & 2)
            continue;

        asm volatile("" : "+r"(flags));
        voice->flags = flags | 0x10;
        voice->updates |= 1;
        fn_80121FBC((struct SndSeq2ScaleState *)voice);
    } while ((int)++voice <= (int)&lbl_802DBFB4[63]);
}

void fn_80120E34(struct SndSeq2RequestState_801209AC *state)
{
    struct SndSeq2Voice *voice = lbl_802DBFB4;
    for (int i = 0; i < 64; ++i, ++voice) {
        if (voice->flags != 0 && (voice->flags & 0x10)) {
            voice->flags &= ~0x10;
            voice->updates |= 1;
        }
    }
    state->field_22 &= ~2;
}

void fn_80120E84(SndSeq2RequestState_801209AC *state, int command)
{
    for (int i = 0; i < 64; ++i) {
        SndSeq2Voice *voice = &lbl_802DBFB4[i];
        if (voice->flags && !(voice->flags & 4)) {
            if (command == 2)
                voice->updates |= 2;
            else
                voice->updates |= 1;
        }
    }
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

struct SndSeq2DispatchRequest;

extern void fn_80120F74(void *entry);

extern void fn_80121238(struct SndSeq2DispatchRequest *request);

void fn_80120ED4(struct SndSeq2RequestState_801209AC *state)
{
    struct BankSelection {
        unsigned char pad[0x18];
        unsigned int writeBank;
        unsigned int readBank;
    };
    BankSelection *banks = (BankSelection *)state;
    for (int i = 0; i < 64; ++i) {
        SoundBankLookupEntry *entry = &lbl_802DA3B4[banks->readBank][i];
        if (entry->flags != 0) {
            if (entry->type == 3)
                fn_80120F74(entry);
            else
                fn_80121238((struct SndSeq2DispatchRequest *)entry);
            entry->flags = 0;
        }
    }
    banks->writeBank ^= 1;
    banks->readBank ^= 1;
}

extern void fn_80120FA8(void *);
extern void fn_80121018(void *);

void fn_80120F74(void *entry)
{
    if (((unsigned short *)entry)[3] == 0)
        fn_80120FA8(entry);
    else
        fn_80121018(entry);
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
struct SoundVoiceRecord;
extern void fn_80126248(SoundVoiceRecord *record);

void fn_80120FA8(void *request)
{
    for (int i = 0; i < 64; ++i) {
        SoundLookupEntry *entry = &lbl_802DB7B4[i];
        if (entry->flags && entry->handle == ((unsigned int *)request)[3] && entry->type == 1)
            fn_80126248((SoundVoiceRecord *)entry);
    }
}

typedef void (*SndSeq2UpdateHandler)(void *voice, void *request, int mask);
extern SndSeq2UpdateHandler lbl_8023B824[];

void fn_80121018(void *request)
{
    struct UpdateRequest {
        unsigned char pad00[0x0c];
        unsigned int handle;
        unsigned char pad10[4];
        unsigned short mask;
    };
    const UpdateRequest *update = (const UpdateRequest *)request;

    for (int i = 0; i < 64; ++i) {
        SoundLookupEntry *entry = &lbl_802DB7B4[i];
        if (entry->flags && entry->handle == update->handle && entry->type == 1) {
            void *voice;
            __builtin_memcpy(&voice, (const unsigned char *)entry + 0x14, sizeof(voice));
            if (voice) {
                unsigned short mask = 2;
                for (int j = 1; j <= 8; ++j, mask <<= 1) {
                    if (update->mask & mask)
                        lbl_8023B824[j](voice, request, mask);
                }
            }
        }
    }
}

void fn_801210E0(unsigned char *voice, const unsigned char *request, int mode)
{
    if (mode == 2)
        voice[0x76] = request[0x1b];
    else
        voice[0x77] = request[0x1c];
    *(unsigned short *)(voice + 0xa) |= 2;
}

typedef struct SndSeq2110CState {
    unsigned char pad00[0x0a];
    unsigned short flags;
    unsigned char pad0c[0x40];
    short value4c;
    short value4e;
    short value50;
    short value52;
} SndSeq2110CState;

typedef struct SndSeq2110CParams {
    unsigned char pad00[0x1d];
    signed char value1d;
    signed char value1e;
} SndSeq2110CParams;

void fn_8012110C(SndSeq2110CState *state, const SndSeq2110CParams *params, int mode)
{
    if (mode == 8) {
        int value = params->value1d * 256;
        state->value4c = value;
        state->value50 = value;
    } else {
        int value = params->value1e * 256;
        state->value4e = value;
        state->value52 = value;
    }
    state->flags |= 1;
}

struct Seq21150State {
    unsigned char pad00[0xA];
    unsigned short flags;
    unsigned char pad0C[0x6D];
    unsigned char value79;
    unsigned char value7A;
};

struct Seq21150Params {
    unsigned char pad00[0x1F];
    unsigned char value1F;
    unsigned char value20;
};

void fn_80121150(Seq21150State *state, const Seq21150Params *params, int command)
{
    if (command == 0x20) {
        unsigned short flags = state->flags;
        unsigned char value = params->value1F;
        state->value79 = value;
        state->flags = flags | 4;
    } else {
        unsigned short flags = state->flags;
        unsigned char value = params->value20;
        state->value7A = value;
        state->flags = flags | 8;
    }
}

struct SeqPitchState {
    unsigned char pad00[0xA];
    unsigned short updates;
    unsigned char pad0C[0x64];
    short basePitch;
    short pitchOffset;
    short outputPitch;
};

struct SeqPitchParams {
    unsigned char pad00[0x22];
    short pitchDelta;
    short pitchOffset;
};

extern const char lbl_802052C8[];

extern const char lbl_802052E4[];

extern void debug_printf(const char *format, ...);

void fn_80121188(SeqPitchState *state, const SeqPitchParams *params, int command)
{
    if (command == 0x80)
        state->basePitch += params->pitchDelta;
    else
        state->pitchOffset = params->pitchOffset;

    state->outputPitch = state->basePitch + state->pitchOffset;
    if (state->outputPitch > 2400) {
        debug_printf(lbl_802052C8, state->outputPitch);
        state->outputPitch = 2400;
    }
    if (state->outputPitch < -2400) {
        debug_printf(lbl_802052E4, state->outputPitch);
        state->outputPitch = -2400;
    }
    state->updates |= 0x10;
}

typedef struct SoundLinkBank {
    unsigned int word0;
    unsigned char *entries;
    void *data;
    unsigned char unknown[0x14];
} SoundLinkBank;

struct SndSeq2DispatchRequest {
    unsigned char unknown00[8];
    unsigned short bank;
    unsigned short index;
};

extern SoundLinkBank lbl_802DDEB4[];
extern void fn_801239F8(SoundLinkBank *bank, unsigned char *entry, SndSeq2DispatchRequest *request);
extern void fn_80121294(SoundLinkBank *bank, unsigned char *entry, SndSeq2DispatchRequest *request);

void fn_80121238(SndSeq2DispatchRequest *request)
{
    SoundLinkBank *bank = &lbl_802DDEB4[request->bank];
    unsigned char *entry = bank->entries;
    entry += request->index * 24;

    if (*(unsigned short *)(entry + 0x16) & 4)
        fn_801239F8(bank, entry, request);
    else
        fn_80121294(bank, entry, request);
}

struct Seq2VoiceLink;

struct Seq2VoiceState;

struct Seq2VoiceParams;

struct SDKVoiceCallbackInput;

struct Seq2PlaybackVoice {
    unsigned char pad00[9];
    unsigned char value09;
    unsigned char pad0A[6];
    unsigned char *axVoice;
    unsigned char pad14[4];
    unsigned int bankValue;
    void *bankData;
    unsigned char *entry;
    unsigned char pad24[0x1C];
    int volume;
    int auxA;
    int auxB;
    unsigned char pad4C[0x18];
    int releaseMode;
    unsigned char pad68[0xE];
    signed char pan;
    unsigned char pad77;
    signed char span;
};

extern SoundVoiceRecord *fn_801263E4(void *state, int priority);

extern SndSeq2Voice *fn_80121CEC(void);

extern void fn_80121C04(SDKVoiceCallbackInput *voice);

extern unsigned char *fn_801D3884(unsigned int priority, void (*callback)(SDKVoiceCallbackInput *), void *userContext);

extern void fn_80121404(Seq2VoiceLink *link, Seq2VoiceState *voice, const Seq2VoiceParams *params, int index);

extern void fn_80121470(struct Seq2BankPointers *state, const unsigned short *entry);

extern void fn_80121508(struct Seq2EnvelopeVoice *voice);

extern void fn_80121648(struct Seq2LevelState *state, const SndSeq2110CParams *request, const signed char *entry);

extern void fn_80121750(unsigned char *state, const unsigned char *request, const unsigned char *entry);

extern void fn_801217C4(struct Seq2AuxState *state, const Seq21150Params *params, const unsigned char *entry);

extern void fn_8012185C(unsigned char *voice, const unsigned char *request, unsigned char *entry);

extern void fn_801218F8(struct Seq2SampleVoice *state, const SndSeq2DispatchRequest *request);

extern void fn_801DA0B4(void *voice, unsigned int mode, int volume, int auxA, int auxB, unsigned int pan, unsigned int span, int fader);

extern void fn_801D5E34(void *voice, unsigned short active);

void fn_80121294(SoundLinkBank *bank, unsigned char *entry, SndSeq2DispatchRequest *request)
{
    const unsigned char *params = (const unsigned char *)request;
    int priority = (signed char)params[0x1A] >= 0
        ? (signed char)params[0x1A] : (signed char)entry[4];
    SoundVoiceRecord *record = fn_801263E4(entry, priority);
    if (!record)
        return;

    Seq2PlaybackVoice *voice = (Seq2PlaybackVoice *)fn_80121CEC();
    if (!voice)
        return;
    voice->axVoice = fn_801D3884(30, fn_80121C04, 0);
    if (!voice->axVoice)
        return;

    fn_80121404((Seq2VoiceLink *)record, (Seq2VoiceState *)voice,
                (const Seq2VoiceParams *)params, priority);
    if (*(unsigned short *)(entry + 0x16) & 1)
        voice->value09 = 0;
    else
        voice->value09 = 1;
    voice->bankValue = *(unsigned int *)(bank->unknown + 4);
    voice->bankData = bank->data;
    voice->entry = entry;

    unsigned char *state = (unsigned char *)voice;
    fn_80121470((Seq2BankPointers *)state, (const unsigned short *)entry);
    fn_80121508((Seq2EnvelopeVoice *)state);
    fn_80121648((Seq2LevelState *)state, (const SndSeq2110CParams *)params, (const signed char *)entry);
    fn_80121750(state, params, entry);
    fn_801217C4((Seq2AuxState *)state, (const Seq21150Params *)params, entry);
    fn_8012185C(state, params, entry);
    fn_801218F8((Seq2SampleVoice *)state, request);
    *(int *)((unsigned char *)record + 0x10) = voice->releaseMode;
    fn_801DA0B4(voice->axVoice, 0, voice->volume, voice->auxA, voice->auxB,
                voice->pan, voice->span, 0);
    fn_801D5E34(voice->axVoice, 1);
}

struct Seq2VoiceState;

struct Seq2VoiceLink {
    unsigned short active;
    unsigned char pad02[2];
    unsigned int value04;
    unsigned char value08;
    unsigned char type;
    unsigned char enabled;
    unsigned char pad0B;
    unsigned int value0C;
    unsigned int value10;
    Seq2VoiceState *voice;
    unsigned short value18;
    unsigned short value1A;
    signed char index;
};

struct Seq2VoiceState {
    unsigned short active;
    unsigned char pad02[2];
    unsigned int value04;
    unsigned char value08;
    unsigned char value09;
    unsigned short flags;
    unsigned short value0C;
    unsigned char pad0E[6];
    Seq2VoiceLink *link;
};

struct Seq2VoiceParams {
    unsigned char pad00[5];
    unsigned char value05;
    unsigned char pad06[2];
    unsigned short value08;
    unsigned short value0A;
    unsigned int value0C;
    unsigned char pad10[0x16];
    unsigned short value26;
};

void fn_80121404(Seq2VoiceLink *link, Seq2VoiceState *voice, const Seq2VoiceParams *params, int index)
{
    link->active = 1;
    link->value04 = params->value0C;
    link->value08 = params->value05;
    link->type = 2;
    link->enabled = 1;
    link->value0C = 0;
    link->voice = voice;
    link->value18 = params->value08;
    link->value1A = params->value0A;
    link->index = index;

    voice->active = 1;
    voice->value04 = params->value0C;
    voice->value08 = params->value05;
    voice->flags = 0;
    voice->value0C = params->value26;
    voice->link = link;
}

struct Seq2BankHeader {
    unsigned int unknown00;
    unsigned int lookupOffset;
    unsigned int recordOffset;
    unsigned int parameterOffset;
    unsigned int waveOffset;
    unsigned int sampleOffset;
};

struct Seq2BankRecord {
    unsigned char unknown00[0x10];
    unsigned int parameterIndex;
    unsigned int waveIndex;
};

struct Seq2WaveRecord {
    unsigned char unknown00[0x0c];
    unsigned short sampleIndex;
    unsigned short unknown0e;
};

struct Seq2BankPointers {
    unsigned char unknown00[0x1c];
    Seq2BankHeader *bank;
    unsigned char *entry;
    Seq2BankHeader *header;
    unsigned char *lookup;
    Seq2BankRecord *record;
    unsigned char *parameters;
    Seq2WaveRecord *wave;
    unsigned char *sample;
};

void fn_80121470(Seq2BankPointers *state, const unsigned short *entry)
{
    unsigned short index = *entry;
    unsigned int slotOffset = (index & 0xff) * 2;
    Seq2BankHeader *header = state->bank;
    unsigned char *base = (unsigned char *)header;
    state->header = header;
    state->lookup = base + header->lookupOffset + (index & 0xff00);
    state->record = (Seq2BankRecord *)(base + header->recordOffset);
    state->record += *(unsigned short *)(state->lookup + slotOffset);
    state->parameters = base + header->parameterOffset;
    state->parameters += state->record->parameterIndex * 0x50;
    state->wave = (Seq2WaveRecord *)(base + header->waveOffset);
    state->wave += state->record->waveIndex;
    state->sample = base + header->sampleOffset;
    state->sample += state->wave->sampleIndex * 0x2e;
}

struct Seq2EnvelopeParams {
    unsigned char pad00[0x18];
    int attackTime;
    unsigned char pad1C[8];
    int rate;
};

struct Seq2EnvelopeVoice {
    unsigned short flags;
    unsigned char pad02[7];
    unsigned char mode;
    unsigned char pad0A[0x26];
    const Seq2EnvelopeParams *params;
    unsigned char pad34[0x2C];
    unsigned int ticks;
    int rate;
    short level;
    short target;
    short step;
    short phase;
};

extern double func_801B45C0(double base, double exponent);

void fn_80121508(Seq2EnvelopeVoice *voice)
{
    voice->ticks = 0;
    voice->rate = 1;
    voice->target = voice->level = 0x7f00;
    voice->phase = voice->step = 0;
    if (voice->mode == 1) {
        const Seq2EnvelopeParams *params = voice->params;
        voice->rate = -0x3c00000 / params->rate;
        if (params->attackTime != (-2147483647 - 1)) {
            unsigned int duration = (unsigned int)(func_801B45C0(2.0, params->attackTime / 78643200.0) * 1000.0);
            voice->ticks = duration >= 5 ? duration / 5 : 1;
            voice->level = 0;
            voice->step = voice->target / voice->ticks;
            voice->flags |= 2;
        }
    }
}

struct Seq2LevelRecord {
    unsigned char pad00[4];
    int level;
};

struct Seq2LevelState {
    unsigned short flags;
    unsigned char pad02[0x0a];
    unsigned short options;
    unsigned char pad0e[0x1e];
    const Seq2LevelRecord *record;
    unsigned char pad30[0x1c];
    unsigned short value4c;
    unsigned short value4e;
    unsigned short value50;
    unsigned short value52;
};

extern unsigned short lbl_802D95E2[];

extern int fn_80125FB0(int value);

extern void fn_80121F50(struct Seq2ValueState_80121F50 *state);

extern void fn_80122018(struct SndSeq2VoiceLevel *state);

void fn_80121648(Seq2LevelState *state, const SndSeq2110CParams *request,
                 const signed char *entry)
{
    if (!(request->value1d & 0x80))
        state->value4c = request->value1d;
    else if (!(entry[6] & 0x80))
        state->value4c = entry[6];
    else
        state->value4c = fn_80125FB0(state->record->level / 65536);

    if (!(request->value1e & 0x80))
        state->value4e = request->value1e;
    else if (!(entry[0x12] & 0x80))
        state->value4e = entry[0x12];
    else
        state->value4e = state->value4c;

    state->value4c *= 256;
    state->value4e *= 256;
    state->value50 = state->value4c;
    state->value52 = state->value4e;

    if ((lbl_802D95E2[0] & 2) && !(state->options & 2)) {
        state->flags |= 0x10;
        fn_80121FBC((SndSeq2ScaleState *)state);
    }
    fn_80121F50((Seq2ValueState_80121F50 *)state);
    fn_80122018((SndSeq2VoiceLevel *)state);
}

extern void fn_801220D0(unsigned char *state);

void fn_80121750(unsigned char *state, const unsigned char *request,
                 const unsigned char *entry)
{
    unsigned char value = request[0x1b];
    if (value & 0x80) {
        value = entry[5];
        if (value & 0x80)
            value = (*(unsigned char **)(state + 0x30))[0x4f];
    }
    state[0x76] = value;

    if (!(request[0x1c] & 0x80))
        state[0x77] = request[0x1c];
    else if (!(entry[0x11] & 0x80))
        state[0x77] = entry[0x11];
    else
        state[0x77] = 0x7f;

    fn_801220D0(state);
}

struct Seq2AuxState {
    unsigned char pad00[0x44];
    int auxALevel;
    int auxBLevel;
    unsigned char pad4C[0x2D];
    signed char auxA;
    signed char auxB;
};

extern int fn_80125F9C(int index);

void fn_801217C4(Seq2AuxState *state, const Seq21150Params *params, const unsigned char *entry)
{
    if (!(params->value1F & 0x80))
        state->auxA = params->value1F;
    else if (!(entry[7] & 0x80))
        state->auxA = entry[7];
    else
        state->auxA = 0;

    if (!(params->value20 & 0x80))
        state->auxB = params->value20;
    else if (!(entry[8] & 0x80))
        state->auxB = entry[8];
    else
        state->auxB = 0;

    state->auxALevel = fn_80125F9C(state->auxA);
    state->auxBLevel = fn_80125F9C(state->auxB);
}

extern short fn_8012608C(void *state);

void fn_8012185C(unsigned char *voice, const unsigned char *request, unsigned char *entry)
{
    const unsigned char *tuning = *(const unsigned char **)(voice + 0x2c);
    const unsigned short *sample = *(const unsigned short **)(voice + 0x34);
    *(float *)(voice + 0x3c) = sample[1];

    int pitch = (entry[1] - tuning[0]) * 100;
    pitch += *(const short *)(tuning + 2);
    pitch += fn_8012608C(entry);
    pitch += *(const short *)(request + 0x22);
    *(short *)(voice + 0x70) = pitch;

    int offset = *(const unsigned short *)(request + 0x24);
    *(short *)(voice + 0x72) = offset;
    pitch += offset;
    *(short *)(voice + 0x74) = pitch;
}

struct Seq2LoopRegion {
    unsigned char pad00[8];
    unsigned int start, length;
};

struct Seq2SampleBounds {
    unsigned int field00, offset, length;
};

struct Seq2AdpcmHeader {
    unsigned short coefficients[8][2];
    unsigned short gain, predictor, yn1, yn2;
    unsigned short loopPredictor, loopYn1, loopYn2;
};

struct Seq2SampleVoice {
    unsigned char pad00[0x10];
    void *voice;
    unsigned char pad14[4];
    unsigned int base;
    unsigned char pad1c[0x10];
    Seq2LoopRegion *region;
    unsigned char pad30[4];
    Seq2SampleBounds *sample;
    Seq2AdpcmHeader *adpcm;
    float rate;
    unsigned char pad40[0x34];
    short pitch;
};

extern unsigned int lbl_802D95CC __attribute__((section(".bss")));

extern const char lbl_80205330[], lbl_80205348[];

extern void debug_printf(const char *, ...);

extern double func_801B45C0(double, double);

extern void fn_801D6374(void *, unsigned short *);

extern void fn_801D5F9C(void *, const unsigned int *);

extern void fn_801D61A0(void *, const unsigned int *);

extern void fn_801D6244(void *, const unsigned short *);

extern void fn_801D5D70(void *, unsigned int);

void fn_801218F8(Seq2SampleVoice *state, const SndSeq2DispatchRequest *request)
{
    union {
        struct {
            unsigned short looping, format;
            unsigned short loopHi, loopLo, endHi, endLo, currentHi, currentLo;
        } fields;
        unsigned int words[4];
    } address;
    unsigned short src[7];
    union {
        struct {
            unsigned short coefficients[8][2];
            unsigned short gain, predictor, yn1, yn2;
        } fields;
        unsigned int words[10];
    } adpcm;
    unsigned short loopState[3];

    Seq2AdpcmHeader *header = state->adpcm;
    unsigned int loop, end;
    Seq2LoopRegion *region = state->region;
    unsigned int base = state->base * 2 + state->sample->offset;
    base += 2;

    if (region->length == 0) {
        unsigned int samples = state->sample->length;
        loop = lbl_802D95CC * 2 + 2;
        end = base + ((samples / 14) * 16 + samples % 14);
        address.fields.looping = 0;
        address.fields.format = 0;
    } else {
        unsigned int first = region->start;
        unsigned int last = first + region->length;
        loop = base + ((first / 14) * 16 + first % 14);
        end = base + ((last / 14) * 16 + last % 14);
        address.fields.looping = 1;
        address.fields.format = 0;
        loopState[0] = header->loopPredictor;
        loopState[1] = header->loopYn1;
        loopState[2] = header->loopYn2;
        fn_801D6374(state->voice, loopState);
    }

    address.fields.loopHi = loop >> 16;
    address.fields.loopLo = loop;
    address.fields.endHi = end >> 16;
    address.fields.endLo = end;
    address.fields.currentHi = base >> 16;
    address.fields.currentLo = base;

    adpcm.fields.coefficients[0][0] = header->coefficients[0][0];
    adpcm.fields.coefficients[1][0] = header->coefficients[1][0];
    adpcm.fields.coefficients[2][0] = header->coefficients[2][0];
    adpcm.fields.coefficients[3][0] = header->coefficients[3][0];
    adpcm.fields.coefficients[4][0] = header->coefficients[4][0];
    adpcm.fields.coefficients[5][0] = header->coefficients[5][0];
    adpcm.fields.coefficients[6][0] = header->coefficients[6][0];
    adpcm.fields.coefficients[7][0] = header->coefficients[7][0];
    adpcm.fields.coefficients[0][1] = header->coefficients[0][1];
    adpcm.fields.coefficients[1][1] = header->coefficients[1][1];
    adpcm.fields.coefficients[2][1] = header->coefficients[2][1];
    adpcm.fields.coefficients[3][1] = header->coefficients[3][1];
    adpcm.fields.coefficients[4][1] = header->coefficients[4][1];
    adpcm.fields.coefficients[5][1] = header->coefficients[5][1];
    adpcm.fields.coefficients[6][1] = header->coefficients[6][1];
    adpcm.fields.coefficients[7][1] = header->coefficients[7][1];
    adpcm.fields.gain = header->gain;
    adpcm.fields.predictor = header->predictor;
    adpcm.fields.yn1 = header->yn1;
    adpcm.fields.yn2 = header->yn2;

    float pitchScale = (float)func_801B45C0(2.0, state->pitch / 1200.0);
    unsigned int ratio = (unsigned int)((state->rate * pitchScale / 32000.0f) * 65536.0);
    if (ratio > 0x40000) {
        debug_printf(lbl_80205330);
        debug_printf(lbl_80205348, request->bank, request->index);
        ratio = 0x40000;
    }
    src[0] = ratio >> 16;
    src[1] = ratio;
    src[2] = 0;
    src[3] = 0;
    src[4] = 0;
    src[5] = 0;
    src[6] = 0;

    fn_801D5F9C(state->voice, address.words);
    fn_801D61A0(state->voice, adpcm.words);
    fn_801D6244(state->voice, src);
    fn_801D5D70(state->voice, 1);
}

struct SndSeq2CleanupLink {
    unsigned short flags;
    unsigned char pad02[0x12];
    SndSeq2Voice *voice;
};

struct SndSeq2VoiceBinding {
    unsigned short flags;
    unsigned char pad02[0xe];
    void *handle;
    SndSeq2CleanupLink *link;
};

extern void fn_801DAF30(void *voice);

void fn_80121C04(struct SDKVoiceCallbackInput *handle)
{
    int level = fn_801C0D3C();
    for (unsigned i = 0; i < 64; ++i) {
        SndSeq2Voice *voice = &lbl_802DBFB4[i];
        SndSeq2VoiceBinding *binding = (SndSeq2VoiceBinding *)voice;
        if (handle == binding->handle) {
            fn_801DAF30(handle);
            SndSeq2CleanupLink *link = binding->link;
            if (link) {
                link->flags = 0;
                link->voice = 0;
            }
            binding->flags = 0;
            binding->link = 0;
            binding->handle = 0;
            break;
        }
    }
    fn_801C0D64(level);
}

void fn_80121CA4(void)
{
    for (unsigned int i = 0; i < 64; ++i) {
        unsigned char *record = (unsigned char *)&lbl_802DBFB4[i];
        unsigned char *dst = record;
        for (int j = 0; j < 0x7c; ++j)
            *dst++ = 0;
        *(unsigned short *)(record + 2) = i;
    }
}

extern const char lbl_80205398[];

SndSeq2Voice *fn_80121CEC(void)
{
    for (int i = 0; i < 64; ++i) {
        if (lbl_802DBFB4[i].flags == 0) {
            return &lbl_802DBFB4[i];
        }
    }
    debug_printf(lbl_80205398);
    return 0;
}

extern void fn_80121DE0(struct SndSeq2Voice *voice);

void fn_80121D4C(void)
{
    for (int i = 0; i < 64; ++i) {
        struct SndSeq2Voice *voice = &lbl_802DBFB4[i];
        if (voice->flags)
            fn_80121DE0(voice);
    }
    for (int i = 0; i < 64; ++i) {
        SoundLookupEntry *entry = &lbl_802DB7B4[i];
        if (entry->flags) {
            unsigned int ticks;
            /* The 32-bit counter at offset 0x0C lies inside the byte array. */
            __builtin_memcpy(&ticks, &entry->unknown0B[1], sizeof(ticks));
            if (ticks != (unsigned int)-1) {
                ++ticks;
                __builtin_memcpy(&entry->unknown0B[1], &ticks, sizeof(ticks));
            }
        }
    }
}

struct SndSeq2VoiceLink {
    unsigned short flags;
    unsigned char pad02[0x12];
    SndSeq2Voice *voice;
};

extern void fn_801DAF30(void *voice);

extern void fn_801D3804(void *voice);

void fn_80121DE0(SndSeq2Voice *voice)
{
    if (voice->flags & 8)
        return;

    unsigned char *&axVoice = *(unsigned char **)(voice->pad0C + 4);
    if (*(unsigned short *)(axVoice + 0x146) != 0)
        return;

    fn_801DAF30(axVoice);
    fn_801D3804(axVoice);
    SndSeq2VoiceLink *link = *(SndSeq2VoiceLink **)(voice->pad0C + 8);
    if (link) {
        link->flags = 0;
        link->voice = 0;
    }
    voice->flags = 0;
    *(SndSeq2VoiceLink **)(voice->pad0C + 8) = 0;
    axVoice = 0;
}

struct SndSeq2ReleaseVoice {
    unsigned short flags;
    unsigned char pad02[0x0e];
    void *axVoice;
    SndSeq2VoiceLink *link;
    unsigned char pad18[0x4c];
    int duration;
    short level;
    short target;
    short step;
    short progress;
};

extern void fn_801D39F8(void *voice, unsigned int priority);

void fn_80121E50(void *state, int duration)
{
    SndSeq2ReleaseVoice *voice = (SndSeq2ReleaseVoice *)state;
    if (!voice)
        return;

    short delta = -voice->level;
    voice->target = 0;
    voice->duration = duration;
    voice->step = delta / duration;
    if (voice->step == 0)
        voice->step = delta > 0 ? 1 : -1;
    voice->progress = 0;
    fn_801D39F8(voice->axVoice, 1);

    SndSeq2VoiceLink *link = voice->link;
    if (link) {
        link->flags = 0;
        link->voice = 0;
    }
    voice->link = 0;
    voice->flags = (voice->flags & ~0xa) | 4;
}

extern int fn_8012272C(void);

int fn_80121F00(void *state)
{
    if (fn_8012272C() != 2)
        return 0;
    int active = 0;
    if (((unsigned char *)state)[8])
        active = 1;
    return active;
}

extern int fn_80121F00(void *state);

struct Seq2ValueState_80121F50 {
    unsigned short flags;
    unsigned char pad02[0x4a];
    unsigned short value4C;
    unsigned short value4E;
    unsigned char pad50[4];
    unsigned short value54;
    unsigned short value56;
    short selectedValue;
};

void fn_80121F50(Seq2ValueState_80121F50 *state)
{
    unsigned short value;
    if (fn_80121F00(state) == 1) {
        value = (state->flags & 0x10) ? state->value56 : state->value4E;
    } else {
        value = (state->flags & 0x10) ? state->value54 : state->value4C;
    }
    state->selectedValue = value;
}

struct SndSeq2ScaleState {
    unsigned char pad[0x50];
    short input50;
    short input52;
    short scaled54;
    short scaled56;
};

void fn_80121FBC(SndSeq2ScaleState *state)
{
    int first = state->input50;
    int second = state->input52;

    state->scaled54 = lbl_802D95C0.field_28 * (first / 127);
    state->scaled56 = lbl_802D95C0.field_28 * (second / 127);
}

extern int fn_80125F9C(int index);

struct SndSeq2LevelControl {
    SndSeq2RequestState_801209AC requests;
    unsigned char pad2C[4];
    short master;
    unsigned char pad32[2];
    short sequence;
};

struct SndSeq2VoiceLevel {
    unsigned char pad00[0x40];
    int output;
    unsigned char pad44[0x14];
    short selected;
    short scaled;
    unsigned char pad5C[0x0c];
    short envelope;
};

void fn_80122018(SndSeq2VoiceLevel *voice)
{
    const SndSeq2LevelControl *control = (const SndSeq2LevelControl *)&lbl_802D95C0;
    voice->scaled = (control->master / 127) * (control->sequence >> 8);
    voice->scaled = (voice->scaled / 127) * (voice->selected >> 8);
    voice->scaled = (voice->scaled / 127) * (voice->envelope >> 8);
    voice->output = fn_80125F9C(voice->scaled >> 8);
}

extern int fn_80121F00(void *state);

void fn_801220D0(unsigned char *state)
{
    int active = fn_80121F00(state);
    unsigned int value = 0x7f;
    if (active == 1)
        value = state[0x77];
    state[0x78] = value;
}

extern void fn_80122168(SndSeq2Voice *voice);

extern void fn_8012221C(SndSeq2Voice *voice);

void fn_80122110(void)
{
    SndSeq2Voice *voice = lbl_802DBFB4;
    SndSeq2Voice *last = &lbl_802DBFB4[63];

    do {
        if (voice->flags != 0) {
            /* Keep argument setup inside the active-voice branch. */
            asm("" : "+r"(voice));
            fn_80122168(voice);
            fn_8012221C(voice);
        }
        ++voice;
    } while ((int)voice <= (int)last);
}

struct SndSeq2VoiceRamp {
    unsigned short flags;
    unsigned char pad02[8];
    unsigned short updates;
    unsigned char pad0C[4];
    unsigned char *axVoice;
    unsigned char pad14[0x54];
    short current;
    short target;
    short step;
    unsigned short ticks;
};

extern void fn_801D5E34(void *voice, unsigned short active);

void fn_80122168(SndSeq2Voice *voice)
{
    SndSeq2VoiceRamp *ramp = (SndSeq2VoiceRamp *)voice;
    if (!(ramp->flags & 6))
        return;
    unsigned char *axVoice = ramp->axVoice;
    if (*(unsigned short *)(axVoice + 0x146) == 0)
        return;

    int current = ramp->current;
    int target = ramp->target;
    if (current == target) {
        if (ramp->flags & 2)
            ramp->flags &= ~2;
        else
            fn_801D5E34(axVoice, 0);
    } else {
        int step = ramp->step;
        int value = current + step;
        if (step > 0) {
            if (value > target)
                value = target;
        } else {
            if (value < target)
                value = target;
        }
        ramp->current = value;
        ++ramp->ticks;
        ramp->updates |= 1;
    }
}

extern void fn_80121F50(Seq2ValueState_80121F50 *state);

extern void fn_80122018(SndSeq2VoiceLevel *state);

extern void fn_80122374(struct Seq2PitchState *state);

extern void fn_801DAF50(void *voice, unsigned int volume);

extern void fn_801DAF78(void *voice, unsigned int value);

extern void fn_801DAFA0(void *voice, int value);

extern void fn_801DAFD4(void *voice, int pan);

extern void fn_801DB040(void *voice, int value);

struct Seq2VoiceMixState {
    unsigned char pad00[0x10];
    unsigned char *voice;
    unsigned char pad14[0x2c];
    int volume;
    int auxA;
    int auxB;
    unsigned char pad4C[0x2a];
    signed char pan;
    unsigned char pad77;
    signed char span;
    signed char auxAIndex;
    signed char auxBIndex;
};

void fn_8012221C(SndSeq2Voice *state)
{
    Seq2VoiceMixState *mix = (Seq2VoiceMixState *)state;

    if (state->updates & 0x20) {
        mix->volume = fn_80125F9C(0);
        fn_801DAF50(mix->voice, mix->volume);
        fn_801D5E34(mix->voice, 0);
    }
    if (state->updates & 0x40) {
        state->updates |= 1;
        fn_801D5E34(mix->voice, 1);
    }
    if (state->updates & 1) {
        fn_80121F50((Seq2ValueState_80121F50 *)state);
        fn_80122018((SndSeq2VoiceLevel *)state);
        if (*(unsigned short *)(mix->voice + 0x146))
            fn_801DAF50(mix->voice, mix->volume);
    }
    if (state->updates & 2) {
        fn_801220D0((unsigned char *)state);
        fn_801DAFD4(mix->voice, mix->pan);
        fn_801DB040(mix->voice, mix->span);
    }
    if (state->updates & 4) {
        mix->auxA = fn_80125F9C(mix->auxAIndex);
        fn_801DAF78(mix->voice, mix->auxA);
    }
    if (state->updates & 8) {
        mix->auxB = fn_80125F9C(mix->auxBIndex);
        fn_801DAFA0(mix->voice, mix->auxB);
    }
    if (state->updates & 0x10)
        fn_80122374((Seq2PitchState *)state);
    state->updates = 0;
}

struct Seq2PitchState {
    unsigned char pad00[0x10];
    void *voice;
    unsigned char pad14[0x28];
    float sampleRate;
    unsigned char pad40[0x34];
    short pitchCents;
};

extern double func_801B45C0(double base, double exponent);

extern void debug_printf(const char *format, ...);

extern const char lbl_802053B4[];

extern void fn_801D62DC(void *voice, float ratio);

void fn_80122374(Seq2PitchState *state)
{
    float pitchScale = (float)func_801B45C0(2.0, state->pitchCents / 1200.0);
    double ratio = state->sampleRate * pitchScale / 32000.0f;
    if ((unsigned int)(ratio * 65536.0) > 0x40000)
        debug_printf(lbl_802053B4);
    fn_801D62DC(state->voice, (float)ratio);
}

extern void fn_801D1298(unsigned char *stack);
extern void fn_801D35A8(void);
extern void fn_801D9FDC(void);
extern void fn_801DC150(void);
extern void fn_801DCBDC(void);
extern void fn_801DF7FC(void);
extern void fn_801224C8(void);
extern void fn_801226DC(void);
extern void *fn_80122610(unsigned int size);
extern void fn_80122650(void *ptr);
extern void fn_8012267C(void);
extern void fn_801D8FDC(void *(*alloc)(unsigned int), void (*free)(void *));
extern void fn_801D4CE8(void (*callback)(void));

void fn_80122468(void)
{
    fn_801D1298(0);
    fn_801D35A8();
    fn_801D9FDC();
    fn_801DC150();
    fn_801DCBDC();
    fn_801DF7FC();
    fn_801224C8();
    fn_801226DC();
    fn_801D8FDC(fn_80122610, fn_80122650);
    fn_801D4CE8(fn_8012267C);
}

extern unsigned int ARGetBaseAddress(void);
extern const char lbl_80205400[];
extern void debug_printf(const char *format, ...);
extern void fn_80122574(void);
extern void fn_80126740(void);
extern void fn_8011FD08(void);
extern void fn_80121CA4(void);
extern void fn_801261E4(void);
extern void fn_8012371C(void);
extern void fn_80125A00(void);
extern void fn_80126138(void);

void fn_801224C8(void)
{
    struct InitState {
        unsigned char pad00[0x0c];
        unsigned int aramBase;
        unsigned int aramStart;
        unsigned int pad14;
        unsigned int banks[2];
        unsigned char pad20[6];
        unsigned short field26;
        unsigned char pad28[0x7c];
    };
    unsigned char *byte = (unsigned char *)&lbl_802D95C0;
    for (int i = 0; i < sizeof(InitState); ++i)
        *byte++ = 0;

    InitState *state = (InitState *)&lbl_802D95C0;
    state->aramBase = ARGetBaseAddress();
    state->aramStart = state->aramBase + 0x100;
    debug_printf(lbl_80205400, state->aramStart);
    fn_80122574();
    state->banks[0] = 0;
    state->banks[1] = 1;
    state->field26 = 0xd37;
    fn_80126740();
    fn_8011FD08();
    fn_80121CA4();
    fn_801261E4();
    fn_8012371C();
    fn_80125A00();
    fn_80126138();
}

struct ARQRequest {
    struct ARQRequest *next;
    unsigned int owner;
    unsigned int type;
    unsigned int priority;
    unsigned int source;
    unsigned int dest;
    unsigned int length;
    void (*callback)(unsigned int);
};

extern unsigned char lbl_802D94C0[0x100];

extern void func_801BEECC(void *buffer, unsigned int size);

extern void fn_801225FC(unsigned int request);

extern void fn_801D3414(struct ARQRequest *request, unsigned int owner, unsigned int type,
                        unsigned int priority, unsigned int source, unsigned int dest,
                        unsigned int length, void (*callback)(unsigned int));

struct Seq2AramTransferState {
    unsigned char pad00[0xc];
    unsigned int aramBase;
    unsigned char pad10[0x70];
    struct ARQRequest request;
    volatile unsigned int pending;
};

void fn_80122574(void)
{
    Seq2AramTransferState *state = (Seq2AramTransferState *)&lbl_802D95C0;

    memset_like(lbl_802D94C0, 0, sizeof(lbl_802D94C0));
    func_801BEECC(lbl_802D94C0, sizeof(lbl_802D94C0));
    state->pending = 1;
    fn_801D3414(&state->request, 0, 0, 1,
                (unsigned int)lbl_802D94C0, state->aramBase,
                sizeof(lbl_802D94C0), fn_801225FC);
    do {
        /* The ARQ completion callback clears pending. */
    } while (state->pending);
}

void fn_801225FC(unsigned int request) {
    unsigned int *state = (unsigned int *)&lbl_802D95C0;
    asm("" : "+r"(state));
    state[0x28] = 0;
}

extern int lbl_80337D78;

extern void* func_801BE974(int heap, unsigned int size);

void* fn_80122610(unsigned int size)
{
    unsigned int *state = (unsigned int *)&lbl_802D95C0;
    asm("" : "+r"(state), "+r"(size));
    state[0x5c / 4] += size;
    return func_801BE974(lbl_80337D78, size);
}

extern int lbl_80337D78;

extern void func_801BEA70(int heap, void* ptr);

void fn_80122650(void* ptr)
{
    register int heap asm("r0") = lbl_80337D78;
    asm("" : "+r"(heap));
    func_801BEA70(heap, ptr);
}

extern int fn_801C0D50(void);
extern void fn_80120B00(void);
extern void fn_80124354(void);
extern void fn_80122AB8(void);
extern void fn_801DF808(void);
extern void fn_801DCCF0(void);
extern void fn_801DC184(void);
extern void fn_801DB0D4(void);

void fn_8012267C(void)
{
    int level = fn_801C0D50();
    unsigned int count;

    fn_80120B00();
    fn_80124354();
    fn_80122AB8();
    fn_801DF808();
    fn_801DCCF0();
    fn_801DC184();
    fn_801DB0D4();

    __builtin_memcpy(&count, lbl_802D95C0.pad, sizeof(count));
    ++count;
    __builtin_memcpy(lbl_802D95C0.pad, &count, sizeof(count));
    fn_801C0D64(level);
}

extern unsigned long fn_801C2A04(void);
extern void fn_8012278C(void *state);

void fn_801226DC(void)
{
    unsigned char *state = (unsigned char *)&lbl_802D95C0;
    if (fn_801C2A04() == 0)
        *(unsigned int *)(state + 4) = 0;
    else
        *(unsigned int *)(state + 4) = 1;
    fn_8012278C(state);
}

int fn_8012272C(void)
{
    return lbl_802D95C4[0];
}

extern void fn_801C2A84(unsigned long mode);

void fn_80122738(int mode)
{
    SndSeq2RequestState_801209AC *state = &lbl_802D95C0;
    __builtin_memcpy(state->pad + 4, &mode, sizeof(mode));
    if (mode == 0)
        fn_801C2A84(0);
    else
        fn_801C2A84(1);
    fn_8012278C(state);
}

extern void fn_801D4648(unsigned int mode);

extern void fn_801DA0A4(unsigned int mode);

void fn_8012278C(void *state)
{
    unsigned int mode = *(unsigned int *)((unsigned char *)state + 4);
    switch (mode) {
    case 0:
        fn_801D4648(0);
        fn_801DA0A4(0);
        break;
    case 1:
        fn_801D4648(0);
        fn_801DA0A4(1);
        break;
    case 2:
        fn_801D4648(2);
        fn_801DA0A4(3);
        break;
    }
}

extern unsigned char fn_80126028(void);
extern void fn_801237B8(void);
extern void fn_80125A98(void);
extern void fn_8012282C(void);

void fn_80122800(void)
{
    fn_80126028();
    fn_801237B8();
    fn_80125A98();
    fn_8012282C();
}

extern unsigned int fn_801D63E0(void);

extern unsigned int fn_801D63E8(void);

extern unsigned int fn_801DD104(unsigned char *object);

extern unsigned char lbl_802DE2F4[];

struct SndSeq2Stream;

extern SndSeq2Stream lbl_802EACE4[4];

void fn_8012282C(void)
{
    struct SoundUsage {
        unsigned char pad[0x60];
        unsigned int value, peak, current;
        unsigned short lookupPeak, lookups;
        unsigned short voicePeak, voices;
        unsigned short streamPeak, streams;
        unsigned short playerPeak, players;
        unsigned short totalPeak, total;
    };
    SoundUsage *usage = (SoundUsage *)&lbl_802D95C0;
    usage->value = fn_801D63E0();
    usage->current = fn_801D63E8();
    if (usage->current >= usage->peak)
        usage->peak = usage->current;

    usage->lookups = 0;
    for (int i = 0; i < 64; ++i) {
        if (lbl_802DB7B4[i].flags)
            ++usage->lookups;
    }
    if (usage->lookups >= usage->lookupPeak)
        usage->lookupPeak = usage->lookups;

    usage->voices = 0;
    for (int i = 0; i < 64; ++i) {
        if (lbl_802DBFB4[i].flags)
            ++usage->voices;
    }
    if (usage->voices >= usage->voicePeak)
        usage->voicePeak = usage->voices;

    usage->streams = 0;
    unsigned char *base = (unsigned char *)lbl_802EACE4;
    unsigned int *channel = (unsigned int *)(base + 0xcc);
    unsigned int remaining = 4;
    asm("" : "+r"(channel) : "r"(remaining));
    do {
        if (channel[-1])
            ++usage->streams;
        if (channel[0])
            ++usage->streams;
        channel += 0x14c / sizeof(*channel);
    } while (--remaining);
    if (usage->streams >= usage->streamPeak)
        usage->streamPeak = usage->streams;

    usage->players = 0;
    for (int i = 0; i < 4; ++i) {
        unsigned char *player = lbl_802DE2F4 + i * 0x327c;
        if (*(unsigned int *)(player + 0x3164))
            usage->players += fn_801DD104(player + 0x24);
    }
    if (usage->players >= usage->playerPeak)
        usage->playerPeak = usage->players;

    usage->total = usage->voices + usage->streams + usage->players;
    if (usage->total >= usage->totalPeak)
        usage->totalPeak = usage->total;
}

extern void fn_80122A2C(unsigned int mask, int mode);

void fn_80122A08(int mask)
{
    fn_80122A2C(mask, 0);
}

extern unsigned char lbl_802DE2F4[];

void fn_80122A2C(unsigned int mask, int mode)
{
    int level = fn_801C0D3C();
    for (int i = 0; i < 4; ++i) {
        unsigned char *player = lbl_802DE2F4 + i * 0x327c;
        if (*(unsigned short *)player && (player[8] & mask)) {
            if (mode == 0)
                *(unsigned short *)(player + 0xa) |= 1;
            else
                *(unsigned int *)(player + 0xc) |= 2;
        }
    }
    fn_801C0D64(level);
}

extern unsigned char lbl_802DE2F4[];

extern void fn_80122B7C(void *state, void *player);

void fn_80122AB8(void)
{
    struct TickState {
        unsigned char pad00[0x20];
        unsigned short flags;
        unsigned char pad22[0x2a];
        unsigned int time;
        unsigned int ticks;
    };
    TickState *state = (TickState *)&lbl_802D95C0;

    if (state->flags & 1)
        state->flags |= 0x40;
    unsigned int previous = state->time;
    state->time += 4995;
    state->ticks = state->time / 1000 - previous / 1000;
    if (state->time == 999000)
        state->time = 0;

    for (unsigned int i = 0; i < 4; ++i) {
        unsigned char *player = lbl_802DE2F4 + i * 0x327c;
        if (*(unsigned short *)player & 0x10)
            fn_80122B7C(state, player);
    }
}

struct SndSeq2RampUpdate;

extern int fn_80122C0C(void *sequence);

extern void fn_80122C4C(void *sequence);

extern void fn_80122D54(unsigned char *sequence);

extern int fn_80122E44(SndSeq2RampUpdate *state);

extern void fn_80122EE0(unsigned char *event, unsigned char *sequence);

extern void fn_80123078(unsigned char *sequence);

void fn_80122B7C(void *context, void *player)
{
    unsigned char *state = (unsigned char *)context;
    unsigned char *sequence = (unsigned char *)player;
    if (fn_80122C0C(sequence))
        return;

    fn_80122C4C(sequence);
    fn_80122D54(sequence);
    if (fn_80122E44((SndSeq2RampUpdate *)sequence))
        return;

    for (unsigned int tick = 0; tick < *(unsigned int *)(state + 0x50); ++tick)
        fn_80122EE0(state, sequence);
    fn_80123078(sequence);
}

extern unsigned short lbl_802D95E0[];
extern void fn_80122FB8(void *sequence);

int fn_80122C0C(void *sequence)
{
    if (lbl_802D95E0[0] & 0x40) {
        fn_80122FB8(sequence);
        return 1;
    }
    return 0;
}

extern void fn_801DD0A0(unsigned char *object, unsigned char *message);

void fn_80122C4C(void *sequence)
{
    struct SequenceControls {
        unsigned char header[0x24];
        unsigned char synth[0x3164];
        signed char count;
        unsigned char type[4];
        unsigned char value[4];
        unsigned short channels[4];
        unsigned char pad319a[0x30];
        unsigned char volume[16];
        unsigned char pad31da[16];
        unsigned char pan[16];
    };
    SequenceControls *state = (SequenceControls *)sequence;
    unsigned char message[4];

    if (state->count == 0)
        return;
    for (int i = 0; i < state->count; ++i) {
        unsigned int mask = state->channels[i];
        if (state->type[i] == 8)
            message[1] = 7;
        else
            message[1] = 10;
        message[2] = state->value[i];
        for (unsigned short channel = 0; channel < 16; ++channel) {
            if (mask & 1) {
                if (message[1] == 7)
                    state->volume[channel] = message[2];
                else
                    state->pan[channel] = message[2];
                message[0] = 0xb0 | channel;
                fn_801DD0A0(state->synth, message);
            }
            mask >>= 1;
        }
    }
    state->count = 0;
}

extern void fn_80122DDC(unsigned char *sequence);
extern void fn_80122DF8(unsigned char *sequence, int duration, int target);

void fn_80122D54(unsigned char *sequence)
{
    unsigned int *requests = (unsigned int *)(sequence + 0xc);
    if (*requests == 0)
        return;

    if (*requests & 4) {
        *requests &= ~4u;
        fn_80122DDC(sequence);
    } else if (*requests & 1) {
        *requests &= ~1u;
        fn_80122DF8(sequence, *(short *)(sequence + 0x1c), *(short *)(sequence + 0x1e));
    } else if (*requests & 2) {
        *requests &= ~2u;
        fn_80122DF8(sequence, 50, 0);
    }
}

void fn_80122DDC(unsigned char *sequence)
{
    *(unsigned short *)(sequence + 0xa) |= 1;
    *(unsigned short *)(sequence + 0x16) = *(unsigned short *)(sequence + 0x10) << 8;
}

void fn_80122DF8(unsigned char *sequence, int duration, int target)
{
    int scaled = (unsigned int)target << 8;
    *(short *)(sequence + 0x22) = scaled;
    int delta = (short)(scaled - *(unsigned short *)(sequence + 0x16));
    int step = delta / duration;
    *(short *)(sequence + 0x20) = step;
    if ((short)step == 0)
        *(short *)(sequence + 0x20) = delta > 0 ? 1 : -1;
    *(unsigned short *)sequence |= 0x100;
}

struct SndSeq2RampUpdate {
    unsigned short flags;
    unsigned char pad02[0x14];
    short value;
    unsigned char pad18[8];
    short step;
    short target;
};

extern void fn_80122EA4(struct SndSeq2Ramp80122EA4 *state, int step, int limit);

int fn_80122E44(SndSeq2RampUpdate *state)
{
    if (state->flags & 0x100) {
        if (state->value == state->target) {
            state->flags &= ~0x100;
            if (state->target == 0) {
                fn_80122FB8(state);
                return 1;
            }
        } else {
            fn_80122EA4((SndSeq2Ramp80122EA4 *)state, state->step, state->target);
        }
    }
    return 0;
}

struct SndSeq2Ramp80122EA4 {
    unsigned char unknown00[0x0a];
    unsigned short flags;
    unsigned char unknown0c[0x0a];
    short value;
};

void fn_80122EA4(SndSeq2Ramp80122EA4* state, int step, int limit)
{
    int value = state->value + step;
    if (step > 0) {
        if (value > limit)
            value = limit;
    } else {
        if (value < limit)
            value = limit;
    }
    state->value = value;
    state->flags |= 1;
}

extern void fn_80122F68(unsigned char *event, unsigned char *sequence);

extern unsigned int fn_80123828(unsigned char *sequence);

struct SndSeq2Timing {
    unsigned short flags;
    unsigned char pad02[0x317c - 2];
    unsigned int tickScale;
    unsigned int tickStep;
    int remaining;
};

void fn_80122EE0(unsigned char *event, unsigned char *sequence)
{
    SndSeq2Timing *timing = (SndSeq2Timing *)sequence;
    for (;;) {
        if (timing->remaining == 0) {
            fn_80122F68(event, sequence);
            if ((timing->flags & 0x10) == 0)
                break;
            timing->remaining = fn_80123828(sequence) * timing->tickScale;
        } else {
            timing->remaining -= timing->tickStep;
            if (timing->remaining > 0)
                break;
            timing->remaining = 0;
        }
    }
}

extern void fn_801230C4(unsigned char *event, unsigned char *sequence);

void fn_80122F68(unsigned char *event, unsigned char *sequence)
{
    const unsigned char *data = *(const unsigned char **)(sequence + 0x3174);
    event[0x54] = *data++;
    event[0x55] = *data++;
    event[0x56] = *data;
    event[0x58] = event[0x54] & 0xf0;
    event[0x59] = event[0x54] & 0x0f;
    fn_801230C4(event, sequence);
}

extern void fn_801238E8(void *object, int status, int data1, int data2);

void fn_80122FB8(void *sequence)
{
    struct Sequence {
        unsigned short flags;
        short player;
        unsigned char pad04[6];
        unsigned short updates;
        unsigned char pad0c[10];
        short value;
        unsigned char pad18[12];
        unsigned char midi[1];
    };
    Sequence *state = (Sequence *)sequence;
    if (state->value) {
        state->value = 0;
        state->updates |= 1;
    }

    for (int i = 0; i < 64; ++i) {
        SoundLookupEntry *entry = &lbl_802DB7B4[i];
        const unsigned char *record = (const unsigned char *)entry;
        if (entry->flags && entry->type == 2 && (signed char)record[0x1d] == state->player) {
            fn_801238E8(state->midi, record[0x1e] | 0x90, record[0x1f], 0);
            entry->flags = 0;
        }
    }

    state->updates = 0;
    state->flags &= ~0x10;
}

extern void fn_80123938(unsigned char *sequence);
extern void fn_801DD0F8(unsigned char *object, unsigned int value);

void fn_80123078(unsigned char *sequence)
{
    unsigned short *flags = (unsigned short *)(sequence + 0x0a);
    if (*flags & 1) {
        fn_80123938(sequence);
        fn_801DD0F8(sequence + 0x24, *(unsigned int *)(sequence + 0x18));
    }
    *flags = 0;
}

extern void fn_80123254(unsigned char *event, unsigned char *sequence);

extern void fn_801231AC(unsigned char *event, unsigned char *sequence);

extern void fn_80123300(unsigned char *event, unsigned char *sequence);

extern void fn_801232BC(unsigned char *event, unsigned char *sequence);

extern void fn_80123598(unsigned char *event, unsigned char *sequence);

extern void fn_801235EC(unsigned char *event, unsigned char *sequence);

extern const char lbl_80205418[];

extern const char lbl_80205440[];

extern const char lbl_80205460[];

extern void debug_printf(const char *format, ...);

extern void debug_panic(const char *file, int line, const char *format, ...);

void fn_801230C4(unsigned char *event, unsigned char *sequence)
{
    switch (event[0x58]) {
    case 0x80:
        fn_80123254(event, sequence);
        break;
    case 0x90:
        fn_801231AC(event, sequence);
        break;
    case 0xb0:
        fn_80123300(event, sequence);
        break;
    case 0xc0:
        fn_801232BC(event, sequence);
        break;
    case 0xe0:
        fn_80123598(event, sequence);
        break;
    case 0xf0:
        fn_801235EC(event, sequence);
        break;
    default:
        debug_printf(lbl_80205418, event[0x54], event[0x55], event[0x56]);
        debug_panic(lbl_80205440, 60, lbl_80205460);
    }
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

extern void fn_80123254(unsigned char *event, unsigned char *sequence);

extern SoundVoiceRecord *fn_80126350(void *state, int priority);

extern void fn_801236EC(unsigned char *event, unsigned char *sequence);

extern void fn_801238A0(unsigned char *event, unsigned char *sequence);

void fn_801231AC(unsigned char *event, unsigned char *sequence)
{
    if (event[0x56] == 0) {
        fn_80123254(event, sequence);
        return;
    }

    *(unsigned char **)(sequence + 0x3174) += 3;
    const signed char *priorities = (const signed char *)sequence + 0x31aa;
    SoundVoiceRecord *record = fn_80126350(sequence, priorities[event[0x59]]);
    if (record) {
        record->priority = priorities[event[0x59]];
        fn_801236EC(event, sequence);
        record->midi_player = sequence[3];
        record->midi_channel = event[0x59];
        record->midi_note = event[0x55];
        fn_801238A0(event, sequence);
    }
}

extern void fn_801236EC(unsigned char *event, unsigned char *sequence);

extern void *fn_80126628(void *state, int first, int second);

extern void fn_801238A0(unsigned char *event, unsigned char *sequence);

void fn_80123254(unsigned char *event, unsigned char *sequence)
{
    *(unsigned char **)(sequence + 0x3174) += 3;
    fn_801236EC(event, sequence);
    void *entry = fn_80126628(sequence, event[0x59], event[0x55]);
    if (entry) {
        *(unsigned short *)entry = 0;
        fn_801238A0(event, sequence);
    }
}

struct Seq2ProgramState {
    unsigned char pad00[0x3174];
    unsigned char *cursor;
    unsigned char pad3178[0x31ba - 0x3178];
    unsigned char program[16];
};

void fn_801232BC(unsigned char *event, unsigned char *sequence)
{
    Seq2ProgramState *state = (Seq2ProgramState *)sequence;
    state->cursor += 2;
    state->program[event[0x59]] = event[0x55];
    fn_801238A0(event, sequence);
}

extern void fn_801234CC(unsigned char *event, unsigned char *sequence);

void fn_80123300(unsigned char *event, unsigned char *sequence)
{
    struct ControllerState {
        unsigned char pad00[0x3174];
        unsigned char *cursor;
        unsigned char *loop;
        unsigned char pad317c[0x1e];
        unsigned char flags[16];
        unsigned char controller104[16];
        unsigned char pad31ba[16];
        unsigned char volume[16];
        unsigned char expression[16];
        unsigned char pan[16];
        unsigned char pad31fa[0x40];
        unsigned char modulation[16];
        unsigned char sustain[16];
        unsigned char reverb[16];
        unsigned char tremolo[16];
    };
    ControllerState *state = (ControllerState *)sequence;
    state->cursor += 3;
    int control = event[0x55];
    int value = (signed char)event[0x56];

    switch (control) {
    case 1:
        state->modulation[event[0x59]] = value;
        break;
    case 6:
    case 38:
        fn_801234CC(event, sequence);
        break;
    case 7:
        state->volume[event[0x59]] = value;
        break;
    case 10:
        state->pan[event[0x59]] = value;
        break;
    case 11:
        state->expression[event[0x59]] = value;
        break;
    case 64:
        state->sustain[event[0x59]] = value;
        break;
    case 91:
        state->reverb[event[0x59]] = value;
        break;
    case 92:
        state->tremolo[event[0x59]] = value;
        break;
    case 102:
        state->loop = state->cursor;
        return;
    case 103:
        state->cursor = state->loop;
        return;
    case 104:
        state->controller104[event[0x59]] = value;
        return;
    case 105:
        state->flags[event[0x59]] |= 1;
        return;
    default:
        debug_printf(lbl_80205418, event[0x54], event[0x55], event[0x56]);
        debug_panic(lbl_80205440, 196, lbl_80205460);
        break;
    }
    fn_801238A0(event, sequence);
}

struct SeqParameterState {
    unsigned char pad00[0x24];
    unsigned char object[0x321a - 0x24];
    unsigned char dataEntryMSB[16];
    unsigned char dataEntryLSB[16];
};
extern void fn_801DD0A0(unsigned char *object, unsigned char *message);

void fn_801234CC(unsigned char *event, unsigned char *sequence)
{
    register unsigned char *incoming asm("r4") = sequence;
    // Keep the message address and packet fields in registers across construction.
    unsigned char buffer[3];
    unsigned char *message = buffer;
    asm("" : "+b"(message));

    int channel = event[0x59];
    asm("" : "+r"(incoming) : "r"(channel));
    SeqParameterState *state = (SeqParameterState *)incoming;

    int controller = 100;
    int value = 0;
    asm("" : "+r"(controller), "+r"(value));
    int status = channel | 0xb0;
    asm("" : : "b"(state->object), "r"(controller) : "memory");
    buffer[0] = status;
    message[1] = controller;
    message[2] = value;

    int level = fn_801C0D3C();
    fn_801DD0A0(state->object, message);
    fn_801C0D64(level);

    controller = 101;
    value = 0;
    asm("" : "+r"(controller), "+r"(value));
    buffer[0] = event[0x59] | 0xb0;
    message[1] = controller;
    message[2] = value;

    level = fn_801C0D3C();
    fn_801DD0A0(state->object, message);
    fn_801C0D64(level);

    if (event[0x55] == 6)
        state->dataEntryMSB[event[0x59]] = event[0x56];
    else
        state->dataEntryLSB[event[0x59]] = event[0x56];
}

struct SndSeq2PitchState {
    unsigned char pad00[0x3174];
    const unsigned char *cursor;
    unsigned char pad3178[0x31fa - 0x3178];
    unsigned char pitchLow[16];
    unsigned char pitchHigh[16];
};

void fn_80123598(unsigned char *event, unsigned char *data)
{
    SndSeq2PitchState *sequence = (SndSeq2PitchState *)data;
    sequence->cursor += 3;
    sequence->pitchLow[event[0x59]] = event[0x55];
    sequence->pitchHigh[event[0x59]] = event[0x56];
    fn_801238A0(event, data);
}

extern const char lbl_80205470[];

extern const char lbl_80205494[];

void fn_801235EC(unsigned char *event, unsigned char *sequence)
{
    switch (event[0x55]) {
    case 0x2f:
        *(unsigned short *)sequence &= ~0x10;
        *(unsigned short *)(sequence + 0x0a) = 0;
        break;
    case 0x51: {
        unsigned char *&cursor = *(unsigned char **)(sequence + 0x3174);
        cursor += 2;
        fn_80123828(sequence);
        int tempo = *cursor++;
        tempo = (tempo << 8) | *cursor++;
        tempo = (tempo << 8) | *cursor++;
        *(int *)(sequence + 0x317c) = tempo / 1000;
        break;
    }
    default:
        debug_printf(lbl_80205470, event[0x54], event[0x55], event[0x56]);
        debug_panic(lbl_80205440, 0x120, lbl_80205494);
        break;
    }
}

void fn_801236EC(unsigned char *event, unsigned char *sequence)
{
    unsigned char *flags = sequence + 0x319a;
    if (flags[event[0x59]] & 1) {
        event[0x59] = 9;
        event[0x54] = (event[0x54] & 0xf0) | 9;
    }
}

void fn_8012371C(void)
{
    for (unsigned int i = 0; i < 4; ++i) {
        unsigned char *record = lbl_802DE2F4 + i * 0x327c;
        unsigned char *dst = record;
        for (int j = 0; j < 0x327c; ++j)
            *dst++ = 0;
        *(unsigned short *)(record + 2) = i;
    }
}

extern unsigned char lbl_802DE2F4[];

void *fn_80123764(unsigned int handle)
{
    if (!handle)
        return 0;

    for (int i = 0; i < 4; ++i) {
        unsigned char *player = lbl_802DE2F4 + i * 0x327c;
        if (*(unsigned short *)player && *(unsigned int *)(player + 4) == handle)
            return player;
    }
    return 0;
}

extern unsigned int fn_801DD104(unsigned char *object);
extern void fn_801DD014(void *object);

void fn_801237B8(void)
{
    for (int i = 0; i < 4; ++i) {
        unsigned char *player = lbl_802DE2F4 + i * 0x327c;
        unsigned short *flags = (unsigned short *)player;
        unsigned char *object = player + 0x24;
        if (*flags && !(*flags & 0x10) && fn_801DD104(object) == 0) {
            fn_801DD014(object);
            *flags = 0;
        }
    }
}

unsigned int fn_80123828(unsigned char *sequence)
{
    const unsigned char **cursor = (const unsigned char **)(sequence + 0x3174);
    unsigned int value = *(*cursor)++;
    if (value & 0x80) {
        unsigned int byte = *(*cursor)++;
        value = ((value & 0x7f) << 7) | (byte & 0x7f);
        if (byte & 0x80) {
            byte = *(*cursor)++;
            value = (value << 7) | (byte & 0x7f);
            if (byte & 0x80) {
                byte = *(*cursor)++;
                value = (value << 7) | (byte & 0x7f);
            }
        }
    }
    return value;
}

extern void fn_801DD0A0(unsigned char *object, unsigned char *message);

void fn_801238A0(unsigned char *event, unsigned char *sequence)
{
    int level = fn_801C0D3C();
    fn_801DD0A0(sequence + 0x24, event + 0x54);
    fn_801C0D64(level);
}

extern void fn_801DD0A0(unsigned char *object, unsigned char *message);

void fn_801238E8(void *object, int status, int data1, int data2)
{
    unsigned char message[3];
    message[0] = status;
    message[1] = data1;
    message[2] = data2;

    int level = fn_801C0D3C();
    fn_801DD0A0((unsigned char *)object, message);
    fn_801C0D64(level);
}

extern int fn_80125F9C(int index);

void fn_80123938(unsigned char *sequence)
{
    struct SequenceVolume {
        unsigned char pad00[8];
        unsigned char channel;
        unsigned char pad09[0x0b];
        short volume;
        short scale;
        int level;
    };
    struct VolumeControl {
        unsigned char pad00[0x2e];
        short volume[2];
        short scale[2];
    };
    SequenceVolume *player = (SequenceVolume *)sequence;
    const VolumeControl *control = (const VolumeControl *)&lbl_802D95C0;

    if (player->channel == 1)
        player->volume = (control->volume[1] / 127) * (control->scale[1] >> 8);
    else
        player->volume = (control->volume[0] / 127) * (control->scale[0] >> 8);
    player->volume = (player->volume / 127) * (player->scale >> 8);
    player->level = fn_80125F9C(player->volume >> 8);
}

struct SynthInitState;
extern unsigned char *fn_80123AFC(void);
extern void fn_80123B60(unsigned char *sequence);
extern unsigned int fn_80123828(unsigned char *sequence);
extern unsigned int lbl_802D95CC __attribute__((section(".bss")));
extern void fn_801DCD48(struct SynthInitState *synth, unsigned char *table,
                        unsigned int samples, unsigned int zeroSamples,
                        unsigned int priority, unsigned int maxVoices, unsigned int volume);

void fn_801239F8(SoundLinkBank *bank, unsigned char *entry, SndSeq2DispatchRequest *request)
{
    unsigned char *sequence = fn_80123AFC();
    if (!sequence)
        return;

    unsigned char *params = (unsigned char *)request;
    *(unsigned short *)sequence = 0x11;
    *(unsigned int *)(sequence + 4) = *(unsigned int *)(params + 0x0c);
    fn_80123B60(sequence);
    if (params[4] == 2)
        sequence[8] = 1;
    else
        sequence[8] = 2;

    unsigned int samples = *(unsigned int *)(bank->unknown + 4);
    *(unsigned int *)(sequence + 0x3164) = samples;
    unsigned char *table = (unsigned char *)bank->data;
    *(unsigned char **)(sequence + 0x3168) = table;
    *(unsigned char **)(sequence + 0x316c) = entry;
    fn_801DCD48((SynthInitState *)(sequence + 0x24), table, samples, lbl_802D95CC, 30, 30, 1);

    unsigned char *base = *(unsigned char **)bank->unknown;
    unsigned int index = *(unsigned short *)entry >> 8;
    unsigned char *start = base + ((unsigned int *)base)[1 + index];
    *(unsigned char **)(sequence + 0x3170) = start;
    *(unsigned char **)(sequence + 0x3174) = start;
    *(unsigned char **)(sequence + 0x3178) = start;
    *(unsigned int *)(sequence + 0x3184) = fn_80123828(sequence);

    if (params[0x1d] & 0x80)
        *(unsigned short *)(sequence + 0x16) = entry[6] << 8;
    else
        *(unsigned short *)(sequence + 0x16) = params[0x1d] << 8;
    *(unsigned short *)(sequence + 0x0a) |= 1;
    *(unsigned short *)sequence |= 0x10;
}

extern const char lbl_802054A0[];

unsigned char *fn_80123AFC(void)
{
    for (int i = 0; i < 4; ++i) {
        unsigned char *slot = lbl_802DE2F4 + i * 0x327c;
        if (*(unsigned short *)slot == 0)
            return slot;
    }

    debug_printf(lbl_802054A0);
    return 0;
}

void fn_80123B60(unsigned char *sequence)
{
    struct Player {
        unsigned char pad00[0xa];
        short flags;
        int field0c;
        short field10;
        unsigned char pad12[0x2];
        short field14;
        short field16;
        unsigned char pad18[0x4];
        short field1c;
        short field1e;
        short field20;
        short field22;
        unsigned char pad24[0x3158];
        int field317c;
        int field3180;
        int deltaTicks;
        unsigned char field3188;
        unsigned char pad3189[0x11];
        signed char channelFlags[16];
        signed char field31aa[16];
        signed char field31ba[16];
        signed char field31ca[16];
        signed char field31da[16];
        signed char field31ea[16];
        signed char field31fa[16];
        signed char field320a[16];
        signed char field321a[16];
        signed char field322a[16];
        signed char field323a[16];
        signed char field324a[16];
        signed char field325a[16];
        signed char field326a[16];
    };
    Player *player = (Player *)sequence;

    player->flags = 0;
    player->field0c = 0;
    player->field10 = 0;
    player->field14 = 0;
    player->field16 = 0;
    player->field1c = 0;
    player->field1e = 0;
    player->field20 = 0;
    player->field22 = 0;
    player->field317c = 1000;
    player->field3180 = 480;
    player->deltaTicks = 0;
    player->field3188 = 0;

    for (int channel = 0; channel < 16; ++channel) {
        player->channelFlags[channel] = 0;
        player->field31aa[channel] = 0;
        player->field31ba[channel] = -1;
        player->field31ca[channel] = 0;
        player->field31da[channel] = 0;
        player->field31ea[channel] = -1;
        player->field31fa[channel] = 0;
        player->field320a[channel] = 0;
        player->field321a[channel] = -1;
        player->field322a[channel] = -1;
        player->field323a[channel] = 0;
        player->field324a[channel] = 0;
        player->field325a[channel] = 0;
        player->field326a[channel] = 0;
    }
}

typedef struct SoundSupportBank {
    unsigned int word0;
    unsigned char *entries;
    void *data;
    unsigned int wordC;
} SoundSupportBank;

extern SoundSupportBank lbl_802DE2B4[4];

extern unsigned char *fn_80126AA0(int bank, int entry);

extern int fn_80123CA8(unsigned char *record, unsigned char *entry, unsigned int offset, char *path);

int fn_80123C44(int bank, unsigned short sound, char *path)
{
    unsigned char *entry = fn_80126AA0(bank, sound);
    unsigned char *data = (unsigned char *)lbl_802DE2B4[bank].data;
    unsigned char *record = data + ((int *)data)[*(short *)entry];
    return fn_80123CA8(record, entry, *(unsigned int *)(record + 0x1c), path);
}

struct Seq2Stream {
    unsigned short active;
    unsigned short pad02;
    unsigned int handle;
    unsigned char type, state, field0a, field0b;
    unsigned char *record, *entry, *buffer;
    unsigned int field18, flags, command;
    unsigned char field24, field25, field26, bufferFlags;
    unsigned char field28, volume, pan, field2b, field2c, field2d;
    float rate;
    unsigned char pad34[0xe];
    short field42, field44, field46, field48, field4a, field4c, field4e, field50, field52;
    unsigned int offset, field58, length, chunkSize, doubleChunkSize, blockSize;
    unsigned char pad6c[0x10];
    unsigned int position, field80, field84, field88, field8c;
    short field90, field92, field94;
    signed char field96, field97, field98, field99, field9a, field9b, field9c, field9d, field9e, field9f, fielda0;
    unsigned char pada1[0x2f];
    unsigned char fileInfo[0x7c];
};

struct SndSeq2Stream;

extern SndSeq2Stream lbl_802EACE4[4];

extern unsigned char lbl_802EB220[4][0x8000];

struct fn_801C94EC_FileInfo;

extern int fn_801C9560(const char *fileName, fn_801C94EC_FileInfo *fileInfo);

extern int fn_80123F70(const signed char *entry);

extern int fn_80123F8C(const signed char *entry);

extern int fn_80125254(void *state, int index);

struct Seq2StreamControl {
    unsigned int pad[2];
    unsigned int counter;
};

int fn_80123CA8(unsigned char *record, unsigned char *entry, unsigned int offset, char *path)
{
    Seq2Stream *stream = &((Seq2Stream *)lbl_802EACE4)[(signed char)entry[10]];
    Seq2StreamControl *control = (Seq2StreamControl *)&lbl_802D95C0;
    unsigned int *words = (unsigned int *)record;
    if (stream->active)
        return 0;
    fn_801C9560(path, (fn_801C94EC_FileInfo *)stream->fileInfo);
    if (++control->counter == 0)
        control->counter = 1;
    stream->handle = control->counter;
    if (*(unsigned short *)(entry + 12) & 1)
        stream->type = 1;
    else
        stream->type = 2;
    stream->field0b = 0;
    stream->record = record;
    stream->entry = entry;
    stream->buffer = lbl_802EB220[(signed char)entry[10]];
    stream->field18 = 0;
    stream->flags = words[0];
    stream->command = 0;
    stream->field24 = 0;
    stream->field25 = 0;
    stream->field26 = 0;
    stream->bufferFlags = 0;
    stream->field28 = entry[5];
    stream->volume = fn_80123F70((const signed char *)entry);
    stream->pan = fn_80123F8C((const signed char *)entry);
    stream->field2b = 0;
    stream->field2c = entry[8];
    stream->field2d = entry[9];
    stream->rate = (float)words[3];
    stream->field42 = 0;
    stream->field44 = 0;
    stream->field46 = 0;
    stream->field48 = 0;
    stream->field4a = 0;
    stream->field4c = 0;
    stream->field4e = 0;
    stream->field50 = 0;
    stream->field52 = 0;
    stream->offset = offset;
    stream->field58 = 0;
    if (stream->flags & 1) {
        stream->chunkSize = 0x2000;
        stream->blockSize = 0x4000;
        stream->length = words[2] & ~1u;
    } else {
        stream->chunkSize = 0x4000;
        stream->blockSize = 0x4000;
        stream->length = words[2] >> 1;
    }
    unsigned int blocks = stream->length / stream->blockSize;
    if (stream->length != blocks * stream->blockSize)
        stream->length = (blocks + 1) * stream->blockSize;
    stream->doubleChunkSize = stream->chunkSize * 2;
    stream->position = 0;
    stream->field80 = 0;
    stream->field84 = stream->doubleChunkSize;
    stream->field88 = words[5];
    stream->field8c = words[6];
    stream->field90 = -1;
    stream->field92 = -1;
    stream->field94 = -1;
    stream->field96 = 0;
    stream->field97 = 0;
    stream->field98 = 1;
    stream->field99 = 0;
    stream->field9a = -1;
    stream->field9b = 2;
    stream->field9c = 0;
    stream->field9d = 0;
    stream->field9e = 0;
    stream->field9f = -1;
    stream->fielda0 = 4;
    if (stream->length <= stream->blockSize * 4) {
        stream->bufferFlags |= 1;
        if (stream->flags & 4)
            stream->bufferFlags |= 2;
        else
            stream->bufferFlags |= 4;
    }
    if (fn_80125254(stream, (signed char)entry[2]) == 1)
        return 0;
    stream->state = 0;
    stream->field0a = 0;
    stream->active = 1;
    return stream->handle;
}

int fn_80123F70(const signed char *entry)
{
    signed char volume = entry[0xe];
    if (volume >= 0)
        return volume;
    return 127;
}

extern int fn_8012272C(void);

int fn_80123F8C(const signed char *entry)
{
    if (fn_8012272C() == 2) {
        int value = entry[0x0f];
        if (value >= 0)
            return value;
    }
    return entry[4];
}

extern void *fn_80125A48(unsigned int handle);

int fn_80123FD8(int handle, int flags, int value)
{
    unsigned char *stream = (unsigned char *)fn_80125A48(handle);
    if (!stream)
        return 1;

    if (flags & 0x2)
        stream[0x28] = value;
    if (flags & 0x4)
        stream[0x29] = value;
    if (flags & 0x8)
        stream[0x2a] = value;
    if (flags & 0x20)
        stream[0x2c] = value;
    if (flags & 0x40)
        stream[0x2d] = value;
    if (flags & 0x800)
        stream[0x25] = value;
    return 0;
}

extern int fn_801240C0(int handle, int command, int value, int duration);

int fn_80124064(int handle, int command, int value, int duration)
{
    int level = fn_801C0D3C();
    fn_801240C0(handle, command, value, duration);
    fn_801C0D64(level);
    return 0;
}

extern void *fn_80125A48(unsigned int handle);

int fn_801240C0(int handle, int command, int value, int duration)
{
    unsigned char *stream = (unsigned char *)fn_80125A48(handle);
    if (!stream)
        return 1;

    *(unsigned int *)(stream + 0x20) |= command;
    if (command & 6) {
        *(short *)(stream + 0x4a) = duration;
        *(short *)(stream + 0x48) = value;
    }
    if (command & 0x10)
        *(short *)(stream + 0x42) = value;
    return 0;
}

extern void fn_8012419C(int mask, unsigned int command);

void fn_80124130(int mask)
{
    fn_8012419C(mask, 0);
}

extern void fn_8012419C(int mask, unsigned int command);

void fn_80124154(int mask)
{
    fn_8012419C(mask, 1);
}

void fn_80124178(unsigned int mask)
{
    fn_8012419C(mask, 2);
}

struct SndSeq2Stream {
    unsigned short active;
    unsigned char pad02[6];
    unsigned char mask;
    unsigned char pad09[2];
    unsigned char flags;
    unsigned char pad0C[0x14];
    unsigned int commands;
    unsigned char pad24[0x128];
};

extern SndSeq2Stream lbl_802EACE4[4];

void fn_8012419C(int mask, unsigned int command)
{
    int level = fn_801C0D3C();
    for (int i = 0; i < 4; ++i) {
        SndSeq2Stream *stream = &lbl_802EACE4[i];
        if (stream->active && (stream->mask & mask)) {
            switch (command) {
            case 1:
                stream->flags |= 2;
                break;
            case 0:
                stream->flags |= 1;
                break;
            case 2:
                stream->commands |= 8;
                break;
            }
        }
    }
    fn_801C0D64(level);
}

extern void fn_80124178(unsigned int mask);

void fn_80124248(void)
{
    fn_80124178(3);
}
