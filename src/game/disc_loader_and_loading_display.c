#include "include_asm.h"

void fn_8000A898(void)
{
    extern void fn_801C9970(void);
    extern void fn_8000A8D8(void);
    extern void fn_8000C078(void);
    extern void *fn_801C9960(void);
    extern void debug_printf(const char *, ...);
    extern const char lbl_801F6ED8[];

    fn_801C9970();
    fn_8000A8D8();
    fn_8000C078();
    debug_printf(lbl_801F6ED8, (unsigned int)fn_801C9960());
}


unsigned int fn_8000A99C(void *name, void *destination, int size, int flags)
{
    extern int fn_8000B4BC(void *, void *, int, int, int, unsigned int, int);
    extern int fn_8000B844(int, unsigned int *, unsigned int *, unsigned int *);
    extern int fn_8000B460(void *, unsigned int *);
    extern void fn_800C2610(int x, int y, unsigned int style, unsigned char bank, const char *format, ...);
    extern void fn_8000BA48(void);
    extern void fn_800E3330(int);
    extern signed char *lbl_803381B0;
    extern const char lbl_801F6EF0[], lbl_801F6EF8[], lbl_801F6F00[], lbl_801F6F08[];
    unsigned int length;
    int request;
    int priority = flags & 255;

    switch (flags & 0xc100u) {
    case 0x100:
    default:
        request = fn_8000B4BC(name, destination, size, 0, priority, 0, 0);
        while (fn_8000B844(request, 0, 0, 0) != 1) {
            fn_800C2610(0, 400, 0, 0, lbl_801F6EF0, *(int *)(lbl_803381B0 + 0x584));
            fn_800C2610(0, 430, 0, 0, lbl_801F6EF8, name);
            fn_8000BA48();
            fn_800E3330(1);
        }
        break;
    case 0x4100:
        request = fn_8000B4BC(name, destination, size, 0, priority, 1, 0);
        while (fn_8000B844(request, 0, 0, 0) != 1) {
            fn_800C2610(0, 400, 0, 0, lbl_801F6EF0, *(int *)(lbl_803381B0 + 0x584));
            fn_800C2610(0, 430, 0, 0, lbl_801F6F00, name);
            fn_8000BA48();
            fn_800E3330(1);
        }
        break;
    case 0x8100:
        request = fn_8000B4BC(name, destination, size, 0, priority, 256, 0);
        while (fn_8000B844(request, 0, 0, 0) != 1) {
            fn_800C2610(0, 400, 0, 0, lbl_801F6EF0, *(int *)(lbl_803381B0 + 0x584));
            fn_800C2610(0, 430, 0, 0, lbl_801F6F08, name);
            fn_8000BA48();
            fn_800E3330(1);
        }
        break;
    case 0:
        return fn_8000B4BC(name, destination, size, 0, priority, 0, 0);
    case 0x8000:
        return fn_8000B4BC(name, destination, size, 0, priority, 256, 0);
    case 0x4000:
        return fn_8000B4BC(name, destination, size, 0, priority, 1, 0);
    }
    fn_8000B460(name, &length);
    return (length + 31) & ~31u;
}

extern unsigned int fn_8000A99C(void *, void *, int, int);

unsigned int fn_8000AC3C(void *name, void *destination, int mode)
{
    int flags = 0x101;
    if (mode != 0)
        flags = 1;
    return fn_8000A99C(name, destination, 0, flags);
}

unsigned int fn_8000AC70(void *name, void *destination, int mode)
{
    int flags = 0x4101;
    if (mode != 0)
        flags = 0x4001;
    return fn_8000A99C(name, destination, 0, flags);
}

unsigned int fn_8000ACA4(void *name, void *destination, int size, int mode)
{
    extern volatile int lbl_802630A0[];
    int flags = 0x8101;
    if (mode == 1)
        flags = 0x8001;
    lbl_802630A0[4] = -1;
    lbl_802630A0[2] = lbl_802630A0[4];
    return fn_8000A99C(name, destination, size, flags);
}

extern volatile int lbl_802630A0[];

int fn_8000ACF8(void)
{
    return lbl_802630A0[2];
}

int fn_8000AD08(void)
{
    return lbl_802630A0[4];
}

typedef struct DiscTransferState {
    unsigned int flags;
    unsigned char padding[0x8a];
    unsigned char completion_index;
} DiscTransferState;

typedef struct DiscCompletionRecord {
    unsigned int field0;
    unsigned int field4;
    unsigned int aram_bytes;
    unsigned int fieldC;
} DiscCompletionRecord;

void fn_8000A8D8(void)
{
    extern void *memset_like(void *, int, int, ...);
    extern unsigned short lbl_80261D80[];
    extern unsigned char lbl_80261DC4[];
    extern unsigned char lbl_80261D98[];
    extern unsigned char lbl_802632C0[];
    extern unsigned char lbl_80263044[];
    extern volatile DiscCompletionRecord lbl_802630C0[];
    extern volatile int lbl_802630A0[];

    memset_like(lbl_80261D80, 0, 0x18);
    memset_like(lbl_80261DC4, 0, 0x1280);
    memset_like(lbl_80261D98, 0, 0x2c);
    memset_like(lbl_802632C0, 0, 0x60);
    memset_like(lbl_80263044, 0, 0x40);
    memset_like((void *)lbl_802630C0, 0, 0x200);
    memset_like((void *)lbl_802630A0, 0, 0x20);
}

typedef struct DiscAramRequest {
    unsigned int fields[6];
    unsigned int length;
} DiscAramRequest;

extern DiscTransferState *lbl_80261D90[];

extern volatile DiscCompletionRecord lbl_802630C0[];

void fn_8000AD18(void *source, void *destination, unsigned int length)
{
    extern void func_801B89C8();
    extern void func_801BEECC(void *, unsigned int);

    DiscTransferState *state = lbl_80261D90[0];
    func_801B89C8(destination, source, length);
    lbl_802630C0[state->completion_index].field4 += length;
    func_801BEECC(destination, length);
}

void fn_8000AD88(DiscAramRequest *request)
{
    DiscTransferState *state = lbl_80261D90[0];
    state->flags &= ~0x40000000;
    lbl_802630C0[state->completion_index].aram_bytes += request->length;
}

void fn_8000ADC4(void *source, void *destination, unsigned int length)
{
    extern void func_801BEECC(void *, unsigned int);
    extern void fn_8000AD88(DiscAramRequest *);
    extern void fn_801D3414(DiscAramRequest *, unsigned int, unsigned int,
                          unsigned int, unsigned int, unsigned int,
                          unsigned int, void (*)(DiscAramRequest *));
    unsigned int aligned_length = (length + 31) & ~31u;
    DiscTransferState *state = lbl_80261D90[0];

    func_801BEECC(source, aligned_length);
    state->flags |= 0x40000000u;
    fn_801D3414((DiscAramRequest *)((unsigned char *)state + 0x6c),
                0, 0, 1, (unsigned int)source, (unsigned int)destination, aligned_length,
                fn_8000AD88);
}

typedef struct DiscReadRequest { volatile unsigned int flags; unsigned char pad[0x5c-4]; int count; } DiscReadRequest;

typedef struct DiscReadInfo { unsigned char pad[0x2c]; DiscReadRequest *request; } DiscReadInfo;

void fn_8000AE3C(int result, DiscReadInfo *info)
{
    DiscReadRequest *request = info->request;
    request->flags &= ~0x20000000u;
    switch (result) {
    case -3: request->flags |= 0x10000000u; break;
    case -2:
    case -1: request->flags |= 0x08000000u; break;
    default:
        if (result != request->count)
            request->flags |= 0x08000000u;
    }
}

void fn_8000AE90(void *context, void *request)
{
    struct Dispatch {
        volatile signed char stage, substage;
        unsigned char pad2[6];
        unsigned int destination;
    };
    struct Request {
        volatile unsigned int flags;
        int entry;
        unsigned char file[0x2c];
        void *user;
        unsigned char pad38[4];
        int file_length;
        unsigned char pad40[0xc];
        unsigned int destination;
        unsigned int aram_destination;
        int length;
        int remaining;
        int read_length;
        int offset;
        int current_destination;
        unsigned int mode;
        unsigned char pad6c[0x22];
        unsigned char completion_index;
        unsigned char read_index;
    };
    struct Transfer {
        int mode;
        int length;
        unsigned int destination;
        int offset;
    };
    struct TransferTable {
        struct Transfer records[4];
    };
    extern unsigned char lbl_80263044[];
    extern int fn_801C94EC(void *, void *);
    extern int fn_801C9870(void *, void *, int, int, void (*)(int, DiscReadInfo *), int);
    extern void fn_8000AE3C(int, DiscReadInfo *);
    extern void func_801BEEA0(void *, unsigned int);
    struct Dispatch *state = context;
    struct Request *req = request;
    unsigned char count;

    switch (state->substage) {
    case 0:
        fn_801C94EC((void *)req->entry, req->file);
        if (req->length == 0)
            req->length = req->file_length;
        req->user = req;
        ++state->substage;
        /* Fall through after opening the file. */
    case 1:
        if (req->flags & 0x80000000u) {
            req->read_length = 32;
            req->flags |= 0x20000000u;
            fn_801C9870(req->file, (void *)lbl_802630A0, 32, 0, fn_8000AE3C, 2);
            ++state->substage;
            state->destination = req->destination;
        } else {
            ((volatile struct TransferTable *)lbl_80263044)->records[0].mode = req->mode;
            ((volatile struct TransferTable *)lbl_80263044)->records[0].length = req->length;
            ((volatile struct TransferTable *)lbl_80263044)->records[0].destination = req->destination;
            lbl_802630C0[req->completion_index].fieldC = ((volatile struct TransferTable *)lbl_80263044)->records[0].destination;
            ((volatile struct TransferTable *)lbl_80263044)->records[0].offset = 0;
            ((volatile struct TransferTable *)lbl_80263044)->records[1].mode = -1;
            state->substage = 0;
            ++state->stage;
            req->read_index = 0;
        }
        lbl_802630C0[req->completion_index].field0 = 2;
        break;
    case 2:
        if (req->flags & 0x20000000u)
            break;
        if (req->flags & 0x10000000u) {
            state->substage = 0;
            state->stage = 2;
            break;
        }
        if (req->flags & 0x08000000u) {
            state->substage = 0;
            req->flags &= ~0x08000000u;
            break;
        }
        count = 0;
        func_801BEEA0((void *)lbl_802630A0, 32);
        if (lbl_802630A0[3] != 0) {
            ((volatile struct TransferTable *)lbl_80263044)->records[count].mode = 0;
            ((volatile struct TransferTable *)lbl_80263044)->records[count].length = lbl_802630A0[2];
            ((volatile struct TransferTable *)lbl_80263044)->records[count].destination = req->destination;
            ((volatile struct TransferTable *)lbl_80263044)->records[count].offset = 32;
            lbl_802630C0[req->completion_index].fieldC = ((volatile struct TransferTable *)lbl_80263044)->records[count].destination;
            ++count;
        }
        if (lbl_802630A0[5] != 0) {
            ((volatile struct TransferTable *)lbl_80263044)->records[count].mode = 1;
            ((volatile struct TransferTable *)lbl_80263044)->records[count].length = lbl_802630A0[4];
            ((volatile struct TransferTable *)lbl_80263044)->records[count].destination = req->aram_destination;
            ((volatile struct TransferTable *)lbl_80263044)->records[count].offset = lbl_802630A0[2] + 32;
            ++count;
        }
        ((volatile struct TransferTable *)lbl_80263044)->records[count].mode = -1;
        state->substage = 0;
        ++state->stage;
        req->read_index = 0;
        break;
    }
}

void fn_8000B110(void *arg0, void *arg1)
{
    struct TransferQueue {
        signed char stage;
        signed char substage;
        unsigned char pad2[6];
        unsigned int destination;
    };
    struct TransferRequest {
        volatile unsigned int flags;
        unsigned char pad4[0x54];
        int remaining;
        int length;
        unsigned int offset;
        unsigned int destination;
        unsigned char pad68[0x27];
        unsigned char index;
    };
    struct TableView { unsigned int words[4][4]; };
    extern unsigned char lbl_80263044[];
    extern void (*lbl_8020E700[])(void *, void *, unsigned int);
    extern void fn_8000AE3C(int, DiscReadInfo *);
    extern int fn_801C9870(void *, void *, int, int,
                         void (*)(int, DiscReadInfo *), int);
    struct TransferQueue *queue = arg0;
    struct TransferRequest *request = arg1;
    unsigned char index = request->index;
    switch (queue->substage) {
    case 0:
        if (((struct TableView *)lbl_80263044)->words[index][0] > 1) {
            if (((struct TableView *)lbl_80263044)->words[index][0] == -1) {
                request->flags |= 0x04000000u;
                queue->substage = 0;
                ++queue->stage;
            }
        } else {
            request->remaining = ((struct TableView *)lbl_80263044)->words[index][1];
            request->destination = ((struct TableView *)lbl_80263044)->words[index][2];
            request->offset = ((struct TableView *)lbl_80263044)->words[index][3];
            ++queue->substage;
        }
        break;
    case 1: {
        int length = request->remaining;
        if (length > 0x80000)
            length = 0x80000;
        length = (length + 31) & ~31;
        request->length = length;
        request->flags |= 0x20000000u;
        fn_801C9870((unsigned char *)request + 8, (void *)0x805c8000,
                     length, request->offset, fn_8000AE3C, 2);
        ++queue->substage;
        break;
    }
    case 2:
        if (request->flags & 0x20000000u)
            break;
        if (request->flags & 0x10000000u) {
            queue->substage = 0;
            ++queue->stage;
            break;
        }
        if (request->flags & 0x08000000u) {
            queue->substage = 1;
            request->flags &= ~0x08000000u;
            break;
        }
        lbl_8020E700[((struct TableView *)lbl_80263044)->words[index][0]](
            (void *)0x805c8000, (void *)request->destination, request->length);
        ++queue->substage;
        break;
    case 3:
        if (request->flags & 0x40000000u)
            break;
        request->remaining -= request->length;
        request->offset += request->length;
        request->destination += request->length;
        if (request->remaining <= 0) {
            if (((struct TableView *)lbl_80263044)->words[index][2] == 0)
                queue->destination += (((struct TableView *)lbl_80263044)->words[index][1] + 31) & ~31u;
            ++request->index;
            queue->substage = 0;
        } else {
            queue->substage = 1;
        }
        break;
    }
}

void fn_8000B350(void *unused, void *request)
{
    struct ClosingDiscRequest {
        volatile unsigned int flags;
        unsigned char padding[0x8a];
        unsigned char completion_index;
        unsigned char read_index;
        unsigned char done;
    };
    extern int fn_801C9628(void *);
    struct ClosingDiscRequest *state = request;

    fn_801C9628((unsigned char *)state + 8);
    if (state->flags & 0x04000000u)
        lbl_802630C0[state->completion_index].field0 = 0x80;
    else if (state->flags & 0x10000000u)
        lbl_802630C0[state->completion_index].field0 = 0x40;
    state->done = 1;
}

void fn_8000B3CC(void)
{
    struct ActiveDiscRequest {
        unsigned int flags;
        unsigned char padding[0x8c];
        unsigned char done;
    };
    struct DiscDispatchState {
        signed char stage;
        signed char substage;
        unsigned char padding[0xe];
        struct ActiveDiscRequest *active;
    };
    extern unsigned short lbl_80261D80[];
    extern void (*lbl_8020E708[])(void *, void *);
    extern void fn_800E3330(int);
    extern void fn_800E33D0(void);
    struct DiscDispatchState *state = (struct DiscDispatchState *)lbl_80261D80;
    struct ActiveDiscRequest *request;

    state->stage = 0;
    state->substage = 0;
    request = state->active;
    while (request->done == 0) {
        lbl_8020E708[state->stage](state, request);
        fn_800E3330(1);
    }
    request->flags = 0;
    state->active = 0;
    fn_800E33D0();
}

int fn_8000B460(void *name, unsigned int *length)
{
    extern int fn_801C91F8(const char *);
    extern int fn_801C94EC(void *, void *);
    extern int fn_801C9628(void *);
    unsigned int file[15];
    int entry = fn_801C91F8(name);

    if (length != 0 && entry != -1) {
        fn_801C94EC((void *)entry, file);
        *length = file[13];
        fn_801C9628(file);
    }
    return entry;
}

int fn_8000B4BC(void *name, void *destination, int length, int offset,
                 int priority, unsigned int mode, int unused)
{
    struct LoaderContext {
        unsigned char padding[0xa98];
        int field_a98;
        int field_a9c;
        int field_aa0;
    };
    struct NewDiscRequest {
        unsigned int flags;
        int entry;
        unsigned char padding8[0x44];
        void *destination;
        int length;
        int offset;
        unsigned char padding58[8];
        int field60;
        int field64;
        unsigned int mode;
        unsigned char padding6c[0x20];
        unsigned short priority;
    };
    extern signed char *lbl_803381B0;
    extern unsigned short lbl_80261D80[];
    extern const char lbl_801F6F14[];
    extern int func_801B7E38(const char *, ...);
    extern int fn_801C91F8(const char *);
    extern void *fn_8000B780(void *);
    extern int fn_8000B5AC(void *);
    void *queue = lbl_80261D80;
    int special = 0;
    int entry;
    struct NewDiscRequest *request;

    if (((struct LoaderContext *)lbl_803381B0)->field_a9c != 0) {
        func_801B7E38(lbl_801F6F14);
        ((struct LoaderContext *)lbl_803381B0)->field_a98 = 0;
        ((struct LoaderContext *)lbl_803381B0)->field_a9c = 0;
        ((struct LoaderContext *)lbl_803381B0)->field_aa0 = 0;
    }
    if (mode & 0x100) {
        special = 1;
        mode &= ~0x100;
    }
    entry = fn_801C91F8(name);
    if (entry == -1)
        return -1;
    request = fn_8000B780(queue);
    if (request == 0)
        return -2;
    request->entry = entry;
    request->destination = destination;
    request->length = length;
    request->field60 = 0;
    request->offset = offset;
    request->priority = priority;
    request->mode = mode;
    if (special)
        request->flags |= 0x80000000u;
    return fn_8000B5AC(request);
}

int fn_8000B5AC(void *request)
{
    struct QueueRequest {
        unsigned char pad0[0x44];
        struct QueueRequest *previous;
        struct QueueRequest *next;
        unsigned char pad4c[0x40];
        unsigned short priority;
        unsigned char completion_index;
    };
    struct RequestQueue {
        unsigned char pad[0x14];
        struct QueueRequest *pending;
    };
    extern unsigned short lbl_80261D80[];
    struct RequestQueue *queue = (struct RequestQueue *)lbl_80261D80;
    struct QueueRequest *entry = request;
    struct QueueRequest *current;

    if (queue->pending == 0) {
        queue->pending = entry;
        entry->next = 0;
        entry->previous = 0;
    } else {
        current = queue->pending;
        while (1) {
            if (entry->priority < current->priority) {
                entry->next = current;
                entry->previous = current->previous;
                current->previous = entry;
                if (queue->pending == current)
                    queue->pending = entry;
                else
                    entry->previous->next = entry;
                break;
            }
            if (current->next == 0) {
                current->next = entry;
                entry->previous = current;
                entry->next = 0;
                break;
            }
            current = current->next;
        }
    }
    lbl_802630C0[entry->completion_index].field0 = 1;
    return entry->completion_index;
}

int fn_8000B650(void)
{
    struct QueuedDiscRequest {
        unsigned char padding[0x48];
        struct QueuedDiscRequest *next;
    };
    struct DiscQueue {
        unsigned char padding[0x10];
        struct QueuedDiscRequest *active;
        struct QueuedDiscRequest *pending;
    };
    extern unsigned short lbl_80261D80[];
    extern void fn_8000B3CC(void);
    extern void fn_800E32FC(int, void (*)(void));
    extern int fn_8000B8B8(void);
    struct DiscQueue *queue = (struct DiscQueue *)lbl_80261D80;
    if (queue->active == 0 && queue->pending != 0) {
        queue->active = queue->pending;
        queue->pending = queue->pending->next;
        fn_800E32FC(1, fn_8000B3CC);
    }
    return fn_8000B8B8();
}

extern unsigned short lbl_80261D80[];

void fn_8000B6AC(void)
{
    lbl_80261D80[2] &= ~1;
}

int fn_8000B6C4(void)
{
    struct CancelRequest {
        volatile unsigned int flags;
        unsigned char pad4[0x44];
        struct CancelRequest *next;
        unsigned char pad4c[0x42];
        unsigned char completion_index;
    };
    struct CancelQueue {
        unsigned char pad0[4];
        unsigned short flags;
        unsigned char pad6[0xa];
        struct CancelRequest *active;
        struct CancelRequest *pending;
    };
    extern unsigned short lbl_80261D80[];
    extern void fn_801D3570(void);
    extern int fn_801CBE4C(void (*)());
    extern void fn_8000B6AC(void);
    struct CancelQueue *queue = (struct CancelQueue *)lbl_80261D80;
    struct CancelRequest *request = queue->pending;
    queue->pending = 0;
    while (request != 0) {
        request->flags = 0;
        lbl_802630C0[request->completion_index].field0 = 0x40;
        request = request->next;
    }
    {
        struct CancelRequest *active = queue->active;
        if (active != 0) {
            while (active->flags & 0x40000000u) {}
            fn_801D3570();
            active->flags = 0;
        }
    }
    queue->flags |= 1;
    fn_801CBE4C(fn_8000B6AC);
    while ((short)(*(volatile unsigned short *)&queue->flags << 15) < 0) {}
    queue->active = 0;
    return 1;
}

void *fn_8000B780(void *arg)
{
    struct AllocationRequest {
        unsigned int flags;
        unsigned char pad[0x8a];
        unsigned char completion_index;
        unsigned char tail[5];
    };
    struct AllocationQueue {
        unsigned char pad[2];
        unsigned char next_index;
    };
    extern unsigned char lbl_80261DC4[];
    extern void *memset_like(void *, int, int, ...);
    struct AllocationQueue *queue = arg;
    int request;

    int i;
    for (i = 0; i < 32; ++i) {
        request = (int)lbl_80261DC4 + i * 0x94;
        if (((volatile struct AllocationRequest *)lbl_80261DC4)[i].flags == 0) {
            memset_like((void *)request, 0, 0x94);
            ((volatile struct AllocationRequest *)lbl_80261DC4)[i].flags = 1;
            ((struct AllocationRequest *)request)->completion_index = queue->next_index;
            queue->next_index = (queue->next_index + 1) % 32;
            memset_like((void *)&lbl_802630C0[((struct AllocationRequest *)request)->completion_index], 0, 16);
            return (void *)request;
        }
    }
    return 0;
}

int fn_8000B844(int index, unsigned int *field4, unsigned int *aram_bytes, unsigned int *fieldC)
{
    int flags = (unsigned char) lbl_802630C0[index].field0;
    if (flags & 0x80) {
        if (field4)
            *field4 = lbl_802630C0[index].field4;
        if (aram_bytes)
            *aram_bytes = lbl_802630C0[index].aram_bytes;
        if (fieldC)
            *fieldC = lbl_802630C0[index].fieldC;
        return 1;
    }
    if (flags & 0x40)
        return -1;
    return 0;
}

int fn_8000B8B8(void)
{
    extern int fn_801CB9F4(void);
    extern void fn_801D03F4(int, int);
    extern int fn_80120964(void);
    extern void fn_800E50A4(int);
    extern void fn_800E2074(void);
    extern void fn_800F8D7C(void);
    extern void fn_8000BF5C(void);
    extern void fn_8000C1A8(int);
    extern void fn_800E22A8(void);
    extern void fn_800E1B1C(void);
    extern void fn_801CE00C(void);
    extern unsigned int fn_801CEF14(void);
    extern signed char lbl_8020E714[];
    extern unsigned int lbl_803381B4;
    extern signed char *lbl_803381B0;
    int first;
    int running;
    int screen;

    running = 1;
    first = 1;

    do {
        int status = fn_801CB9F4();
        screen = -1;
        switch (status) {
        case 0: running = 0; break;
        case 1: running = 0; break;
        case -1: screen = 0; break;
        case 5: screen = 1; break;
        case 4: screen = 2; break;
        case 6: screen = 3; break;
        case 11: screen = 4; break;
        case 7: break;
        default: break;
        }
        if (screen != -1) {
            if (first) {
                fn_801D03F4(0, 2);
                first = 0;
                fn_801D03F4(1, 2);
                fn_801D03F4(2, 2);
                fn_801D03F4(3, 2);
                fn_80120964();
                if (lbl_803381B4 & 0x1000)
                    fn_800E50A4(120);
                else
                    fn_800E50A4(60);
            }
            fn_800E2074();
            fn_800F8D7C();
            fn_8000BF5C();
            fn_8000C1A8(lbl_8020E714[screen]);
            fn_800E22A8();
            if (screen != 0) {
                fn_800E1B1C();
                if (lbl_803381B4 & 0x08000000)
                    return 0;
            }
            while (fn_801CEF14() < *(unsigned int *)(lbl_803381B0 + 0xd0) + 1)
                fn_801CE00C();
            *(unsigned int *)(lbl_803381B0 + 0xd0) = fn_801CEF14();
        }
    } while (running);
    return 1;
}

void fn_8000BA48(void)
{
    struct LoadingEffect {
        unsigned char pad0[0x44];
        float y;
        unsigned char pad48[0x50];
        float scale;
    };
    struct LoadingState {
        signed char stage;
        signed char frames;
        signed char cycles;
        signed char image;
        struct LoadingEffect *first;
        struct LoadingEffect *second;
    };
    struct LoadingPosition { float x, y, z; };
    extern unsigned char lbl_80263660[];
    extern unsigned int lbl_803381B4;
    extern signed char *lbl_803381B0;
    extern unsigned char lbl_8020E720[];
    extern const struct LoadingPosition lbl_801F6F40;
    extern void fn_800C468C(int);
    extern void fn_800C4898(void *, int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_800C46C4(void);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void fn_8019CAC0(void *);
    struct LoadingState *state = (struct LoadingState *)lbl_80263660;
    if (lbl_803381B4 & 0x400000)
        return;
    switch (state->stage) {
    case 0:
        *(float *)(lbl_803381B0 + 0x52478) = 1.0f;
        fn_800C468C(0);
        fn_800C4898(lbl_8020E720, 1);
        ++state->stage;
        /* Fall through: initialize the first effect immediately. */
    case 1:
        {
            float position[3];
            position[0] = 256.0f;
            position[1] = 224.0f;
            position[2] = 0.0f;
            state->first = fn_800C5228(0x3c6, 0, position, 0x10);
            ++state->stage;
            state->frames = 0;
            state->cycles = 0;
            fn_800C46C4();
        }
        /* Fall through: animate on the creation frame. */
    case 2:
        if ((unsigned char)((unsigned int)fn_8019D630() % 12) == 0)
            state->first->y = fn_8019D704() * 2.0f + 224.0f;
        state->first->scale = fn_8019D704() * 0.01f + 3.0f;
        if (++state->frames > 2) {
            fn_800C46C4();
            state->frames = 0;
            if (++state->cycles > 13) {
                state->cycles = 0;
                if (state->image & 0x80)
                    state->stage = 6;
                else
                    ++state->stage;
                fn_8019CAC0(state->first);
            }
        }
        break;
    case 3:
        if (++state->frames <= 2)
            break;
        {
            struct LoadingPosition position = lbl_801F6F40;
            state->second = fn_800C5228(state->image + 0x3c7, 0, (float *)&position, 15);
            fn_800C46C4();
            state->frames = 0;
            ++state->stage;
        }
        /* Fall through: animate on the creation frame. */
    case 4:
        if ((unsigned char)((unsigned int)fn_8019D630() % 12) == 0)
            state->second->y = fn_8019D704() * 2.0f + 224.0f;
        state->second->scale = fn_8019D704() * 0.01f + 1.2f;
        fn_800C46C4();
        if (++state->frames > 12) {
            state->frames = 0;
            fn_8019CAC0(state->second);
            --state->image;
            ++state->stage;
        }
        break;
    case 5:
        if (++state->frames > 12)
            state->stage = 1;
        break;
    case 6:
        break;
    }
}

void fn_8000BD5C(void)
{
    struct LoadingDisplay {
        signed char stage;
        unsigned char padding[3];
        void *first;
        void *second;
    };
    extern unsigned char lbl_80263660[];
    extern unsigned int lbl_803381B4;
    extern signed char *lbl_803381B0;
    extern void fn_8000BA48(void);
    extern void fn_800E3330(int);
    extern void fn_8019CAC0(void *);
    extern void *memset_like(void *, int, int, ...);
    struct LoadingDisplay *display;

    if (!(lbl_803381B4 & 0x00400000)) {
        while (*(signed char *)lbl_80263660 != 0 && *(signed char *)lbl_80263660 != 6) {
            fn_8000BA48();
            fn_800E3330(1);
        }
    }
    display = (struct LoadingDisplay *)lbl_80263660;
    {
        unsigned int *flags = &lbl_803381B4;
        *flags &= ~0x00400000;
    }
    if (display->first != 0)
        fn_8019CAC0(display->first);
    if (display->second != 0)
        fn_8019CAC0(display->second);
    memset_like(display, 0, 12);
    lbl_803381B0[0xd8] = lbl_803381B0[0xc8c];
    lbl_803381B0[0xd9] = lbl_803381B0[0xc8d];
}

void fn_8000BE1C(int fallback)
{
    struct LoadingEntry {
        unsigned char current0;
        unsigned char current1;
        signed char next0;
        unsigned char next1;
        signed char result;
    };
    extern struct LoadingEntry lbl_80213F00[];
    extern unsigned char lbl_80263660[];
    extern unsigned char lbl_80263663[];
    extern signed char *lbl_803381B0;
    extern unsigned int lbl_803381B4;
    struct LoadingEntry *entry;
    unsigned char *context;
    int result;
    int i;
    int next0;

    if (lbl_80263660[0] != 0)
        return;
    result = 0;
    entry = lbl_80213F00;
    context = (unsigned char *)lbl_803381B0;
    next0 = (signed char)context[0xc8c];
    i = 43;
    do {
        if (entry->next0 == next0 &&
            entry->next1 == context[0xc8d] &&
            entry->current0 == context[0xd8] &&
            entry->current1 == context[0xd9]) {
            result = entry->result;
            break;
        }
        ++entry;
    } while (--i);
    if (result == -1) {
        unsigned int *flags = &lbl_803381B4;
        *flags |= 0x00400000;
    } else if (result == -2) {
        result = context[0x160] == 0 ? 5 : 3;
    } else if (context[0xc8c] == 8) {
        if (result == 0)
            result = 1;
    } else if (result == 0) {
        result = fallback;
    }
    lbl_80263663[0] = result - 1;
}

void fn_8000BF14(void)
{
    extern void *memset_like(void *, int, int, ...);
    extern unsigned char lbl_80263660[];
    extern signed char *lbl_803381B0;

    memset_like(lbl_80263660, 0, 12);
    lbl_803381B0[0xd8] = -1;
    lbl_803381B0[0xd9] = -1;
}

void fn_8000BF5C(void)
{
    extern void fn_801C8BC8(void *, float, float, float, float, float, float);
    extern void fn_801EDE70(void *, int);
    extern void fn_801C8398(void *);
    extern void fn_801EE044(void *, unsigned int);
    extern void fn_801EE0E4(unsigned int);
    extern void fn_801EA9B8(int);
    extern void fn_801EDA1C(int, int, int);
    extern void fn_801EDA50(int);
    extern void fn_801ED374(int, unsigned char, int, int, unsigned char);
    extern void fn_801ED624(unsigned char);
    extern void fn_801EB870(unsigned char);
    extern void fn_801A8B38(unsigned char, int);
    extern void fn_801ED44C(int, int, int, int);
    extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);
    extern void fn_801ED970(int, int, int, int);
    float projection[16];
    float model[12];

    fn_801C8BC8(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    fn_801EDE70(projection, 1);
    fn_801C8398(model);
    fn_801EE044(model, 0);
    fn_801EE0E4(0);
    fn_801EA9B8(2);
    fn_801EDA1C(1, 3, 1);
    fn_801EDA50(1);
    fn_801ED374(7, 0, 0, 7, 0);
    fn_801ED624(1);
    fn_801EB870(1);
    fn_801A8B38(0, 0);
    fn_801ED44C(0, 0, 0, 4);
    fn_801EB8B4(4, 0, 1, 1, 0, 0, 2);
    fn_801ED970(1, 4, 5, 0);
}

void fn_8000C078(void)
{
    struct TextGroup {
        short count;
        short continuation;
        unsigned char *text;
    };
    extern struct TextGroup lbl_80213FD8[];
    extern unsigned char *lbl_80263340[];
    extern unsigned char lbl_80263390[][0x24];
    extern unsigned int fn_801C0704(void *, void *);
    extern unsigned char *fn_8000C14C(unsigned char *, void *, unsigned int *);
    extern void func_801BEECC(void *, unsigned int);
    unsigned char *destination = (unsigned char *)0x804e0000;
    unsigned int width;
    unsigned int group;
    struct TextGroup *entry;

    fn_801C0704((void *)0x808d0000, (void *)0x80960f00);
    entry = lbl_80213FD8;
    for (group = 0; group <= 12; ++entry, ++group) {
        unsigned char *text = entry->text;
        int i;
        lbl_80263340[group] = destination;
        for (i = 0; i < entry->count; ++i) {
            text = fn_8000C14C(text, destination, &width);
            func_801BEECC(destination, 0x120);
            destination += 0x120;
            lbl_80263390[group][i] = width;
        }
    }
}

unsigned char *fn_8000C14C(unsigned char *text, void *destination, unsigned int *width)
{
    extern void *memset_like(void *, int, int, ...);
    extern unsigned char *fn_801C0A38(unsigned char *, void *, int, int, unsigned int *);

    memset_like(destination, 0, 0x120);
    text = fn_801C0A38(text, destination, 0, 6, width);
    return text;
}

void fn_8000C1A8(int group)
{
    struct TextGroup {
        short count;
        short continuation;
        unsigned char *text;
    };
    extern struct TextGroup lbl_80213FD8[];
    extern unsigned char *lbl_80263340[];
    extern unsigned char lbl_80263390[][0x24];
    extern void fn_8000C398(void *);
    extern void fn_801EA754(int, int, unsigned short);
    struct Fifo {
        unsigned char padding[0x8000];
        union { short s16; signed char s8; } data;
    };
    inline void position(short px, short py, short pz)
    {
        ((volatile struct Fifo *)0xcc000000)->data.s16 = px;
        ((volatile struct Fifo *)0xcc000000)->data.s16 = py;
        ((volatile struct Fifo *)0xcc000000)->data.s16 = pz;
    }
    inline void color(signed char r, signed char g, signed char b, signed char a)
    {
        ((volatile struct Fifo *)0xcc000000)->data.s8 = r;
        ((volatile struct Fifo *)0xcc000000)->data.s8 = g;
        ((volatile struct Fifo *)0xcc000000)->data.s8 = b;
        ((volatile struct Fifo *)0xcc000000)->data.s8 = a;
    }
    inline void texcoord(short u, short v)
    {
        ((volatile struct Fifo *)0xcc000000)->data.s16 = u;
        ((volatile struct Fifo *)0xcc000000)->data.s16 = v;
    }
    struct TextGroup *entry;
    short row = 0;
    do {
        unsigned char *image = lbl_80263340[group + row];
        short y = row * 24 + 200;
        short x = 30;
        int i;
        int more;
        entry = &lbl_80213FD8[group + row];
        i = 0;
        if (i < entry->count)
        do {
            fn_8000C398(image);
            image += 0x120;
            fn_801EA754(0x80, 0, 4);
            position(x, y, 0);
            color(-1, -1, -1, -1);
            texcoord(0, 0);
            position(x + 20, y, 0);
            color(-1, -1, -1, -1);
            texcoord(24, 0);
            position(x + 20, y + 24, 0);
            color(-1, -1, -1, -1);
            texcoord(24, 24);
            position(x, y + 24, 0);
            color(-1, -1, -1, -1);
            x = (float)x + (float)(signed char)lbl_80263390[group + row][i] * 0.8333333f;
            /* Keep the loop test before the final texture-coordinate writes. */
            more = ++i < entry->count;
            texcoord(0, 24);
        } while (more);
        ++row;
    } while (entry->continuation != 0);
}

extern void fn_801E9EB0(int);
extern void fn_801EBC08(void *, void *, unsigned short, unsigned short, unsigned int, int, int, unsigned char);
extern void fn_801EBEC4(void *, unsigned int, unsigned int, float, float, float, unsigned char, unsigned char, int);
extern void fn_801EC1F8(void *, int);
extern void fn_801C872C(float *, float, float, float);
extern void fn_801EE11C(float *, int, int);
extern void fn_801E9BE0(int, int, int, int, int, int);
extern void fn_801E9120(void);
extern void fn_801E8730(int, int);
extern void fn_801E9158(int, int, int, int, unsigned char);

void fn_8000C398(void *image)
{
    float matrix[12];
    unsigned int texture[8];

    fn_801E9EB0(1);
    fn_801EBC08(texture, image, 24, 24, 0, 0, 0, 0);
    fn_801EBEC4(texture, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_801EC1F8(texture, 0);
    fn_801C872C(matrix, 10.666667f, 10.666667f, 1.0f);
    fn_801EE11C(matrix, 30, 1);
    fn_801E9BE0(0, 1, 4, 30, 0, 125);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(11, 1);
    fn_801E8730(13, 1);
    fn_801E9158(0, 9, 1, 3, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    fn_801E9158(0, 13, 1, 3, 8);
}
