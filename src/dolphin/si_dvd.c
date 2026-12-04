#include "include_asm.h"

/* The preceding SDK PSMTXInverse affects MWCC register allocation in these
 * three C routines. Its separate section is compiler context only. The
 * linked inverse remains the retained assembly at 0x801C84E0. */
#pragma push /* context for fn_801C85D8 fn_801C87F8 fn_801C8984 */
#pragma section code_type ".mtxctx"
asm unsigned int PSMTXInverse(register const float src[3][4], register float inv[3][4])
{
    psq_l f0, 0(src), 1, 0;
    psq_l f1, 4(src), 0, 0;
    psq_l f2, 16(src), 1, 0;
    ps_merge10 f6, f1, f0;
    psq_l f3, 20(src), 0, 0;
    psq_l f4, 32(src), 1, 0;
    ps_merge10 f7, f3, f2;
    psq_l f5, 36(src), 0, 0;
    ps_mul f11, f3, f6;
    ps_mul f13, f5, f7;
    ps_merge10 f8, f5, f4;
    ps_msub f11, f1, f7, f11;
    ps_mul f12, f1, f8;
    ps_msub f13, f3, f8, f13;
    ps_mul f10, f3, f4;
    ps_msub f12, f5, f6, f12;
    ps_mul f9, f0, f5;
    ps_mul f8, f1, f2;
    ps_sub f6, f6, f6;
    ps_msub f10, f2, f5, f10;
    ps_mul f7, f0, f13;
    ps_msub f9, f1, f4, f9;
    ps_madd f7, f2, f12, f7;
    ps_msub f8, f0, f3, f8;
    ps_madd f7, f4, f11, f7;
    ps_cmpo0 cr0, f7, f6;
    bne skip_return;
    li r3, 0;
    blr;
skip_return:
    fres f0, f7;
    ps_add f6, f0, f0;
    ps_mul f5, f0, f0;
    ps_nmsub f0, f7, f5, f6;
    lfs f1, 12(src);
    ps_muls0 f13, f13, f0;
    lfs f2, 28(src);
    ps_muls0 f12, f12, f0;
    lfs f3, 44(src);
    ps_muls0 f11, f11, f0;
    ps_merge00 f5, f13, f12;
    ps_muls0 f10, f10, f0;
    ps_merge11 f4, f13, f12;
    ps_muls0 f9, f9, f0;
    psq_st f5, 0(inv), 0, 0;
    ps_mul f6, f13, f1;
    psq_st f4, 16(inv), 0, 0;
    ps_muls0 f8, f8, f0;
    ps_madd f6, f12, f2, f6;
    psq_st f10, 32(inv), 1, 0;
    ps_nmadd f6, f11, f3, f6;
    psq_st f9, 36(inv), 1, 0;
    ps_mul f7, f10, f1;
    ps_merge00 f5, f11, f6;
    psq_st f8, 40(inv), 1, 0;
    ps_merge11 f4, f11, f6;
    psq_st f5, 8(inv), 0, 0;
    ps_madd f7, f9, f2, f7;
    psq_st f4, 24(inv), 0, 0;
    ps_nmadd f7, f8, f3, f7;
    li r3, 1;
    psq_st f7, 44(inv), 1, 0;
}
#pragma section code_type ".text"
#pragma pop

extern float func_801B5D1C(float angle);
extern float func_801B5C1C(float angle);
extern void fn_801C8648(float *m, char axis, float sine, float cosine);

/* PSMTXRotRad */
void fn_801C85D8(register float *m, register char axis, register float rad)
{
    float s = func_801B5D1C(rad);
    float c = func_801B5C1C(rad);

    fn_801C8648(m, axis, s, c);
}

extern void fn_801C8CC4(const float *, float *);
extern void fn_801C8D6C(const float *, const float *, float *);

/* Adapted from MKDD SDK C_MTXLookAt; retain the established float-pointer ABI. */
void fn_801C87F8(float *matrix, float *camPos, float *camUp, float *target)
{
    float vLook[3];
    float vRight[3];
    float vUp[3];
    float (*m)[4] = (float (*)[4])matrix;

    vLook[0] = camPos[0] - target[0];
    vLook[1] = camPos[1] - target[1];
    vLook[2] = camPos[2] - target[2];
    fn_801C8CC4(vLook, vLook);
    fn_801C8D6C(camUp, vLook, vRight);
    fn_801C8CC4(vRight, vRight);
    fn_801C8D6C(vLook, vRight, vUp);
    m[0][0] = vRight[0];
    m[0][1] = vRight[1];
    m[0][2] = vRight[2];
    m[0][3] = -((camPos[2] * vRight[2]) + ((camPos[0] * vRight[0]) + (camPos[1] * vRight[1])));
    m[1][0] = vUp[0];
    m[1][1] = vUp[1];
    m[1][2] = vUp[2];
    m[1][3] = -((camPos[2] * vUp[2]) + ((camPos[0] * vUp[0]) + (camPos[1] * vUp[1])));
    m[2][0] = vLook[0];
    m[2][1] = vLook[1];
    m[2][2] = vLook[2];
    m[2][3] = -((camPos[2] * vLook[2]) + ((camPos[0] * vLook[0]) + (camPos[1] * vLook[1])));
}

extern float fn_801F6208(float angle);
extern const float lbl_80339598;
extern const float lbl_8033959C;
extern const float lbl_803395A0;
extern const float lbl_803395B0;
extern const float lbl_803395B4;

/* C_MTXLightPerspective */
void fn_801C8984(float *matrix, float fovY, float aspect, float scaleS,
                 float scaleT, float transS, float transT)
{
    float (*m)[4] = (float (*)[4])matrix;
    float angle;
    float cot;

    angle = lbl_803395A0 * fovY;
    angle = lbl_803395B4 * angle;
    cot = lbl_80339598 / fn_801F6208(angle);

    m[0][0] = scaleS * (cot / aspect);
    m[0][1] = lbl_8033959C;
    m[0][2] = -transS;
    m[0][3] = lbl_8033959C;
    m[1][0] = lbl_8033959C;
    m[1][1] = cot * scaleT;
    m[1][2] = -transT;
    m[1][3] = lbl_8033959C;
    m[2][0] = lbl_8033959C;
    m[2][1] = lbl_8033959C;
    m[2][2] = lbl_803395B0;
    m[2][3] = lbl_8033959C;
}

typedef signed long sdk_fn_801CC2EC_s32;
typedef unsigned char sdk_fn_801CC2EC_u8;
typedef unsigned long sdk_fn_801CC2EC_u32;
typedef int sdk_fn_801CC2EC_BOOL;
typedef struct sdk_fn_801CC2EC_DVDDiskID
{
char gameName[4];
char company[2];
sdk_fn_801CC2EC_u8 diskNumber;
sdk_fn_801CC2EC_u8 gameVersion;
sdk_fn_801CC2EC_u8 streaming;
sdk_fn_801CC2EC_u8 streamingBufSize;
sdk_fn_801CC2EC_u8 padding[22];
} sdk_fn_801CC2EC_DVDDiskID;
typedef struct sdk_fn_801CC2EC_DVDCommandBlock sdk_fn_801CC2EC_DVDCommandBlock;
typedef void (*sdk_fn_801CC2EC_DVDCBCallback)(sdk_fn_801CC2EC_s32 result, sdk_fn_801CC2EC_DVDCommandBlock *block);
struct sdk_fn_801CC2EC_DVDCommandBlock
{
sdk_fn_801CC2EC_DVDCommandBlock *next;
sdk_fn_801CC2EC_DVDCommandBlock *prev;
sdk_fn_801CC2EC_u32 command;
sdk_fn_801CC2EC_s32 state;
sdk_fn_801CC2EC_u32 offset;
sdk_fn_801CC2EC_u32 length;
void *addr;
sdk_fn_801CC2EC_u32 currTransferSize;
sdk_fn_801CC2EC_u32 transferredSize;
sdk_fn_801CC2EC_DVDDiskID *id;
sdk_fn_801CC2EC_DVDCBCallback callback;
void *userData;
};

sdk_fn_801CC2EC_BOOL __DVDDequeueWaitingQueue(sdk_fn_801CC2EC_DVDCommandBlock *block)
{
sdk_fn_801CC2EC_BOOL enabled;
sdk_fn_801CC2EC_DVDCommandBlock *prev;
sdk_fn_801CC2EC_DVDCommandBlock *next;
enabled = fn_801C0D3C();
prev = block->prev;
next = block->next;
if ((prev == (sdk_fn_801CC2EC_DVDCommandBlock *)0 ) || (next == (sdk_fn_801CC2EC_DVDCommandBlock *)0 ))
{
fn_801C0D64(enabled);
return 0 ;
}
prev->next = next;
next->prev = prev;
fn_801C0D64(enabled);
return 1 ;
}

typedef signed long sdk_fn_801CB9A8_s32;
typedef unsigned char sdk_fn_801CB9A8_u8;
typedef unsigned long sdk_fn_801CB9A8_u32;
typedef int sdk_fn_801CB9A8_BOOL;
typedef struct sdk_fn_801CB9A8_DVDDiskID
{
char gameName[4];
char company[2];
sdk_fn_801CB9A8_u8 diskNumber;
sdk_fn_801CB9A8_u8 gameVersion;
sdk_fn_801CB9A8_u8 streaming;
sdk_fn_801CB9A8_u8 streamingBufSize;
sdk_fn_801CB9A8_u8 padding[22];
} sdk_fn_801CB9A8_DVDDiskID;
typedef struct sdk_fn_801CB9A8_DVDCommandBlock sdk_fn_801CB9A8_DVDCommandBlock;
typedef void (*sdk_fn_801CB9A8_DVDCBCallback)(sdk_fn_801CB9A8_s32 result, sdk_fn_801CB9A8_DVDCommandBlock *block);
struct sdk_fn_801CB9A8_DVDCommandBlock
{
sdk_fn_801CB9A8_DVDCommandBlock *next;
sdk_fn_801CB9A8_DVDCommandBlock *prev;
sdk_fn_801CB9A8_u32 command;
sdk_fn_801CB9A8_s32 state;
sdk_fn_801CB9A8_u32 offset;
sdk_fn_801CB9A8_u32 length;
void *addr;
sdk_fn_801CB9A8_u32 currTransferSize;
sdk_fn_801CB9A8_u32 transferredSize;
sdk_fn_801CB9A8_DVDDiskID *id;
sdk_fn_801CB9A8_DVDCBCallback callback;
void *userData;
};

sdk_fn_801CB9A8_s32 DVDGetCommandBlockStatus(const sdk_fn_801CB9A8_DVDCommandBlock *block)
{
sdk_fn_801CB9A8_BOOL enabled;
sdk_fn_801CB9A8_s32 retVal;
enabled = fn_801C0D3C();
if (block->state == 3)
{
retVal = 1;
}
else
{
retVal = block->state;
}
fn_801C0D64(enabled);
return retVal;
}

typedef signed long sdk_fn_801C76E4_s32;
typedef unsigned long sdk_fn_801C76E4_u32;
typedef volatile sdk_fn_801C76E4_u32 sdk_fn_801C76E4_vu32;
extern sdk_fn_801C76E4_vu32 sdk_fn_801C76E4___SIRegs[64] : 0xCC006400;

void SISetCommand(sdk_fn_801C76E4_s32 chan, sdk_fn_801C76E4_u32 command) { sdk_fn_801C76E4___SIRegs[3 * chan] = command; }

typedef unsigned long sdk_fn_801C76F8_u32;
typedef volatile sdk_fn_801C76F8_u32 sdk_fn_801C76F8_vu32;
extern sdk_fn_801C76F8_vu32 sdk_fn_801C76F8___SIRegs[64] : 0xCC006400;

void SITransferCommands(void) { sdk_fn_801C76F8___SIRegs[14] = 0x80000000; }

typedef unsigned char sdk_fn_801CBF38_u8;
typedef unsigned long sdk_fn_801CBF38_u32;
typedef struct sdk_fn_801CBF38_DVDDiskID
{
char gameName[4];
char company[2];
sdk_fn_801CBF38_u8 diskNumber;
sdk_fn_801CBF38_u8 gameVersion;
sdk_fn_801CBF38_u8 streaming;
sdk_fn_801CBF38_u8 streamingBufSize;
sdk_fn_801CBF38_u8 padding[22];
} sdk_fn_801CBF38_DVDDiskID;

sdk_fn_801CBF38_DVDDiskID *DVDGetCurrentDiskID(void) { return (sdk_fn_801CBF38_DVDDiskID *)((void *)((sdk_fn_801CBF38_u32)(0) + (0x8000 << 16))) ; }

/* SIInterruptHandler shape; corroborated by pinned MKDD SIBios.c. */
typedef void (*SIHandlerCallback)(signed long, unsigned long, void *);
typedef struct SIHandlerPacket {
    signed long chan;
    void *output;
    unsigned long outputBytes;
    void *input;
    unsigned long inputBytes;
    SIHandlerCallback callback;
    signed long long fire;
} SIHandlerPacket;
typedef struct SIHandlerBss {
    SIHandlerPacket packet[4];
    unsigned char alarm[4][40];
    unsigned char reserved[0x80];
    void (*handler[4])(short, void *);
    unsigned char input[0x30];
    volatile unsigned long vcount[4];
} SIHandlerBss;
typedef struct SIHandlerData {
    unsigned char reserved[0x44];
    signed long chan;
    unsigned long poll;
    unsigned long inputBytes;
    void *input;
    SIHandlerCallback callback;
    unsigned long type[4];
} SIHandlerData;
extern unsigned char lbl_80317920[0x80];
extern unsigned char lbl_8024DAC0[];
extern unsigned long lbl_80338338;
extern unsigned long fn_801C6B10(void);
extern signed long long fn_801C3FE0(void);
extern int fn_801C745C(signed long, void *, unsigned long, void *, unsigned long, SIHandlerCallback);
struct OSAlarm;
extern void func_801BE52C(struct OSAlarm *alarm);
extern int fn_801C7AA0(signed long, void *, unsigned long, void *, unsigned long, SIHandlerCallback, signed long long);
extern void fn_801C7C0C(signed long, unsigned long, void *);
extern unsigned long fn_801CF02C(void);
extern int fn_801C787C(signed long);

unsigned long fn_801C6B10(void)
{
    extern signed long long lbl_80317A60[4];
    extern signed long long lbl_80317A40[4];
    SIHandlerData *data = (SIHandlerData *)lbl_8024DAC0;
    unsigned long sr;
    unsigned char *input;
    volatile unsigned long *inputBytes;
    unsigned long length;
    unsigned long i;
    unsigned long temp;
    sr = sdk_fn_801C76E4___SIRegs[14];
    {
        unsigned long reg;

        reg = sdk_fn_801C76E4___SIRegs[13];
        reg |= 0x80000000;
        reg &= ~1;
        sdk_fn_801C76E4___SIRegs[13] = reg;
    }

    if (data->chan != -1) {
        lbl_80317A60[data->chan] = fn_801C3FE0();
        inputBytes = &data->inputBytes;
        input = data->input;
        length = *inputBytes / sizeof(unsigned long);
        for (i = 0; i < length; i++) {
            *(unsigned long *)input = sdk_fn_801C76E4___SIRegs[i + 32];
            input += sizeof(unsigned long);
        }

        length = *inputBytes & 3;
        if (length != 0) {
            temp = sdk_fn_801C76E4___SIRegs[i + 32];
            for (i = 0; i < length; i++) {
                *input++ = temp >> ((3 - i) * 8);
            }
        }

        if (sdk_fn_801C76E4___SIRegs[13] & 0x20000000) {
            sr >>= (3 - data->chan) * 8;
            sr &= 0xF;
            if ((sr & 8) != 0 && (data->type[data->chan] & 0x80) == 0) {
                data->type[data->chan] = 8;
            }

            if (sr == 0) {
                sr = 4;
            }
        } else {
            lbl_80317A40[data->chan] = fn_801C3FE0();
            sr = 0;
        }

        data->chan = -1;
    }

    return sr;
}

extern inline int SIHandlerBusyAt(signed long chan, SIHandlerBss *bss, SIHandlerData *data) { return (bss->packet[chan].chan != -1 || data->chan == chan); }

extern inline void SIHandlerNext(signed long chan, SIHandlerBss *bss)
        {
            int i;
            SIHandlerPacket *packet;
            for (i = 0; i < 4; ++i) {
                ++chan;
                chan %= 4;
                packet = &bss->packet[chan];
                if (packet->chan != -1 && packet->fire <= fn_801C3FE0()) {
                    if (fn_801C745C(packet->chan, packet->output, packet->outputBytes,
                                   packet->input, packet->inputBytes, packet->callback)) {
                        unsigned char *alarm = (unsigned char *)bss + chan * 40;
                        func_801BE52C((struct OSAlarm *)(alarm += 0x80));
                        packet->chan = -1;
                    }
                    break;
                }
            }
        }


extern void fn_801C6E0C(short interrupt, void *context);

void fn_801C6E0C(short interrupt, void *context)
{
    unsigned long reg;
    SIHandlerBss *bss = (SIHandlerBss *)lbl_80317920;
    SIHandlerData *data = (SIHandlerData *)lbl_8024DAC0;

    reg = sdk_fn_801C76E4___SIRegs[13];
    if ((reg & 0xc0000000) == 0xc0000000) {
        signed long chan;
        unsigned long sr;
        SIHandlerCallback callback;
        chan = data->chan;
        sr = fn_801C6B10();
        callback = data->callback;
        data->callback = 0;
        SIHandlerNext(chan, bss);
        if (callback) callback(chan, sr, context);
        sr = sdk_fn_801C76E4___SIRegs[14];
        sr &= 0xf000000 >> (8 * chan);
        sdk_fn_801C76E4___SIRegs[14] = sr;
        {
            unsigned long *type = (unsigned long *)data + chan;
            if (*(type += 22) == 0x80 && !SIHandlerBusyAt(chan, bss, data)) {
                fn_801C7AA0(chan, &lbl_80338338, 1, type, 3, fn_801C7C0C,
                           (65 * ((*(unsigned long *)0x800000f8 / 4) / 125000)) / 8);
            }
        }
    }
    if ((reg & 0x18000000) == 0x18000000) {
        register volatile unsigned long *cursor;
        register volatile unsigned long *counts;
        register unsigned long *poll;
        register void (**handlers)(short, void *);
        unsigned long pollingReg;
        int i;
        unsigned long half;
        unsigned long x;
        unsigned long vcount = fn_801CF02C() + 1;
        counts = bss->vcount;
        poll = (unsigned long *)data;
        cursor = counts;
        x = (*(poll += 18) & 0x03ff0000) >> 16;
        for (i = 0; i < 4; ++i) {
            if (fn_801C787C(i)) *cursor = vcount;
            ++cursor;
        }
        half = x / 2;
        pollingReg = *poll;
        for (i = 0; i < 4; ++i) {
            if (!(pollingReg & (0x80000000 >> (31 - 7 + i)))) continue;
            if (counts[i] == 0 || counts[i] + half < vcount) return;
        }
        i = 0;
        counts[0] = i;
        bss->vcount[1] = i;
        bss->vcount[2] = i;
        bss->vcount[3] = i;
        handlers = bss->handler;
        for (; i < 4; ++i) {
            if (handlers[i]) handlers[i](interrupt, context);
        }
    }
}

/* SIEnablePollingInterrupt; adapted from preserved MKDD SIBios.c. */
extern int fn_801C0D3C(void);
extern int fn_801C0D64(int level);
extern unsigned char lbl_80317920[0x80];

int fn_801C7150(int enable)
{
    int enabled;
    int rc;
    unsigned long reg;
    int i;
    unsigned long base = (unsigned long)lbl_80317920;

    enabled = fn_801C0D3C();
    reg = sdk_fn_801C76E4___SIRegs[13];
    rc = (reg & 0x08000000) ? 1 : 0;
    if (enable) {
        reg |= 0x08000000;
        for (i = 0; i < 4; ++i) {
            ((volatile unsigned long *)(base + 0x1e0))[i] = 0;
        }
    } else {
        reg &= ~0x08000000;
    }
    reg &= ~0x80000001;
    sdk_fn_801C76E4___SIRegs[13] = reg;
    fn_801C0D64(enabled);
    return rc;
}



/* SIUnregisterPollingHandler; adapted from preserved MKDD SIBios.c. */
typedef void (*fn_801C72B4_InterruptHandler)(short interrupt, void *context);

extern int fn_801C7150(int enable);

extern fn_801C72B4_InterruptHandler lbl_80317AC0[4];

int fn_801C72B4(fn_801C72B4_InterruptHandler handler)
{
    int enabled;
    int i;

    enabled = fn_801C0D3C();
    for (i = 0; i < 4; ++i) {
        if (lbl_80317AC0[i] == handler) {
            lbl_80317AC0[i] = 0;
            for (i = 0; i < 4; ++i) {
                if (lbl_80317AC0[i]) {
                    break;
                }
            }
            if (i == 4) {
                fn_801C7150(0);
            }
            fn_801C0D64(enabled);
            return 1;
        }
    }
    fn_801C0D64(enabled);
    return 0;
}

/* SIInit; adapted from preserved MKDD SIBios.c. */
struct fn_801C7774_SIControl;

extern struct fn_801C7774_SIControl lbl_8024DB04;

extern const char *lbl_80337DD8;

extern void func_801BE1EC(const char *version);

extern void fn_801C81A4(unsigned int msec);

typedef void (*fn_801C73A8_InterruptHandler)(short interrupt, void *context);

extern fn_801C73A8_InterruptHandler fn_801C0D88(short interrupt, fn_801C73A8_InterruptHandler handler);

extern unsigned long fn_801C118C(unsigned long mask);

extern void fn_801C6E0C(short interrupt, void *context);

extern unsigned long fn_801C7EA4(signed long chan);

typedef struct fn_801C73A8_SIPacket {
    signed long chan;
    void *output;
    unsigned long outputBytes;
    void *input;
    unsigned long inputBytes;
    void (*callback)(signed long chan, unsigned long error, void *context);
    signed long long fire;
} fn_801C73A8_SIPacket;

void fn_801C73A8(void)
{
    fn_801C73A8_SIPacket *packet = (fn_801C73A8_SIPacket *)lbl_80317920;

    func_801BE1EC(lbl_80337DD8);
    packet[0].chan =
    packet[1].chan =
    packet[2].chan =
    packet[3].chan = -1;
    ((unsigned long *)&lbl_8024DB04)[1] = 0;
    fn_801C81A4(0);
    while (sdk_fn_801C76E4___SIRegs[13] & 1)
        ;
    sdk_fn_801C76E4___SIRegs[13] = 0x80000000;
    fn_801C0D88(20, fn_801C6E0C);
    fn_801C118C(0x800);
    fn_801C7EA4(0);
    fn_801C7EA4(1);
    fn_801C7EA4(2);
    fn_801C7EA4(3);
}

/* __SITransfer; adapted from preserved MKDD SIBios.c. */
extern unsigned char lbl_8024DAC0[];

int fn_801C745C(signed long chan, void *output, unsigned long outputBytes,
                void *input, unsigned long inputBytes,
                void (*callback)(signed long, unsigned long, void *))
{
    int enabled;
    unsigned long rLen;
    unsigned long i;
    unsigned long sr;
    union SITransferControl {
        unsigned long val;
        struct {
            unsigned long tcint : 1;
            unsigned long tcintmsk : 1;
            unsigned long comerr : 1;
            unsigned long rdstint : 1;
            unsigned long rdstintmsk : 1;
            unsigned long pad0 : 4;
            unsigned long outlngth : 7;
            unsigned long pad1 : 1;
            unsigned long inlngth : 7;
            unsigned long pad2 : 5;
            unsigned long channel : 2;
            unsigned long tstart : 1;
        } f;
    } comcsr;
    struct SITransferState {
        unsigned char pad[0x44];
        signed long chan;
        unsigned long poll;
        unsigned long inputBytes;
        void *input;
        void (*callback)(signed long, unsigned long, void *);
    } *base = (struct SITransferState *)lbl_8024DAC0;

    enabled = fn_801C0D3C();
    if (base->chan != -1) {
        fn_801C0D64(enabled);
        return 0;
    }
    sr = sdk_fn_801C76E4___SIRegs[14];
    sr &= 0xf000000 >> (8 * chan);
    sdk_fn_801C76E4___SIRegs[14] = sr;
    base->chan = chan;
    base->callback = callback;
    base->inputBytes = inputBytes;
    base->input = input;
    rLen = ((outputBytes + 3) & ~3) / 4;
    for (i = 0; i < rLen; i++) {
        sdk_fn_801C76E4___SIRegs[32 + i] = ((unsigned long *)output)[i];
    }
    comcsr.val = sdk_fn_801C76E4___SIRegs[13];
    comcsr.f.tcint = 1;
    comcsr.f.tcintmsk = callback ? 1 : 0;
    comcsr.f.outlngth = (outputBytes == 128) ? 0 : outputBytes;
    comcsr.f.inlngth = (inputBytes == 128) ? 0 : inputBytes;
    comcsr.f.channel = chan;
    comcsr.f.tstart = 1;
    sdk_fn_801C76E4___SIRegs[13] = comcsr.val;
    fn_801C0D64(enabled);
    return 1;
}

/* SIGetStatus; adapted from preserved MKDD SIBios.c. */
extern int fn_801C0D3C(void);
extern int fn_801C0D64(int level);
extern unsigned long lbl_8024DB18[4];

unsigned long fn_801C7668(signed long chan)
{
    int enabled;
    unsigned long sr;
    int chanShift;

    enabled = fn_801C0D3C();
    sr = sdk_fn_801C76E4___SIRegs[14];
    chanShift = 8 * (3 - chan);
    sr >>= chanShift;
    if (sr & 8) {
        if (!(lbl_8024DB18[chan] & 0x80)) {
            lbl_8024DB18[chan] = 8;
        }
    }
    fn_801C0D64(enabled);
    return sr;
}



/* SIEnablePolling; adapted from preserved MKDD SIBios.c. */
typedef struct fn_801C7774_SIControl {
    signed long chan;
    unsigned long poll;
    unsigned long inputBytes;
    void *input;
    void (*callback)(signed long chan, unsigned long error, void *context);
} fn_801C7774_SIControl;

extern fn_801C7774_SIControl lbl_8024DB04;

unsigned long fn_801C7774(unsigned long poll)
{
    int enabled;
    unsigned long en;

    if (poll == 0) {
        return lbl_8024DB04.poll;
    }
    enabled = fn_801C0D3C();
    poll >>= 24;
    en = poll & 0xf0;
    poll &= (en >> 4) | 0x03fffff0;
    poll &= ~0x03ffff00;
    lbl_8024DB04.poll &= ~(en >> 4);
    lbl_8024DB04.poll |= poll;
    poll = lbl_8024DB04.poll;
    sdk_fn_801C76E4___SIRegs[14] = 0x80000000;
    sdk_fn_801C76E4___SIRegs[12] = poll;
    fn_801C0D64(enabled);
    return poll;
}



/* SIGetResponseRaw; adapted from preserved MKDD SIBios.c. */
int fn_801C787C(signed long chan)
{
    unsigned long sr;
    struct SIResponseStorage {
        unsigned char pad[0x1b0];
        int valid[4];
        unsigned long buffer[4][2];
    } *base = (struct SIResponseStorage *)lbl_80317920;

    {
        int enabled;
        unsigned long status;
        int chanShift;

        enabled = fn_801C0D3C();
        status = sdk_fn_801C76E4___SIRegs[14];
        chanShift = 8 * (3 - chan);
        status >>= chanShift;
        if (status & 8) {
            if (!(lbl_8024DB18[chan] & 0x80)) {
                lbl_8024DB18[chan] = 8;
            }
        }
        fn_801C0D64(enabled);
        sr = status;
    }
    if (sr & 0x20) {
        base->buffer[chan][0] = sdk_fn_801C76E4___SIRegs[3 * chan + 1];
        base->buffer[chan][1] = sdk_fn_801C76E4___SIRegs[3 * chan + 2];
        base->valid[chan] = 1;
        return 1;
    }
    return 0;
}

/* SIGetResponse; adapted from preserved MKDD SIBios.c. */
int fn_801C7950(signed long chan, void *data)
{
    int rc;
    int enabled;
    struct SIResponseStorage {
        unsigned char pad[0x1b0];
        int valid[4];
        unsigned long buffer[4][2];
    } *base = (struct SIResponseStorage *)lbl_80317920;

    enabled = fn_801C0D3C();
    if (fn_801C7668(chan) & 0x20) {
        base->buffer[chan][0] = sdk_fn_801C76E4___SIRegs[3 * chan + 1];
        base->buffer[chan][1] = sdk_fn_801C76E4___SIRegs[3 * chan + 2];
        base->valid[chan] = 1;
    }
    rc = base->valid[chan];
    base->valid[chan] = 0;
    if (rc) {
        ((unsigned long *)data)[0] = base->buffer[chan][0];
        ((unsigned long *)data)[1] = base->buffer[chan][1];
    }
    fn_801C0D64(enabled);
    return rc;
}

struct OSContext;
struct OSAlarm {
    void (*handler)(struct OSAlarm *, struct OSContext *);
    unsigned long tag;
    signed long long fire;
    struct OSAlarm *prev;
    struct OSAlarm *next;
    signed long long period;
    signed long long start;
};
extern struct OSAlarm lbl_803179A0[4];

/* AlarmHandler; adapted from the preserved MKDD SIBios.c reference. */
void fn_801C7A14(struct OSAlarm *alarm, struct OSContext *context)
{
#pragma unused(context)
    signed long chan;
    SIHandlerPacket *packet;

    chan = alarm - lbl_803179A0;
    packet = &((SIHandlerPacket *)lbl_80317920)[chan];
    if (packet->chan != -1) {
        if (fn_801C745C(packet->chan, packet->output, packet->outputBytes,
                        packet->input, packet->inputBytes, packet->callback)) {
            packet->chan = -1;
        }
    }
}



typedef void (*fn_801C7C0C_TypeCallback)(signed long, unsigned long);

extern signed long long fn_801C3FE0(void);

extern unsigned short fn_801C2C3C(signed long chan);

extern void fn_801C2CC0(signed long chan, unsigned short id);

extern int fn_801C7AA0(signed long chan, void *output, unsigned long outputBytes,
                     void *input, unsigned long inputBytes,
                     void (*callback)(signed long, unsigned long, void *),
                     signed long long time);

extern unsigned long lbl_80338340;

extern inline void fn_801C7C0C_CallCallbacks(signed long chan, unsigned long type, unsigned long base)
{
    fn_801C7C0C_TypeCallback callback;
    int i;
    for (i = 0; i < 4; ++i) {
        callback = ((fn_801C7C0C_TypeCallback (*)[4])(base + 0x160))[chan][i];
        if (callback) {
            ((fn_801C7C0C_TypeCallback (*)[4])(base + 0x160))[chan][i] = 0;
            callback(chan, type);
        }
    }
};

/* GetTypeCallback; adapted from preserved MKDD SIBios.c (CC0-1.0). */
void fn_801C7C0C(signed long chan, unsigned long error, void *context)
{
    unsigned long type;
    unsigned long chanBit;
    int fix;
    unsigned long id;
    unsigned long base = (unsigned long)lbl_80317920;

    lbl_8024DB18[chan] &= ~0x80;
    lbl_8024DB18[chan] |= error;
    ((signed long long *)(base + 0x120))[chan] = fn_801C3FE0();
    type = lbl_8024DB18[chan];
    chanBit = 0x80000000 >> chan;
    fix = (int)(lbl_80338340 & chanBit);
    lbl_80338340 &= ~chanBit;
    if ((error & 0xf) || (type & 0x18000000) != 0x08000000 ||
        !(type & 0x80000000) || (type & 0x04000000)) {
        fn_801C2CC0(chan, 0);
        fn_801C7C0C_CallCallbacks(chan, lbl_8024DB18[chan], base);
        return;
    }
    id = (unsigned long)(fn_801C2C3C(chan) << 8);
    if (fix && (id & 0x00100000)) {
        ((unsigned long *)(base + 0x1f0))[chan] = 0x4e000000u | (id & 0x00cfff00) | 0x00100000;
        lbl_8024DB18[chan] = 0x80;
        fn_801C7AA0(chan, &((unsigned long *)(base + 0x1f0))[chan], 3, &lbl_8024DB18[chan], 3, fn_801C7C0C, 0);
        return;
    }
    if (type & 0x00100000) {
        if ((id & 0x00cfff00) != (type & 0x00cfff00)) {
            if (!(id & 0x00100000)) {
                id = type & 0x00cfff00;
                id |= 0x00100000;
                fn_801C2CC0(chan, (unsigned short)((id >> 8) & 0xffff));
            }
            ((unsigned long *)(base + 0x1f0))[chan] = 0x4e000000 | id;
            lbl_8024DB18[chan] = 0x80;
            fn_801C7AA0(chan, &((unsigned long *)(base + 0x1f0))[chan], 3, &lbl_8024DB18[chan], 3, fn_801C7C0C, 0);
            return;
        }
    } else if (type & 0x40000000) {
        id = type & 0x00cfff00;
        id |= 0x00100000;
        fn_801C2CC0(chan, (unsigned short)((id >> 8) & 0xffff));
        ((unsigned long *)(base + 0x1f0))[chan] = 0x4e000000 | id;
        lbl_8024DB18[chan] = 0x80;
        fn_801C7AA0(chan, &((unsigned long *)(base + 0x1f0))[chan], 3, &lbl_8024DB18[chan], 3, fn_801C7C0C, 0);
        return;
    } else {
        fn_801C2CC0(chan, 0);
    }
    fn_801C7C0C_CallCallbacks(chan, lbl_8024DB18[chan], base);
}



typedef void (*fn_801C8068_TypeCallback)(signed long chan, unsigned long type);

extern fn_801C8068_TypeCallback lbl_80317A80[4][4];

unsigned long fn_801C8068(signed long chan, fn_801C8068_TypeCallback callback)
{
    int enabled;
    unsigned long type;

    enabled = fn_801C0D3C();
    type = fn_801C7EA4(chan);
    if (lbl_8024DB18[chan] & 0x80)
    {
        int i;
        for (i = 0; i < 4; ++i)
        {
            if (lbl_80317A80[chan][i] == callback)
            {
                break;
            }
            if (lbl_80317A80[chan][i] == 0)
            {
                lbl_80317A80[chan][i] = callback;
                break;
            }
        }
    }
    else
    {
        callback(chan, type);
    }
    fn_801C0D64(enabled);
    return type;
}

/* SISetSamplingRate; reconstructed against the original SI timing tables. */
typedef struct fn_801C81A4_SamplingRate {
    unsigned short line;
    unsigned char count;
} fn_801C81A4_SamplingRate;

extern struct fn_801C81A4_SamplingData {
    fn_801C81A4_SamplingRate ntsc[12];
    fn_801C81A4_SamplingRate pal[12];
    char message[56];
} lbl_8024DBD8;

extern unsigned int lbl_80338348;

extern int fn_801CF0C4(void);

extern unsigned long fn_801C7708(unsigned long x, unsigned long y);

extern void debug_printf(char *format, ...);

extern volatile unsigned short fn_801C81A4_VIRegs[64] : 0xCC002000;

void fn_801C81A4(unsigned int msec)
{
    struct fn_801C81A4_SamplingData *base;
    int enabled;
    fn_801C81A4_SamplingRate *table;
    unsigned int multiplier;

    /* The comma expression preserves MWCC address setup without an extra move. */
    base = (0, &lbl_8024DBD8);
    if (msec > 11) {
        msec = 11;
    }
    enabled = fn_801C0D3C();
    lbl_80338348 = msec;
    switch (fn_801CF0C4()) {
    case 0:
    case 2:
    case 5:
        table = base->ntsc;
        break;
    case 1:
        table = base->pal;
        break;
    default:
        debug_printf(base->message);
        msec = 0;
        table = base->ntsc;
        break;
    }
    multiplier = (fn_801C81A4_VIRegs[54] & 1) ? 2 : 1;
    fn_801C7708(multiplier * table[msec].line, table[msec].count);
    fn_801C0D64(enabled);
}

extern unsigned int lbl_80338348;
extern void fn_801C81A4(unsigned int msec);

/* SIRefreshSamplingRate: reapply the saved SI sampling interval. */
void fn_801C8288(void)
{
    fn_801C81A4(lbl_80338348);
}

extern unsigned long *lbl_80338350;
extern int lbl_80338354;
extern void fn_801C831C(void);

/* DBInit: publish the debugger interface and physical exception destination. */
void fn_801C82AC(void)
{
    lbl_80338350 = (unsigned long *)0x80000040;
    lbl_80338350[2] = (unsigned long)fn_801C831C - 0x80000000;
    lbl_80338354 = 1;
}

extern char lbl_8024DC70[];
extern void debug_printf(char *format, ...);
extern void func_801BF8F0(void *context);
extern void func_801BD658(void);

/* __DBExceptionDestinationAux: report the saved context, then halt. */
void fn_801C82D4(void)
{
    unsigned long *contextAddr = (void *)0x00C0;
    void *context = (void *)(*contextAddr + 0x80000000);

    debug_printf(lbl_8024DC70);
    func_801BF8F0(context);
    func_801BD658();
}

/* __DBIsExceptionMarked: DB interface word 1 is exceptionMask. */
extern unsigned long *lbl_80338350;

int fn_801C832C(unsigned char exception)
{
    unsigned long mask = 1 << exception;

    return (int)(lbl_80338350[1] & mask);
}

/* DBPrintf: release-build debugger output stub. */
void fn_801C8348(char *format, ...)
{
}

/* Perspective projection; reconstructed from SDK C_MTXPerspective. */
extern float fn_801F6208(float angle);
extern const float lbl_803395F8; /* 1.0f */
extern const float lbl_80339600; /* 0.0f */
extern const float lbl_80339604; /* -1.0f */
extern const float lbl_80339608; /* 0.5f */
extern const float lbl_8033960C; /* degrees to radians */

void fn_801C8AF8(float *matrix, float fovY, float aspect, float n, float f)
{
    float (*m)[4] = (float (*)[4])matrix;
    float angle;
    float cot;
    float tmp;

    angle = lbl_80339608 * fovY;
    angle = lbl_8033960C * angle;
    cot = lbl_803395F8 / fn_801F6208(angle);
    m[0][0] = cot / aspect;
    m[0][1] = lbl_80339600;
    m[0][2] = lbl_80339600;
    m[0][3] = lbl_80339600;
    m[1][0] = lbl_80339600;
    m[1][1] = cot;
    m[1][2] = lbl_80339600;
    m[1][3] = lbl_80339600;
    m[2][0] = lbl_80339600;
    m[2][1] = lbl_80339600;
    tmp = lbl_803395F8 / (f - n);
    m[2][2] = -n * tmp;
    m[2][3] = tmp * -(f * n);
    m[3][0] = lbl_80339600;
    m[3][1] = lbl_80339600;
    m[3][2] = lbl_80339604;
    m[3][3] = lbl_80339600;
}

extern const float lbl_803395F8; /* 1.0f */
extern const float lbl_803395FC; /* 2.0f */
extern const float lbl_80339600; /* 0.0f */
extern const float lbl_80339604; /* -1.0f */

/* Orthographic projection matrix, with depth mapped to the GX interval. */
void fn_801C8BC8(void *matrix, float top, float bottom, float left,
                 float right, float nearZ, float farZ)
{
    float (*m)[4] = matrix;
    float tmp;

    tmp = lbl_803395F8 / (right - left);

    m[0][0] = lbl_803395FC * tmp;
    m[0][1] = lbl_80339600;
    m[0][2] = lbl_80339600;
    m[0][3] = tmp * -(right + left);
    tmp = lbl_803395F8 / (top - bottom);
    m[1][0] = lbl_80339600;
    m[1][1] = lbl_803395FC * tmp;
    m[1][2] = lbl_80339600;
    m[1][3] = tmp * -(top + bottom);
    tmp = lbl_803395F8 / (farZ - nearZ);
    m[2][0] = lbl_80339600;
    m[2][1] = lbl_80339600;
    m[2][2] = lbl_80339604 * tmp;
    m[2][3] = -farZ * tmp;
    m[3][0] = lbl_80339600;
    m[3][1] = lbl_80339600;
    m[3][2] = lbl_80339600;
    m[3][3] = lbl_803395F8;
}





typedef struct fn_801C94EC_FSTEntry {
    unsigned int isDirAndStringOff;
    unsigned int parentOrPosition;
    unsigned int nextEntryOrLength;
} fn_801C94EC_FSTEntry;
typedef struct DVDBootInfo {
    sdk_fn_801CC2EC_DVDDiskID diskID;
    unsigned long magic;
    unsigned long version;
    unsigned long memorySize;
    unsigned long consoleType;
    void *arenaLo;
    void *arenaHi;
    fn_801C94EC_FSTEntry *fstStart;
    unsigned long fstMaxLength;
} DVDBootInfo;
extern DVDBootInfo *lbl_80338358;
extern fn_801C94EC_FSTEntry *lbl_8033835C;
extern unsigned long lbl_80338364;
extern char *lbl_80338360;

void fn_801C91C0(void)
{
    lbl_80338358 = (DVDBootInfo *)0x80000000;
    lbl_8033835C = lbl_80338358->fstStart;
    if (lbl_8033835C != 0) {
        lbl_80338364 = lbl_8033835C->nextEntryOrLength;
        lbl_80338360 = (char *)&lbl_8033835C[lbl_80338364];
    }
}

/* SDK DVDConvertPathToEntrynum and its inline path-component comparison. */
extern unsigned long lbl_80338368;
extern unsigned long lbl_8033836C;
extern char lbl_80337E00[8];
extern char lbl_8024DC98[];
extern void debug_panic(const char *file, int line, const char *format, ...);
extern int fn_801F673C(int c);

static inline int isSame(const char* path, const char* string) {
    while (*string != '\0') {
        if (fn_801F673C(*path++) != fn_801F673C(*string++)) {
            return 0;
        }
    }

    if ((*path == '/') || (*path == '\0')) {
        return 1;
    }

    return 0;
}

int fn_801C91F8(const char* pathPtr) {
    const char* ptr;
    char* stringPtr;
    int isDir;
    unsigned long length;
    unsigned long dirLookAt;
    unsigned long i;
    const char* origPathPtr = pathPtr;
    const char* extentionStart;
    int illegal;
    int extention;

    dirLookAt = lbl_80338368;

    while (1) {
        if (*pathPtr == '\0') {
            return (int)dirLookAt;
        } else if (*pathPtr == '/') {
            dirLookAt = 0;
            pathPtr++;
            continue;
        } else if (*pathPtr == '.') {
            if (*(pathPtr + 1) == '.') {
                if (*(pathPtr + 2) == '/') {
                    dirLookAt = lbl_8033835C[dirLookAt].parentOrPosition;
                    pathPtr += 3;
                    continue;
                } else if (*(pathPtr + 2) == '\0') {
                    return (int)lbl_8033835C[dirLookAt].parentOrPosition;
                }
            } else if (*(pathPtr + 1) == '/') {
                pathPtr += 2;
                continue;
            } else if (*(pathPtr + 1) == '\0') {
                return (int)dirLookAt;
            }
        }

        if (lbl_8033836C == 0) {
            extention = 0;
            illegal = 0;

            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
                if (*ptr == '.') {
                    if ((ptr - pathPtr > 8) || (extention == 1)) {
                        illegal = 1;
                        break;
                    }
                    extention = 1;
                    extentionStart = ptr + 1;

                } else if (*ptr == ' ')
                    illegal = 1;
            }

            if ((extention == 1) && (ptr - extentionStart > 3))
                illegal = 1;

            if (illegal)
                debug_panic(lbl_80337E00, 0x17b, lbl_8024DC98, origPathPtr);
        } else {
            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++)
                ;
        }

        isDir = (*ptr == '\0') ? 0 : 1;
        length = (unsigned long)(ptr - pathPtr);

        ptr = pathPtr;

        for (i = dirLookAt + 1; i < lbl_8033835C[dirLookAt].nextEntryOrLength; i = ((lbl_8033835C[i].isDirAndStringOff & 0xff000000) == 0 ? 0 : 1) ? lbl_8033835C[i].nextEntryOrLength : (i + 1)) {
            if ((((lbl_8033835C[i].isDirAndStringOff & 0xff000000) == 0 ? 0 : 1) == 0) && (isDir == 1)) {
                continue;
            }

            stringPtr = lbl_80338360 + (lbl_8033835C[i].isDirAndStringOff & 0xffffff);

            if (isSame(ptr, stringPtr) == 1) {
                goto next_hier;
            }
        }

        return -1;

next_hier:
        if (!isDir) {
            return (int)i;
        }

        dirLookAt = i;
        pathPtr += length + 1;
    }
}

/* Adapted from the preserved MKDD dvdfs.c DVDFastOpen. */

typedef struct fn_801C94EC_FileInfo {
    sdk_fn_801CC2EC_DVDCommandBlock cb;
    unsigned long startAddr;
    unsigned long length;
    void (*callback)(signed long, struct fn_801C94EC_FileInfo *);
} fn_801C94EC_FileInfo;

extern fn_801C94EC_FSTEntry *lbl_8033835C;
extern unsigned long lbl_80338364;

int fn_801C94EC(void *entry, void *file)
{
    signed long entrynum = (signed long)entry;
    fn_801C94EC_FileInfo *fileInfo = (fn_801C94EC_FileInfo *)file;
    if ((entrynum < 0) || (entrynum >= lbl_80338364) ||
        (((lbl_8033835C[entrynum].isDirAndStringOff & 0xff000000) == 0) ? 0 : 1)) {
        return 0;
    }
    fileInfo->startAddr = lbl_8033835C[entrynum].parentOrPosition;
    fileInfo->length = lbl_8033835C[entrynum].nextEntryOrLength;
    fileInfo->callback = 0;
    fileInfo->cb.state = 0;
    return 1;
}

/* DVDOpen; corroborated by pinned MKDD dvdfs.c. */
extern int fn_801C91F8(const char *path);
extern int fn_801C97AC(char *path, unsigned long maxlen);
extern char lbl_8024DD60[];

int fn_801C9560(const char *fileName, fn_801C94EC_FileInfo *fileInfo)
{
    signed long entry;
    char currentDir[128];

    entry = fn_801C91F8(fileName);
    if (entry < 0) {
        fn_801C97AC(currentDir, 128);
        debug_printf(lbl_8024DD60, fileName, currentDir);
        return 0;
    }
    if (((lbl_8033835C[entry].isDirAndStringOff & 0xff000000) == 0) ? 0 : 1) {
        return 0;
    }
    fileInfo->startAddr = lbl_8033835C[entry].parentOrPosition;
    fileInfo->length = lbl_8033835C[entry].nextEntryOrLength;
    fileInfo->callback = 0;
    fileInfo->cb.state = 0;
    return 1;
}

int fn_801C9628(void *file)
{
    extern int fn_801CBD7C(void *block);
    fn_801CBD7C(file);
    return 1;
}



extern unsigned long lbl_80338368;

extern unsigned long fn_801C964C(unsigned long entrynum, char *path, unsigned long maxlen);

int fn_801C97AC(char *path, unsigned long maxlen)
{
    unsigned long entrynum = lbl_80338368;
    unsigned long length = fn_801C964C(entrynum, path, maxlen);
    int result;

    do {
        if (length == maxlen) {
            path[maxlen - 1] = '\0';
            result = 0;
            break;
        }
        if (((lbl_8033835C[entrynum].isDirAndStringOff & 0xff000000) == 0) ? 0 : 1) {
            if (length == maxlen - 1) {
                path[length] = '\0';
                result = 0;
                break;
            }
            path[length++] = '/';
        }
        /* Keep the final index in the status temporary until this store. */
        path[result = length] = '\0';
        result = 1;
    } while (0);
    return result;
}

int fn_801C9870(fn_801C94EC_FileInfo *fileInfo, void *addr, signed long length,
                signed long offset,
                void (*callback)(signed long, fn_801C94EC_FileInfo *),
                signed long prio)
{
    extern char lbl_80337E00[8];
    extern char lbl_8024DD98[];
    extern void debug_panic(const char *file, int line, const char *format, ...);
    extern void fn_801C9930(signed long result, sdk_fn_801CC2EC_DVDCommandBlock *block);
    extern int fn_801CB558(sdk_fn_801CC2EC_DVDCommandBlock *block, void *addr,
                          signed long length, signed long offset,
                          sdk_fn_801CC2EC_DVDCBCallback callback, signed long prio);

    if (!((0 <= offset) && (offset < fileInfo->length))) {
        debug_panic(lbl_80337E00, 742, lbl_8024DD98);
    }
    if (!((0 <= offset + length) && (offset + length < fileInfo->length + 32))) {
        debug_panic(lbl_80337E00, 748, lbl_8024DD98);
    }
    fileInfo->callback = callback;
    fn_801CB558(&fileInfo->cb, addr, length,
                (signed long)(fileInfo->startAddr + offset), fn_801C9930, prio);
    return 1;
}







typedef struct OSThread OSThread;
typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;
extern int lbl_803383C0;
extern const char *lbl_80337E08;
extern DVDBootInfo *lbl_80338380;
extern sdk_fn_801CC2EC_DVDDiskID *lbl_8033837C;
extern volatile int lbl_803383BC;
extern unsigned char lbl_80338370[8];
extern char lbl_8024E0D0[];
extern volatile unsigned long fn_801C9970_DIRegs[16] : 0xCC006000;
extern void fn_801C91C0(void);
extern void fn_801CC154(void);
extern void fn_801CC84C(void);
extern void fn_801CC88C(short interrupt, void *context);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern void fn_801CC6E4(void);

/* DVDInit; MKDD dvd.c control flow, using evidenced canonical bindings. */
void fn_801C9970(void)
{
    if (lbl_803383C0)
        return;

    func_801BE1EC(lbl_80337E08);
    lbl_803383C0 = 1;
    fn_801C91C0();
    fn_801CC154();
    fn_801CC84C();
    lbl_80338380 = (DVDBootInfo *)0x80000000;
    lbl_8033837C = &lbl_80338380->diskID;
    fn_801C0D88(21, fn_801CC88C);
    fn_801C118C(0x400);
    OSInitThreadQueue((OSThreadQueue *)lbl_80338370);
    fn_801C9970_DIRegs[0] = 0x2a;
    fn_801C9970_DIRegs[1] = 0;
    if (lbl_80338380->magic == 0xE5207C22) {
        debug_printf(lbl_8024E0D0);
        fn_801CC6E4();
    } else if (lbl_80338380->magic != 0x0D15EA5E) {
        lbl_803383BC = 1;
    }
}



extern sdk_fn_801CC2EC_DVDCommandBlock *lbl_80338378;

extern sdk_fn_801CC2EC_DVDCommandBlock lbl_80318B60;

extern int lbl_80338390;

extern unsigned long lbl_80338398;

extern sdk_fn_801CC2EC_DVDCBCallback lbl_8033839C;

extern void fn_801C9C08(void);

extern void fn_801CC5DC(void);

extern void fn_801CA9D0(void);

void fn_801C9B5C(unsigned long intType)
{
    sdk_fn_801CC2EC_DVDCommandBlock *block;

    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801C9C08();
    } else {
        fn_801CC5DC();
        block = lbl_80338378;
        lbl_80338390 = 1;
        lbl_80338378 = &lbl_80318B60;
        if (block->callback) {
            block->callback(-1, block);
        }
        if (lbl_80338398) {
            lbl_80338398 = 0;
            if (lbl_8033839C) {
                lbl_8033839C(0, block);
            }
        }
        fn_801CA9D0();
    }
}



extern void fn_801C9D18(unsigned long intType);
extern int fn_801CD278(void (*callback)(unsigned long intType));

void fn_801C9C3C(void)
{
    fn_801CD278(fn_801C9D18);
}

/* CategorizeError; adapted from preserved MKDD dvd.c (CC0-1.0). */
extern volatile unsigned long lbl_803383A8;
extern int lbl_803383AC;

unsigned long fn_801C9C64(unsigned long error)
{
    if (error == 0x20400)
    {
        lbl_803383A8 = error;
        return 1;
    }

    error &= 0xffffff;

    if ((error == 0x62800) || (error == 0x23a00) || (error == 0xb5a01))
    {
        return 0;
    }

    ++(*(volatile int *)&lbl_803383AC);
    if ((*(volatile int *)&lbl_803383AC) == 2)
    {
        if (error == lbl_803383A8)
        {
            lbl_803383A8 = error;
            return 1;
        }
        else
        {
            lbl_803383A8 = error;
            return 2;
        }
    }
    else
    {
        lbl_803383A8 = error;

        if ((error == 0x31100) || (lbl_80338378->command == 5))
        {
            return 2;
        }
        else
        {
            return 3;
        }
    }
}

/* cbForStateGettingError; adapted from preserved MKDD dvd.c (CC0-1.0). */
extern void fn_801CC468(unsigned long error);

extern void fn_801CB964(void);

extern void fn_801C9B5C(unsigned long intType);

extern unsigned long fn_801C9C64(unsigned long error);

extern int fn_801CD1EC(void (*callback)(unsigned long intType));

extern void fn_801CA0AC(void);

extern void fn_801C9FAC(unsigned long intType);

extern int fn_801CD088(unsigned long offset, void (*callback)(unsigned long intType));

extern void (*lbl_803383CC)(sdk_fn_801CC2EC_DVDCommandBlock *block);

extern void fn_801CA8C4(void);

extern void fn_801CA758(void);

extern volatile unsigned long lbl_803383A0;

extern volatile unsigned long fn_801C9D18_DIRegs[16] : 0xCC006000;

extern inline int fn_801C9D18_CheckCancel(unsigned long resume)
{
    sdk_fn_801CC2EC_DVDCommandBlock *finished;
    if (*(volatile unsigned long *)&lbl_80338398) {
        lbl_803383A0 = resume;
        *(volatile unsigned long *)&lbl_80338398 = 0;
        finished = lbl_80338378;
        lbl_80338378 = &lbl_80318B60;
        finished->state = 10;
        if (finished->callback)
            finished->callback(-3, finished);
        if (lbl_8033839C)
            lbl_8033839C(0, finished);
        fn_801CA9D0();
        return 1;
    }
    return 0;
};

void fn_801C9D18(unsigned long intType)
{
    unsigned long error;
    unsigned long status;
    unsigned long errorCategory;
    unsigned long resume;

    if (intType == 16) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
        return;
    }
    if (intType & 2) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234567);
        fn_801CD1EC(fn_801C9B5C);
        return;
    }
    error = fn_801C9D18_DIRegs[8];
    status = error & 0xff000000;
    errorCategory = fn_801C9C64(error);
    if (errorCategory == 1) {
        lbl_80338378->state = -1;
        fn_801CC468(error);
        fn_801CD1EC(fn_801C9B5C);
        return;
    }
    if ((errorCategory == 2) || (errorCategory == 3)) {
        resume = 0;
    } else {
        if (status == 0x01000000) resume = 4;
        else if (status == 0x02000000) resume = 6;
        else if (status == 0x03000000) resume = 3;
        else resume = 5;
    }
    if (fn_801C9D18_CheckCancel(resume)) return;
    if (errorCategory == 2) {
        fn_801CC468(error);
        fn_801CA0AC();
        return;
    }
    if (errorCategory == 3) {
        if ((error & 0x00ffffff) == 0x00031100) {
            fn_801CD088(lbl_80338378->offset, fn_801C9FAC);
        } else {
            lbl_803383CC(lbl_80338378);
        }
        return;
    }
    if (status == 0x01000000) {
        lbl_80338378->state = 5;
        fn_801CA8C4();
        return;
    } else if (status == 0x02000000) {
        lbl_80338378->state = 3;
        fn_801CA758();
        return;
    } else if (status == 0x03000000) {
        lbl_80338378->state = 4;
        fn_801CA8C4();
        return;
    } else {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234567);
        fn_801CD1EC(fn_801C9B5C);
        return;
    }
}

extern sdk_fn_801CC2EC_DVDCommandBlock *lbl_80338378;
extern void fn_801CC468(unsigned long error);
extern void fn_801CB964(void);
extern void fn_801C9B5C(unsigned long intType);
extern void fn_801CA0AC(void);
extern void fn_801CA014(unsigned long intType);

void fn_801C9FAC(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
    } else if (intType & 1) {
        fn_801CA0AC();
    } else {
        fn_801CD278(fn_801CA014);
    }
}

void fn_801CA014(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
    } else {
        lbl_80338378->state = -1;
        if (intType & 2) {
            fn_801CC468(0x01234567);
            fn_801CD1EC(fn_801C9B5C);
        } else {
            fn_801CC468(fn_801C9D18_DIRegs[8]);
            fn_801CD1EC(fn_801C9B5C);
        }
    }
}

/* stateGoToRetry behavior, also present in MKDD libs/dolphin/dvd/dvd.c. */
extern void fn_801CA0D4(unsigned long intType);
extern int fn_801CD1EC(void (*callback)(unsigned long intType));

void fn_801CA0AC(void)
{
    fn_801CD1EC(fn_801CA0D4);
}



extern unsigned char lbl_80318B20[];

extern unsigned long lbl_80338394;

extern sdk_fn_801CC2EC_DVDDiskID *lbl_8033837C;

extern void (*lbl_803383CC)(sdk_fn_801CC2EC_DVDCommandBlock *block);

extern int fn_801CC4E4(const sdk_fn_801CC2EC_DVDDiskID *id1,
                      const sdk_fn_801CC2EC_DVDDiskID *id2);

extern void *func_801B89C8(void *dest, const void *src, unsigned int length);

extern int fn_801F678C(const void *a, const void *b, unsigned long length);

extern void func_801BEEA0(void *address, unsigned long length);

extern void fn_801CA340(sdk_fn_801CC2EC_DVDCommandBlock *block);

extern void fn_801CA30C(sdk_fn_801CC2EC_DVDCommandBlock *block);

extern void fn_801CA420(unsigned long intType);

void fn_801CA22C(void)
{
    unsigned char *base = lbl_80318B20;
    unsigned char *alias = base;

    switch (lbl_80338394) {
    case 3:
        if (fn_801CC4E4((sdk_fn_801CC2EC_DVDDiskID *)(alias + 0x20),
                       lbl_80338378->id)) {
            func_801B89C8(lbl_8033837C, (void *)(alias + 0x20), 32);
            lbl_80338378->state = 1;
            func_801BEEA0((void *)base, 32);
            lbl_803383CC = fn_801CA340;
            fn_801CA340(lbl_80338378);
            return;
        } else {
            fn_801CD1EC(fn_801CA420);
        }
        break;
    default:
        if (fn_801F678C((void *)(alias + 0x20), lbl_8033837C, 32)) {
            fn_801CD1EC(fn_801CA420);
        } else {
            lbl_803383CC = fn_801CA30C;
            fn_801CA30C(lbl_80338378);
        }
        break;
    }
}





extern int lbl_803383AC;
extern void fn_801CA3E8(sdk_fn_801CC2EC_DVDCommandBlock *block);

/* SDK cbForStateCheckID2a: audio-buffer configuration completion. */
void fn_801CA374(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
    } else if (intType & 1) {
        lbl_803383AC = 0;
        fn_801CA3E8(lbl_80338378);
    } else {
        fn_801CD278(fn_801C9D18);
    }
}

extern void fn_801CA534(unsigned long intType);
extern int fn_801CCDF0(void *addr, unsigned long length, unsigned long offset,
                       void (*callback)(unsigned long intType));

void fn_801CA3E8(sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    fn_801CCDF0(lbl_80318B20, 0x20, 0x420, fn_801CA534);
}

extern volatile unsigned long lbl_803383A0;

extern void fn_801CA8C4(void);

extern inline int fn_801CA420_CheckCancel(unsigned long resume)
{
    sdk_fn_801CC2EC_DVDCommandBlock *finished;
    if (*(volatile unsigned long *)&lbl_80338398) {
        lbl_803383A0 = resume;
        *(volatile unsigned long *)&lbl_80338398 = 0;
        finished = lbl_80338378;
        lbl_80338378 = &lbl_80318B60;
        finished->state = 10;
        if (finished->callback)
            finished->callback(-3, finished);
        if (lbl_8033839C)
            lbl_8033839C(0, finished);
        fn_801CA9D0();
        return 1;
    }
    return 0;
};

void fn_801CA420(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
    } else if (intType & 2) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234567);
        fn_801CD1EC(fn_801C9B5C);
    } else {
        *(volatile int *)&lbl_803383AC = 0;
        if (!fn_801CA420_CheckCancel(1)) {
            lbl_80338378->state = 6;
            fn_801CA8C4();
        }
    }
}


extern DVDBootInfo *lbl_80338380;

extern unsigned char lbl_80318B20[];

extern void (*lbl_803383CC)(sdk_fn_801CC2EC_DVDCommandBlock *block);

extern void fn_801C9A3C();

extern void fn_801C9AD0(unsigned long intType);

extern int fn_801CCDF0(void *addr, unsigned long length, unsigned long offset,
                     void (*callback)(unsigned long intType));

extern char lbl_80337E14[6];

extern char lbl_8024E0DC[];

extern void debug_panic(const char *file, int line, const char *format, ...);

/* SDK stateReadingFST */
void fn_801C9A3C()
{
    lbl_803383CC = fn_801C9A3C;
    if (lbl_80338380->fstMaxLength < ((unsigned long *)lbl_80318B20)[2]) {
        debug_panic(lbl_80337E14, 0x287, lbl_8024E0DC);
    }
    fn_801CCDF0(lbl_80338380->fstStart,
                (((unsigned long *)lbl_80318B20)[2] + 31) & ~31,
                ((unsigned long *)lbl_80318B20)[1], fn_801C9AD0);
}

/* DVD completion callback: begin the FST read after success. */
void fn_801CA534(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
    } else if (intType & 1) {
        lbl_803383AC = 0;
        lbl_803383CC = fn_801C9A3C;
        if (lbl_80338380->fstMaxLength < ((unsigned long *)lbl_80318B20)[2]) {
            debug_panic(lbl_80337E14, 0x287, lbl_8024E0DC);
        }
        fn_801CCDF0(lbl_80338380->fstStart,
                    (((unsigned long *)lbl_80318B20)[2] + 31) & ~31,
                    ((unsigned long *)lbl_80318B20)[1], fn_801C9AD0);
    } else {
        fn_801CD278(fn_801C9D18);
    }
}

/* SDK cbForStateCheckID3 and its inlined CheckCancel; MKDD dvd.c, CC0-1.0. */
extern volatile unsigned long lbl_803383A0;

extern void fn_801CAC00(sdk_fn_801CC2EC_DVDCommandBlock *block);

extern inline int fn_801CA618_CheckCancel(unsigned long resume)
{
    sdk_fn_801CC2EC_DVDCommandBlock *finished;
    if (*(volatile unsigned long *)&lbl_80338398) {
        lbl_803383A0 = resume;
        *(volatile unsigned long *)&lbl_80338398 = 0;
        finished = lbl_80338378;
        lbl_80338378 = &lbl_80318B60;
        finished->state = 10;
        if (finished->callback)
            finished->callback(-3, finished);
        if (lbl_8033839C)
            lbl_8033839C(0, finished);
        fn_801CA9D0();
        return 1;
    }
    return 0;
};

void fn_801CA618(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
        return;
    }
    if (intType & 1) {
        *(volatile int *)&lbl_803383AC = 0;
        if (!fn_801CA618_CheckCancel(0)) {
            lbl_80338378->state = 1;
            fn_801CAC00(lbl_80338378);
        }
    } else {
        fn_801CD278(fn_801C9D18);
    }
}

extern void fn_801CB964(void);
extern void func_801BEEA0(void *address, unsigned long length);
extern unsigned char lbl_80318B40[32];
extern sdk_fn_801CC2EC_DVDCommandBlock *lbl_80338378;
extern void fn_801CA824(sdk_fn_801CC2EC_DVDCommandBlock *block);
extern void (*lbl_803383CC)(sdk_fn_801CC2EC_DVDCommandBlock *block);

/* DVD reset alarm callback; alarm and context are unused. */
void fn_801CA714(void *alarm, void *context)
{
    fn_801CB964();
    func_801BEEA0(lbl_80318B40, 32);
    lbl_803383CC = fn_801CA824;
    fn_801CA824(lbl_80338378);
}

extern unsigned char lbl_80318B20[];

extern unsigned long lbl_80338394;

extern void fn_801CC154(void);

struct OSAlarm;

struct OSContext;

extern void OSCreateAlarm(struct OSAlarm *alarm);

extern void func_801BE4C4(struct OSAlarm *alarm, signed long long ticks,
                         void (*handler)(struct OSAlarm *, struct OSContext *));

extern void fn_801CA714(void *alarm, void *context);

void fn_801CA758(void)
{
    sdk_fn_801CC2EC_DVDCommandBlock *block;
    unsigned long base = (unsigned long)lbl_80318B20;

    switch (lbl_80338394) {
    case 4:
    case 5:
    case 13:
    case 15:
        fn_801CC154();
        block = lbl_80338378;
        lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
        if (block->callback)
            block->callback(-4, block);
        fn_801CA9D0();
        break;
    default:
        fn_801CB964();
        OSCreateAlarm((struct OSAlarm *)(base + 0x70));
        func_801BE4C4((struct OSAlarm *)(base + 0x70),
                     1150 * ((*(unsigned long *)0x800000f8 / 4) / 1000),
                     (void (*)(struct OSAlarm *, struct OSContext *))fn_801CA714);
        break;
    }
}

extern void fn_801CA854(unsigned long intType);
extern int fn_801CD148(sdk_fn_801CC2EC_DVDDiskID *diskID, void (*callback)(unsigned long));

void fn_801CA824(sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    fn_801CD148((sdk_fn_801CC2EC_DVDDiskID *)lbl_80318B40, fn_801CA854);
}

extern int lbl_803383AC;
extern void fn_801CA22C(void);

/* DVD cover-close completion callback. */
void fn_801CA854(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
    } else if (intType & 1) {
        lbl_803383AC = 0;
        fn_801CA22C();
    } else {
        fn_801CD278(fn_801C9D18);
    }
}

void fn_801CA8C4(void)
{
    extern void fn_801CA8EC(unsigned long intType);
    extern int fn_801CD11C(void (*callback)(unsigned long intType));

    fn_801CD11C(fn_801CA8EC);
}

/* DVD motor-stop completion; cover-close handling expanded locally. */
extern volatile unsigned long fn_801CA8EC_DIRegs[10] : 0xCC006000;

void fn_801CA8EC(unsigned long intType)
{
    sdk_fn_801CC2EC_DVDCommandBlock *block;
    unsigned long base = (unsigned long)lbl_80318B20;

    fn_801CA8EC_DIRegs[1] = 0;
    lbl_80338378->state = 3;
    switch (lbl_80338394) {
    case 4:
    case 5:
    case 13:
    case 15:
        fn_801CC154();
        block = lbl_80338378;
        lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
        if (block->callback)
            block->callback(-4, block);
        fn_801CA9D0();
        break;
    default:
        fn_801CB964();
        OSCreateAlarm((struct OSAlarm *)(base + 0x70));
        func_801BE4C4((struct OSAlarm *)(base + 0x70),
                     1150 * ((*(unsigned long *)0x800000f8 / 4) / 1000),
                     (void (*)(struct OSAlarm *, struct OSContext *))fn_801CA714);
        break;
    }
}



extern void fn_801CAF20(unsigned long intType);

extern int fn_801CD148(sdk_fn_801CC2EC_DVDDiskID *diskID, void (*callback)(unsigned long));

typedef struct fn_801CAC00_DVDDriveInfo {
    unsigned short revisionLevel;
    unsigned short deviceCode;
    unsigned long releaseDate;
    unsigned char padding[24];
} fn_801CAC00_DVDDriveInfo;

extern int fn_801CD304(fn_801CAC00_DVDDriveInfo *info, void (*callback)(unsigned long));

extern int fn_801CD438(unsigned long subcommand, void (*callback)(unsigned long));

extern int fn_801CD3A0(unsigned long subcommand, unsigned long length, unsigned long offset, void (*callback)(unsigned long));

extern int fn_801CD4C4(int enable, unsigned long length, void (*callback)(unsigned long));

extern int lbl_8033838C;

extern void (*lbl_80337E10)(sdk_fn_801CC2EC_DVDCommandBlock *block, void (*callback)(unsigned long));

void fn_801CAC00(sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    sdk_fn_801CC2EC_DVDCommandBlock *finished;
    lbl_803383CC = fn_801CAC00;
    switch (block->command)
    {
    case 5:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        block->currTransferSize = sizeof(sdk_fn_801CC2EC_DVDDiskID);
        fn_801CD148(block->addr, fn_801CAF20);
        break;
    case 1:
    case 4:
        if (!block->length)
        {
            finished = lbl_80338378;
            lbl_80338378 = &lbl_80318B60;
            finished->state = 0;
            if (finished->callback)
            {
                finished->callback(0, finished);
            }
            fn_801CA9D0();
        }
        else
        {
            fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
            block->currTransferSize = block->length - block->transferredSize > 0x80000 ? 0x80000 : block->length - block->transferredSize;
            fn_801CCDF0((void *)((unsigned char *)block->addr + block->transferredSize), block->currTransferSize,
                       block->offset + block->transferredSize, fn_801CAF20);
        }
        break;
    case 2:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        fn_801CD088(block->offset, fn_801CAF20);
        break;
    case 3:
        fn_801CD1EC(fn_801CAF20);
        break;
    case 15:
        fn_801CD1EC(fn_801CAF20);
        break;
    case 6:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        if (lbl_8033838C)
        {
            lbl_80338378->currTransferSize = 0;
            fn_801CD438(0, fn_801CAF20);
        }
        else
        {
            lbl_80338378->currTransferSize = 1;
            fn_801CD3A0(0, block->length, block->offset, fn_801CAF20);
        }
        break;
    case 7:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        fn_801CD3A0(0x10000, 0, 0, fn_801CAF20);
        break;
    case 8:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        lbl_8033838C = 1;
        fn_801CD3A0(0, 0, 0, fn_801CAF20);
        break;
    case 9:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        fn_801CD438(0, fn_801CAF20);
        break;
    case 10:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        fn_801CD438(0x10000, fn_801CAF20);
        break;
    case 11:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        fn_801CD438(0x20000, fn_801CAF20);
        break;
    case 12:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        fn_801CD438(0x30000, fn_801CAF20);
        break;
    case 13:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        fn_801CD4C4(block->offset, block->length, fn_801CAF20);
        break;
    case 14:
        fn_801C9D18_DIRegs[1] = fn_801C9D18_DIRegs[1];
        block->currTransferSize = sizeof(fn_801CAC00_DVDDriveInfo);
        fn_801CD304(block->addr, fn_801CAF20);
        break;
    default:
        lbl_80337E10(block, fn_801CAF20);
        break;
    }
}

extern volatile int lbl_803383B0;

extern int lbl_8033838C;

extern unsigned long lbl_80337E1C;

extern unsigned long lbl_8024E150[];

extern void fn_801CC468(unsigned long);

extern void fn_801C9B5C(unsigned long);

extern void fn_801C9D18(unsigned long);

extern void fn_801CA8EC(unsigned long);

extern void fn_801CAC00(sdk_fn_801CC2EC_DVDCommandBlock *);

extern int fn_801CD1EC(void (*)(unsigned long));

extern int fn_801CD11C(void (*)(unsigned long));

extern int fn_801CD278(void (*)(unsigned long));

extern int fn_801CD3A0(unsigned long, unsigned long, unsigned long, void (*)(unsigned long));

void fn_801CAF20(unsigned long intType)
{
    sdk_fn_801CC2EC_DVDCommandBlock *block;
    unsigned long result;
    unsigned long base = (unsigned long)lbl_80318B20;

    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
        return;
    }
    if (*(volatile unsigned long *)&lbl_80338394 == 3 ||
        *(volatile unsigned long *)&lbl_80338394 == 15) {
        if (intType & 2) {
            lbl_80338378->state = -1;
            fn_801CC468(0x01234567);
            fn_801CD1EC(fn_801C9B5C);
            return;
        }
        *(volatile int *)&lbl_803383AC = 0;
        if (*(volatile unsigned long *)&lbl_80338394 == 15) lbl_803383B0 = 1;
        {
            sdk_fn_801CC2EC_DVDCommandBlock *finished;
            int cancelled;
            if (*(volatile unsigned long *)&lbl_80338398) {
                lbl_803383A0 = 7;
                finished = lbl_80338378;
                *(volatile unsigned long *)&lbl_80338398 = 0;
                lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
                finished->state = 10;
                if (finished->callback) finished->callback(-3, finished);
                if (lbl_8033839C) lbl_8033839C(0, finished);
                fn_801CA9D0();
                cancelled = 1;
                goto cancel_done_1;
            }
            cancelled = 0;
        cancel_done_1:
            if (cancelled) return;
        }
        lbl_80338378->state = 7;
        fn_801CD11C(fn_801CA8EC);
        return;
    }
    {
        unsigned long command = lbl_80338394;
        int isDma;
        if (command == 1 || command == 4 || command == 5 || command == 14) {
            isDma = 1;
            goto dma_done_1;
        }
        if (command == lbl_80337E1C) {
            isDma = 1;
            goto dma_done_1;
        }
        isDma = 0;
    dma_done_1:
        if (isDma) {
            lbl_80338378->transferredSize += lbl_80338378->currTransferSize - fn_801CA8EC_DIRegs[6];
        }
    }
    if (intType & 8) {
        lbl_80338398 = 0;
        block = lbl_80338378;
        lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
        block->state = 10;
        if (block->callback) block->callback(-3, block);
        if (lbl_8033839C) lbl_8033839C(0, block);
        fn_801CA9D0();
        return;
    }
    if (intType & 1) {
        *(volatile int *)&lbl_803383AC = 0;
        /* Expression form preserves the inlined cancellation result join. */
        if ((*(volatile unsigned long *)&lbl_80338398 ?
            (lbl_803383A0 = 0,
            block = lbl_80338378,
            *(volatile unsigned long *)&lbl_80338398 = 0,
            lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40),
            block->state = 10,
            (block->callback ? block->callback(-3, block) : (void)0),
            (lbl_8033839C ? lbl_8033839C(0, block) : (void)0),
            fn_801CA9D0(), 1) : 0)) return;
        {
            unsigned long command = lbl_80338394;
            int isDma;
            if (command == 1 || command == 4 || command == 5 || command == 14) {
                isDma = 1;
                goto dma_done_2;
            }
            if (command == lbl_80337E1C) {
                isDma = 1;
                goto dma_done_2;
            }
            isDma = 0;
        dma_done_2:
            if (isDma) {
                if (lbl_80338378->transferredSize != lbl_80338378->length) {
                    fn_801CAC00(lbl_80338378);
                } else {
                    block = lbl_80338378;
                    lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
                    block->state = 0;
                    if (block->callback) block->callback(block->transferredSize, block);
                    fn_801CA9D0();
                }
                return;
            }
        }
        {
            unsigned long command = *(volatile unsigned long *)&lbl_80338394;
            int i, isImmediate;
            if ((command - 9) <= 3) {
                isImmediate = 1;
                goto immediate_done;
            }
            for (i = 0; i < 3; ++i) {
                if (command == lbl_8024E150[i]) {
                    isImmediate = 1;
                    goto immediate_done;
                }
            }
            isImmediate = 0;
        immediate_done:
            if (isImmediate) {
                if (*(volatile unsigned long *)&lbl_80338394 == 11 ||
                    *(volatile unsigned long *)&lbl_80338394 == 10) {
                    result = fn_801CA8EC_DIRegs[8] << 2;
                } else {
                    result = fn_801CA8EC_DIRegs[8];
                }
                block = lbl_80338378;
                lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
                block->state = 0;
                if (block->callback) block->callback(result, block);
                fn_801CA9D0();
                return;
            }
        }
        if (*(volatile unsigned long *)&lbl_80338394 == 6) {
            if (lbl_80338378->currTransferSize == 0) {
                if (fn_801CA8EC_DIRegs[8] & 1) {
                    block = lbl_80338378;
                    lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
                    block->state = 9;
                    if (block->callback) block->callback(-2, block);
                    fn_801CA9D0();
                } else {
                    lbl_8033838C = 0;
                    lbl_80338378->currTransferSize = 1;
                    fn_801CD3A0(0, lbl_80338378->length, lbl_80338378->offset, fn_801CAF20);
                }
            } else {
                block = lbl_80338378;
                lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
                block->state = 0;
                if (block->callback) block->callback(0, block);
                fn_801CA9D0();
            }
        } else {
            block = lbl_80338378;
            lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
            block->state = 0;
            if (block->callback) block->callback(0, block);
            fn_801CA9D0();
        }
        return;
    }
    if (*(volatile unsigned long *)&lbl_80338394 == 14) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234567);
        fn_801CD1EC(fn_801C9B5C);
        return;
    }
    if ((*(volatile unsigned long *)&lbl_80338394 == 1 ||
        *(volatile unsigned long *)&lbl_80338394 == 4 ||
        *(volatile unsigned long *)&lbl_80338394 == 5 ||
        *(volatile unsigned long *)&lbl_80338394 == 14)) {
        block = lbl_80338378;
        if (block->transferredSize != block->length) goto request_error;
        {
            int cancelled;
            if (*(volatile unsigned long *)&lbl_80338398) {
                lbl_803383A0 = 0;
                *(volatile unsigned long *)&lbl_80338398 = 0;
                lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
                block->state = 10;
                if (block->callback) block->callback(-3, block);
                if (lbl_8033839C) lbl_8033839C(0, block);
                fn_801CA9D0();
                cancelled = 1;
                goto cancel_done_3;
            }
            cancelled = 0;
        cancel_done_3:
            if (cancelled) return;
        }
        block = lbl_80338378;
        lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
        block->state = 0;
        if (block->callback) block->callback(block->transferredSize, block);
        fn_801CA9D0();
        return;
    }
request_error:
    fn_801CD278(fn_801C9D18);
}

/* Asynchronous DVD read; queue submission is expanded locally. */
extern int lbl_80337E0C;
extern volatile int lbl_80338384;
extern int fn_801CC18C(sdk_fn_801CC2EC_s32 prio,
                       sdk_fn_801CC2EC_DVDCommandBlock *block);

int fn_801CB558(sdk_fn_801CC2EC_DVDCommandBlock *block, void *addr,
                 signed long length, signed long offset,
                 sdk_fn_801CC2EC_DVDCBCallback callback, signed long prio)
{
    int idle;

    block->command = 1;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;
    {
        sdk_fn_801CC2EC_DVDCommandBlock *queuedBlock = block;
        int result;
        int enabled;

        if (lbl_80337E0C &&
            (block->command == 1 || block->command == 4 ||
             block->command == 5 || block->command == 14)) {
            func_801BEEA0(block->addr, block->length);
        }
        enabled = fn_801C0D3C();
        queuedBlock->state = 2;
        result = fn_801CC18C(prio, block);
        if (lbl_80338378 == 0 && lbl_80338384 == 0) {
            fn_801CA9D0();
        }
        fn_801C0D64(enabled);
        idle = result;
    }
    return idle;
}

extern int lbl_80337E0C;

extern volatile int lbl_80338384;

extern int fn_801CC18C(sdk_fn_801CC2EC_s32 prio,
                       sdk_fn_801CC2EC_DVDCommandBlock *block);

int fn_801CB634(sdk_fn_801CC2EC_DVDCommandBlock *block, void *addr,
                 signed long length, signed long offset,
                 sdk_fn_801CC2EC_DVDCBCallback callback)
{
    int idle;

    block->command = 4;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;
    {
        sdk_fn_801CC2EC_DVDCommandBlock *queuedBlock = block;
        int result;
        int enabled;

        if (lbl_80337E0C &&
            (block->command == 1 || block->command == 4 ||
             block->command == 5 || block->command == 14)) {
            func_801BEEA0(block->addr, block->length);
        }
        enabled = fn_801C0D3C();
        queuedBlock->state = 2;
        result = fn_801CC18C(2, block);
        if (lbl_80338378 == 0 && lbl_80338384 == 0) {
            fn_801CA9D0();
        }
        fn_801C0D64(enabled);
        idle = result;
    }
    return idle;
}

int fn_801CB704(sdk_fn_801CC2EC_DVDCommandBlock *block, void *addr,
                 sdk_fn_801CC2EC_DVDCBCallback callback)
{
    int idle;

    block->command = 5;
    block->addr = addr;
    block->length = 32;
    block->offset = 0;
    block->transferredSize = 0;
    block->callback = callback;
    {
        sdk_fn_801CC2EC_DVDCommandBlock *queuedBlock = block;
        int result;
        int enabled;

        if (lbl_80337E0C &&
            (block->command == 1 || block->command == 4 ||
             block->command == 5 || block->command == 14)) {
            func_801BEEA0(block->addr, block->length);
        }
        enabled = fn_801C0D3C();
        queuedBlock->state = 2;
        result = fn_801CC18C(2, block);
        if (lbl_80338378 == 0 && lbl_80338384 == 0) {
            fn_801CA9D0();
        }
        fn_801C0D64(enabled);
        idle = result;
    }
    return idle;
}

extern int lbl_80337E0C;

extern volatile int lbl_80338384;

extern int fn_801CC18C(sdk_fn_801CC2EC_s32 prio, sdk_fn_801CC2EC_DVDCommandBlock *block);

/* Asynchronous DVD stream cancellation; queue submission is expanded locally. */
int fn_801CB7D8(sdk_fn_801CC2EC_DVDCommandBlock *block,
                 sdk_fn_801CC2EC_DVDCBCallback callback)
{
    int idle;

    {
        int result;
        int enabled;

        block->command = 7;
        block->callback = callback;
        if (lbl_80337E0C &&
            (block->command == 1 || block->command == 4 ||
             block->command == 5 || block->command == 14)) {
            func_801BEEA0(block->addr, block->length);
        }
        enabled = fn_801C0D3C();
        block->state = 2;
        result = fn_801CC18C(1, block);
        if (lbl_80338378 == 0 && lbl_80338384 == 0) {
            fn_801CA9D0();
        }
        fn_801C0D64(enabled);
        idle = result;
    }
    return idle;
}

/* DVDInquiryAsync; preserved MKDD dvd.c, queue submission expanded. */
int fn_801CB894(sdk_fn_801CC2EC_DVDCommandBlock *block, void *info,
                 sdk_fn_801CC2EC_DVDCBCallback callback)
{
    int idle;

    block->command = 14;
    block->addr = info;
    block->length = 32;
    block->transferredSize = 0;
    block->callback = callback;
    {
        sdk_fn_801CC2EC_DVDCommandBlock *queuedBlock = block;
        int result;
        int enabled;

        if (lbl_80337E0C &&
            (block->command == 1 || block->command == 4 ||
             block->command == 5 || block->command == 14)) {
            func_801BEEA0(block->addr, block->length);
        }
        enabled = fn_801C0D3C();
        queuedBlock->state = 2;
        result = fn_801CC18C(2, block);
        if (lbl_80338378 == 0 && lbl_80338384 == 0) {
            fn_801CA9D0();
        }
        fn_801C0D64(enabled);
        idle = result;
    }
    return idle;
}

/* DVDReset, matching the reset sequence in MKDD libs/dolphin/dvd/dvd.c. */
extern void fn_801CD560(void);
extern volatile unsigned long fn_801CB964_DIRegs[10] : 0xCC006000;
extern volatile int lbl_803383B0;
extern volatile unsigned long lbl_803383A0;

void fn_801CB964(void)
{
    fn_801CD560();
    fn_801CB964_DIRegs[0] = 0x2a;
    fn_801CB964_DIRegs[1] = fn_801CB964_DIRegs[1];
    lbl_803383B0 = 0;
    lbl_803383A0 = 0;
}



extern int lbl_80337E0C;

int fn_801CBAA0(int enable)
{
    int previous = lbl_80337E0C;
    lbl_80337E0C = enable;
    return previous;
}

extern int fn_801C0D3C(void);
extern int fn_801C0D64(int level);
extern void fn_801CA9D0(void);
extern volatile int lbl_80338384;
extern volatile int lbl_80338388;

/* DVDResume: resume queue processing under the interrupt lock. */
void fn_801CBAB0(void)
{
    int enabled = fn_801C0D3C();

    lbl_80338384 = 0;
    if (lbl_80338388 != 0) {
        lbl_80338388 = 0;
        fn_801CA9D0();
    }
    fn_801C0D64(enabled);
}

typedef void (*CancelLowCallback)(unsigned long);
extern CancelLowCallback fn_801CD630(void);
extern int fn_801CD61C(void);
extern void fn_801CA8EC(unsigned long);
extern int __DVDDequeueWaitingQueue(sdk_fn_801CC2EC_DVDCommandBlock *block);

/* DVDCancelAsync. The motor-stop path releases the executing command before callbacks. */
int fn_801CBB00(sdk_fn_801CC2EC_DVDCommandBlock *block, sdk_fn_801CC2EC_DVDCBCallback callback) {
    int enabled;
    CancelLowCallback old;
    sdk_fn_801CC2EC_DVDCommandBlock *finished; /* Present in the SDK source and accounts for the stack frame. */

    enabled = fn_801C0D3C();

    switch (block->state) {
    case -1:
    case 0:
    case 10:
        if (callback)
            (*callback)(0, block);
        break;

    case 1:
        if (lbl_80338398) {
            fn_801C0D64(enabled);
            return 0;
        }

        lbl_80338398      = 1;
        lbl_8033839C = callback;
        if (block->command == 4 || block->command == 1) {
            fn_801CD61C();
        }
        break;

    case 2:
        __DVDDequeueWaitingQueue(block);
        block->state = 10;
        if (block->callback)
            (block->callback)(-3, block);
        if (callback)
            (*callback)(0, block);
        break;

    case 3:
        switch (block->command) {
        case 5:
        case 4:
        case 13:
        case 15:
            if (callback)
                (*callback)(0, block);
            break;

        default:
            if (lbl_80338398) {
                fn_801C0D64(enabled);
                return 0;
            }
            lbl_80338398      = 1;
            lbl_8033839C = callback;
            break;
        }
        break;

    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        old = fn_801CD630();
        if (old != fn_801CA8EC) {
            fn_801C0D64(enabled);
            return 0;
        }

        if (block->state == 4)
            lbl_803383A0 = 3;
        if (block->state == 5)
            lbl_803383A0 = 4;
        if (block->state == 6)
            lbl_803383A0 = 1;
        if (block->state == 11)
            lbl_803383A0 = 2;
        if (block->state == 7)
            lbl_803383A0 = 7;

        lbl_80338378 = &lbl_80318B60;
        block->state = 10;
        if (block->callback) {
            (block->callback)(-3, block);
        }
        if (callback) {
            (callback)(0, block);
        }
        fn_801CA9D0();
        break;
    }

    fn_801C0D64(enabled);
    return 1;
}

extern int fn_801CBB00(sdk_fn_801CC2EC_DVDCommandBlock *block,
                       sdk_fn_801CC2EC_DVDCBCallback callback);
extern void fn_801CBE28(sdk_fn_801CC2EC_s32 result,
                        sdk_fn_801CC2EC_DVDCommandBlock *block);
extern unsigned char lbl_80338370[8];
extern void fn_801C3D24(void *queue);

/* Synchronous DVD cancellation; wait for the command to reach a terminal state. */
int fn_801CBD7C(void *argument)
{
    sdk_fn_801CC2EC_DVDCommandBlock *block = argument;
    int enabled;
    signed long state;
    unsigned long command;

    if (!fn_801CBB00(block, fn_801CBE28))
        return -1;
    enabled = fn_801C0D3C();
    for (;;) {
        state = block->state;
        if (state == 0 || state == -1 || state == 10)
            break;
        if (state == 3) {
            command = block->command;
            if (command - 4 <= 1 || command == 13 || command == 15)
                break;
        }
        fn_801C3D24(lbl_80338370);
    }
    fn_801C0D64(enabled);
    return 0;
}

extern unsigned char lbl_80338370[8];
extern void fn_801C3E10(void *queue);

/* DVD cancel completion callback; result and block are intentionally unused. */
void fn_801CBE28(sdk_fn_801CC2EC_s32 result, sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    fn_801C3E10(lbl_80338370);
}

extern sdk_fn_801CC2EC_DVDCommandBlock *fn_801CC1F4(void);

/* Cancel all DVD commands asynchronously while queue processing is paused. */
int fn_801CBE4C(sdk_fn_801CC2EC_DVDCBCallback callback)
{
    /* Preserve the callback value across the nested interrupt locks. */
    unsigned long savedCallback = (unsigned long)callback;
    int enabled;
    int result;
    sdk_fn_801CC2EC_DVDCommandBlock *block;

    enabled = fn_801C0D3C();
    {
        int pauseEnabled = fn_801C0D3C();
        lbl_80338384 = 1;
        if (lbl_80338378 == 0)
            lbl_80338388 = 1;
        fn_801C0D64(pauseEnabled);
    }
    while ((block = fn_801CC1F4()) != 0)
        fn_801CBB00(block, 0);

    if (lbl_80338378 != 0) {
        result = fn_801CBB00(lbl_80338378, (sdk_fn_801CC2EC_DVDCBCallback)savedCallback);
    } else {
        result = 1;
        if (savedCallback != 0)
            ((sdk_fn_801CC2EC_DVDCBCallback)savedCallback)(0, 0);
    }
    {
        int resumeEnabled = fn_801C0D3C();
        lbl_80338384 = 0;
        if (lbl_80338388 != 0) {
            lbl_80338388 = 0;
            fn_801CA9D0();
        }
        fn_801C0D64(resumeEnabled);
    }
    fn_801C0D64(enabled);
    return result;
}

int fn_801CBF40(void)
{
    int enabled;
    signed long state;
    int result;
    unsigned long cover;

    enabled = fn_801C0D3C();
    if (lbl_80338390)
        state = -1;
    else if (lbl_80338388)
        state = 8;
    else if (lbl_80338378 == 0)
        state = 0;
    else if (lbl_80338378 == &lbl_80318B60)
        state = 0;
    else
        state = lbl_80338378->state;

    switch (state) {
    case 1:
    case 2:
    case 9:
    case 10:
        result = 1;
        break;
    case -1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        result = 0;
        break;
    case 0:
    case 8:
        cover = fn_801CB964_DIRegs[1];
        if (((cover >> 2) & 1) || (cover & 1))
            result = 0;
        else if (lbl_803383A0 != 0)
            result = 0;
        else
            result = 1;
        break;
    }
    fn_801C0D64(enabled);
    return result;
}

void fn_801CC038(sdk_fn_801CC2EC_DVDCBCallback callback)
{
    int cancelEnabled;
    unsigned long savedCallback;
    int enabled;
    sdk_fn_801CC2EC_DVDCommandBlock *block;

    savedCallback = (unsigned long)callback;
    enabled = fn_801C0D3C();
    fn_801CC154();
    if (lbl_80338398 != 0) {
        lbl_8033839C = (sdk_fn_801CC2EC_DVDCBCallback)savedCallback;
    } else {
        if (lbl_80338378 != 0)
            lbl_80338378->callback = 0;
        cancelEnabled = fn_801C0D3C();
        {
            int pauseEnabled = fn_801C0D3C();
            lbl_80338384 = 1;
            if (lbl_80338378 == 0)
                lbl_80338388 = 1;
            fn_801C0D64(pauseEnabled);
        }
        while ((block = fn_801CC1F4()) != 0)
            fn_801CBB00(block, 0);
        if (lbl_80338378 != 0) {
            fn_801CBB00(lbl_80338378,
                        (sdk_fn_801CC2EC_DVDCBCallback)savedCallback);
        } else if (savedCallback != 0) {
            ((sdk_fn_801CC2EC_DVDCBCallback)savedCallback)(0, 0);
        }
        {
            int resumeEnabled = fn_801C0D3C();
            lbl_80338384 = 0;
            if (lbl_80338388 != 0) {
                lbl_80338388 = 0;
                fn_801CA9D0();
            }
            fn_801C0D64(resumeEnabled);
        }
        fn_801C0D64(cancelEnabled);
    }
    fn_801C0D64(enabled);
}



/* Four DVD waiting-queue sentinels, each containing next/prev links. */
typedef struct {
    sdk_fn_801CC2EC_DVDCommandBlock *next;
    sdk_fn_801CC2EC_DVDCommandBlock *prev;
} DVDWaitingQueue;
extern DVDWaitingQueue lbl_80318BB8[4];

/* __DVDPushWaitingQueue; MKDD libs/dolphin/dvd/dvdqueue.c. */
int fn_801CC18C(sdk_fn_801CC2EC_s32 prio, sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    int enabled;
    sdk_fn_801CC2EC_DVDCommandBlock *q;

    enabled = fn_801C0D3C();
    q = (sdk_fn_801CC2EC_DVDCommandBlock *)&lbl_80318BB8[prio];
    q->prev->next = block;
    block->prev = q->prev;
    block->next = q;
    q->prev = block;
    fn_801C0D64(enabled);
    return 1;
}

/* __DVDPopWaitingQueue; preserved MKDD dvdqueue.c, local pop expansion. */
sdk_fn_801CC2EC_DVDCommandBlock *fn_801CC1F4(void)
{
    unsigned long i;
    int enabled;
    sdk_fn_801CC2EC_DVDCommandBlock *q;

    enabled = fn_801C0D3C();
    for (i = 0; i < 4; i++) {
        q = (sdk_fn_801CC2EC_DVDCommandBlock *)&lbl_80318BB8[i];
        if (q->next != q) {
            sdk_fn_801CC2EC_DVDCommandBlock *tmp;
            int innerEnabled;
            sdk_fn_801CC2EC_DVDCommandBlock *innerQ;

            fn_801C0D64(enabled);
            innerEnabled = fn_801C0D3C();
            innerQ = (sdk_fn_801CC2EC_DVDCommandBlock *)&lbl_80318BB8[(signed long)i];
            tmp = innerQ->next;
            innerQ->next = tmp->next;
            tmp->next->prev = innerQ;
            fn_801C0D64(innerEnabled);
            tmp->next = 0;
            tmp->prev = 0;
            return tmp;
        }
    }
    fn_801C0D64(enabled);
    return 0;
}

/* __DVDCheckWaitingQueue; MKDD libs/dolphin/dvd/dvdqueue.c. */
int fn_801CC294(void)
{
    unsigned long i;
    int enabled;
    sdk_fn_801CC2EC_DVDCommandBlock *q;

    enabled = fn_801C0D3C();
    for (i = 0; i < 4; i++) {
        q = (sdk_fn_801CC2EC_DVDCommandBlock *)&lbl_80318BB8[i];
        if (q->next != q) {
            fn_801C0D64(enabled);
            return 1;
        }
    }
    fn_801C0D64(enabled);
    return 0;
}

/* ErrorCode2Num; adapted from preserved MKDD dvderror.c. */
extern unsigned long lbl_8024E370[18];

unsigned char fn_801CC34C(unsigned long errorCode)
{
    unsigned long i;

    for (i = 0; i < sizeof(lbl_8024E370) / sizeof(lbl_8024E370[0]); i++) {
        if (lbl_8024E370[i] == errorCode) {
            return (unsigned char)i;
        }
    }

    if ((errorCode >= 0x00100000) && (errorCode <= 0x00100008)) {
        return 17;
    }

    return 29;
}

extern unsigned char fn_801CC34C(unsigned long errorCode);

extern void *fn_801C2524(void);

extern int fn_801C28AC(int commit);

/* __DVDStoreErrorCode: MKDD dvderror.c Convert expanded locally. */
void fn_801CC468(unsigned long error)
{
    unsigned char *sram;
    unsigned char num;

    if (error == 0x01234567) {
        num = 255;
    } else if (error == 0x01234568) {
        num = 254;
    } else {
        unsigned long statusCode;
        unsigned long errorCode;
        unsigned char errorNum;

        statusCode = (error & 0xff000000) >> 24;
        errorCode = error & 0x00ffffff;
        errorNum = fn_801CC34C(errorCode);
        if (statusCode >= 6)
            statusCode = 6;
        num = (unsigned char)(statusCode * 30 + errorNum);
    }
    sram = fn_801C2524();
    sram[0x24] = num;
    fn_801C28AC(1);
}

/* DVDCompareDiskID; adapted from preserved MKDD dvdidutils.c. */
extern int fn_801F6908(const char *a, const char *b, unsigned long length);

int fn_801CC4E4(const sdk_fn_801CC2EC_DVDDiskID *id1, const sdk_fn_801CC2EC_DVDDiskID *id2)
{

    if (id1->gameName[0] && id2->gameName[0] && fn_801F6908(&id1->gameName[0], &id2->gameName[0], 4))
    {
        return 0;
    }

    if (!id1->company[0] || !id2->company[0] || fn_801F6908(&id1->company[0], &id2->company[0], 2))
    {
        return 0;
    }

    if (id1->diskNumber != 0xff && id2->diskNumber != 0xff && id1->diskNumber != id2->diskNumber)
    {
        return 0;
    }

    if (id1->gameVersion != 0xff && id2->gameVersion != 0xff &&
        id1->gameVersion != id2->gameVersion)
    {
        return 0;
    }

    return 1;
}



/* DVD bootstrap completion callback; reconstructed from original assembly. */
typedef struct fn_801CC60C_BootHeader {
    unsigned long bootFile;
    unsigned long offset;
    unsigned long length;
    unsigned long memorySize;
    void *address;
} fn_801CC60C_BootHeader;
extern int lbl_803383D8;
extern fn_801CC60C_BootHeader *lbl_803383DC;
extern void *lbl_803383E0;
extern int fn_801CB634(sdk_fn_801CC2EC_DVDCommandBlock *block, void *addr,
                       signed long length, signed long offset,
                       sdk_fn_801CC2EC_DVDCBCallback callback);
extern int fn_801CB704(sdk_fn_801CC2EC_DVDCommandBlock *block, void *diskID,
                       sdk_fn_801CC2EC_DVDCBCallback callback);

void fn_801CC60C(signed long result, sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    if (result > 0) {
        switch (lbl_803383D8) {
        case 0:
            lbl_803383D8 = 1;
            fn_801CB634(block, lbl_803383DC, 32, 0x420, fn_801CC60C);
            break;
        case 1:
            lbl_803383D8 = 2;
            fn_801CB634(block, lbl_803383DC->address,
                       (lbl_803383DC->length + 31) & ~31,
                       lbl_803383DC->offset, fn_801CC60C);
            break;
        }
    } else if (result == -1) {
        return;
    } else if (result == -4) {
        lbl_803383D8 = 0;
        fn_801CB964();
        fn_801CB704(block, lbl_803383E0, fn_801CC60C);
    }
}

void fn_801CC6E4(void)
{
    extern char lbl_80337E68[2];
    extern char lbl_80337E6C[4];
    extern char lbl_80337E70[3];
    extern unsigned char lbl_80318BD8[64];
    extern sdk_fn_801CC2EC_DVDCommandBlock lbl_80318C18;
    extern signed long fn_801CB9F4(void);
    extern void *func_801BEBD8(void);
    extern void func_801BEBE8(void *address);
    extern void fn_801CC60C(signed long result, sdk_fn_801CC2EC_DVDCommandBlock *block);
    unsigned char idBuffer[64];
    sdk_fn_801CC2EC_DVDDiskID *id;
    DVDBootInfo *boot;

    func_801BEBD8();
    lbl_803383E0 = (void *)(((unsigned long)idBuffer + 31) & ~31);
    lbl_803383DC = (fn_801CC60C_BootHeader *)(((unsigned long)lbl_80318BD8 + 31) & ~31);
    fn_801CB964();
    fn_801CB704(&lbl_80318C18, lbl_803383E0, fn_801CC60C);
    while (fn_801CB9F4() != 0) {}
    id = (sdk_fn_801CC2EC_DVDDiskID *)0x80000000;
    boot = (DVDBootInfo *)0x80000000;
    boot->fstStart = lbl_803383DC->address;
    boot->fstMaxLength = lbl_803383DC->memorySize;
    func_801B89C8(id, lbl_803383E0, 32);
    debug_printf(lbl_80337E68);
    debug_printf("  Game Name ... %c%c%c%c\n", id->gameName[0], id->gameName[1], id->gameName[2], id->gameName[3]);
    debug_printf("  Company ..... %c%c\n", id->company[0], id->company[1]);
    debug_printf("  Disk # ...... %d\n", id->diskNumber);
    debug_printf("  Game ver .... %d\n", id->gameVersion);
    debug_printf("  Streaming ... %s\n", id->streaming == 0 ? lbl_80337E6C : lbl_80337E70);
    debug_printf(lbl_80337E68);
    func_801BEBE8(lbl_803383DC->address);
}

/* __DVDInitWA: reset the command queue and initialize workaround/alarm state. */
extern int lbl_8033842C;
typedef struct DVDQueueCommand {
    int command;
    void *address;
    unsigned long length;
    unsigned long offset;
    void (*callback)(unsigned long);
} DVDQueueCommand;

typedef union DVDQueueWorkspace {
    int words[26];
    struct {
        DVDQueueCommand commands[3];
        struct OSAlarm workaroundAlarm;
    } queue;
} DVDQueueWorkspace;

extern DVDQueueWorkspace lbl_80318C48;
extern void fn_801CD648(unsigned long type, unsigned long seekLocation);
extern void func_801BE218(void);

void fn_801CC84C(void)
{
    lbl_8033842C = 0;
    lbl_80318C48.words[0] = -1;
    fn_801CD648(0, 0);
    func_801BE218();
}

#pragma push /* fn_801CCB6C context */
DVDQueueWorkspace lbl_80318C48;
struct OSAlarm;
struct OSContext;
void fn_801CCB6C(struct OSAlarm *alarm, struct OSContext *context)
{
    extern void fn_801CCC60(void *, unsigned long, unsigned long, void (*)(unsigned long));
    int n = *(volatile int *)&lbl_8033842C;
    if (lbl_80318C48.queue.commands[n].command == 1) {
        ++*(volatile int *)&lbl_8033842C;
        fn_801CCC60(lbl_80318C48.queue.commands[n].address, lbl_80318C48.queue.commands[n].length,
                    lbl_80318C48.queue.commands[n].offset, lbl_80318C48.queue.commands[n].callback);
    } else if (lbl_80318C48.queue.commands[n].command == 2) {
        ++*(volatile int *)&lbl_8033842C;
        fn_801CD088(lbl_80318C48.queue.commands[n].offset, lbl_80318C48.queue.commands[n].callback);
    }
}
#pragma pop

typedef struct OSContext {
    unsigned long gpr[32];
    unsigned long cr, lr, ctr, xer;
    double fpr[32];
    unsigned long fpscr_pad, fpscr;
    unsigned long srr0, srr1;
    unsigned short mode, state;
    unsigned long gqr[8];
    unsigned long psf_pad;
    double psf[32];
} OSContext;

typedef struct OSAlarm OSAlarm;

extern unsigned long fn_801C1104(unsigned long mask);

extern void func_801BF810(OSContext *context);

extern void func_801BF648(OSContext *context);

extern void (*lbl_803383F0)(unsigned long intType);

/* DVD timeout alarm handler: invoke the saved callback in a clean context. */
void fn_801CCBF0(OSAlarm *alarm, OSContext *context)
{
    OSContext temporary;
    void (*callback)(unsigned long intType);

    fn_801C1104(0x400);
    func_801BF810(&temporary);
    func_801BF648(&temporary);
    callback = lbl_803383F0;
    lbl_803383F0 = 0;
    if (callback != 0) {
        callback(0x10);
    }
    func_801BF810(&temporary);
    func_801BF648(context);
}

extern int lbl_803383E8;

extern volatile int lbl_80338428;

extern unsigned long lbl_803383EC;

extern signed long long lbl_80338420;

extern signed long long fn_801C3FE0(void);

extern void fn_801CCBF0(OSAlarm *alarm, OSContext *context);

void fn_801CCC60(void *address, unsigned long length, unsigned long offset,
                 void (*callback)(unsigned long intType))
{
    unsigned long ticks;
    /* Original shared BSS base: the timeout alarm follows at +0x68. */
    int *work = lbl_80318C48.words;

    *(volatile int *)&lbl_803383E8 = 0;
    lbl_803383F0 = callback;
    lbl_80338428 = 1;
    lbl_80338420 = fn_801C3FE0();
    fn_801CB964_DIRegs[2] = 0xa8000000;
    fn_801CB964_DIRegs[3] = offset >> 2;
    fn_801CB964_DIRegs[4] = length;
    fn_801CB964_DIRegs[5] = (unsigned long)address;
    fn_801CB964_DIRegs[6] = length;
    lbl_803383EC = length;
    fn_801CB964_DIRegs[7] = 3;
    if (length > 0xa00000) {
        ticks = 20 * (*(unsigned long *)0x800000f8 / 4);
        OSCreateAlarm((OSAlarm *)(work + 26));
        func_801BE4C4((OSAlarm *)(work + 26), ticks, fn_801CCBF0);
    } else {
        ticks = 10 * (*(unsigned long *)0x800000f8 / 4);
        OSCreateAlarm((OSAlarm *)(work + 26));
        func_801BE4C4((OSAlarm *)(work + 26), ticks, fn_801CCBF0);
    }
}



typedef void (*InterruptDVDCallback)(unsigned long);
typedef struct DVDInterruptBuffer {
    void *address;
    unsigned long length, offset;
} DVDInterruptBuffer;
typedef struct DVDReadWorkspace {
    OSAlarm timeoutAlarm, breakAlarm;
    DVDInterruptBuffer previous, current;
} DVDReadWorkspace;
extern DVDReadWorkspace lbl_80318CB0;
typedef struct DVDInterruptWorkspace {
    DVDQueueCommand commands[3];
    unsigned char queuePadding[4], workaroundAlarm[40], timeout[40], breakAlarm[40];
    DVDInterruptBuffer previous, current;
} DVDInterruptWorkspace;
extern int lbl_80337E78, lbl_80338408;
extern volatile int lbl_80338404;
extern volatile unsigned long lbl_80338400;
extern volatile signed long long lbl_803383F8, lbl_80338418;
extern InterruptDVDCallback lbl_803383F4;
extern void fn_801CCC60(void *, unsigned long, unsigned long, InterruptDVDCallback);

static inline int ProcessNextCommand(DVDInterruptWorkspace *work)
{
    int n = (*(volatile int *)&lbl_8033842C);

    if (work->commands[n].command == 1) {
        ++(*(volatile int *)&lbl_8033842C);
        fn_801CCC60(work->commands[n].address, work->commands[n].length, work->commands[n].offset, work->commands[n].callback);
        return 1;
    } else if (work->commands[n].command == 2) {
        ++(*(volatile int *)&lbl_8033842C);
        fn_801CD088(work->commands[n].offset, work->commands[n].callback);
        return 1;
    }

    return 0;
}

/* SDK __DVDInterruptHandler */
void fn_801CC88C(short interrupt, void *context)
{
    DVDInterruptWorkspace *work = (DVDInterruptWorkspace *)&lbl_80318C48;
    InterruptDVDCallback cb;
    OSContext exceptionContext;
    unsigned long cause = 0;
    unsigned long reg;
    unsigned long intr;
    unsigned long mask;

    if (lbl_80338428) {
        lbl_80338418 = fn_801C3FE0();
        lbl_80337E78        = 0;
        work->previous.address        = work->current.address;
        work->previous.length      = work->current.length;
        work->previous.offset      = work->current.offset;
        if ((*(volatile int *)&lbl_803383E8) == 1) {
            cause |= 8;
        }
    }

    lbl_80338428 = 0;
    (*(volatile int *)&lbl_803383E8)      = 0;
    reg                = fn_801CB964_DIRegs[0];
    mask               = reg & 0x2a;
    intr               = (reg & 0x54) & (mask << 1);

    if (intr & 0x40) {
        cause |= 8;
    }

    if (intr & 0x10) {
        cause |= 1;
    }

    if (intr & 4) {
        cause |= 2;
    }

    if (cause) {
        lbl_80338400 = 0;
        func_801BE52C((OSAlarm *)work->timeout);
    }

    fn_801CB964_DIRegs[0] = intr | mask;

    if (lbl_80338400 && (fn_801C3FE0() - lbl_803383F8) < (200 * ((*(unsigned long *)0x800000f8 / 4) / 1000))) {
        reg  = fn_801CB964_DIRegs[1];
        mask = reg & 0x2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            if (lbl_803383F4) {
                lbl_803383F4(4);
            }
            lbl_803383F4 = 0;
        }

        fn_801CB964_DIRegs[1] = fn_801CB964_DIRegs[1];
    } else if (lbl_80338404) {
        reg  = fn_801CB964_DIRegs[1];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);

        if (intr & 4) {
            cause |= 4;
        }

        fn_801CB964_DIRegs[1]       = intr | mask;
        lbl_80338404 = 0;
    } else {
        fn_801CB964_DIRegs[1] = 0;
    }

    if ((cause & 8) && !(*(volatile int *)&lbl_80338408)) {
        cause &= ~8;
    }

    if ((cause & 1)) {
        if (ProcessNextCommand(work)) {
            return;
        }
    } else {
        work->commands[0].command = -1;
        (*(volatile int *)&lbl_8033842C)  = 0;
    }

    func_801BF810(&exceptionContext);
    func_801BF648(&exceptionContext);

    if (cause) {
        cb       = lbl_803383F0;
        lbl_803383F0 = 0;
        if (cb) {
            cb(cause);
        }

        (*(volatile int *)&lbl_80338408) = 0;
    }

    func_801BF810(&exceptionContext);
    func_801BF648(context);
}

extern void fn_801CCD70(void *, unsigned long, unsigned long, InterruptDVDCallback);

extern void fn_801CCB6C(OSAlarm *, OSContext *);

extern void OSCreateAlarm(OSAlarm *);

extern void func_801BE4C4(OSAlarm *, signed long long, void (*)(OSAlarm *, OSContext *));

extern volatile unsigned long lbl_8033840C;

extern sdk_fn_801CBF38_DVDDiskID *DVDGetCurrentDiskID(void);

extern unsigned long dvdBusClock : 0x800000F8;

#pragma push /* fn_801CCDF0 context */
/* Isolated MWCC BSS array [3]. */
static DVDQueueCommand *const dvdReadCommands = lbl_80318C48.queue.commands;
/* Isolated MWCC BSS array [1]. */
static OSAlarm *const dvdWorkaroundAlarm = &lbl_80318C48.queue.workaroundAlarm;
/* Isolated MWCC BSS array [1]. */
static OSAlarm *const dvdTimeoutAlarm = &lbl_80318CB0.timeoutAlarm;
/* Isolated MWCC BSS array [1]. */
static OSAlarm *const dvdBreakAlarm = &lbl_80318CB0.breakAlarm;
/* Isolated MWCC BSS array [1]. */
static DVDInterruptBuffer *const dvdPreviousRead = &lbl_80318CB0.previous;
/* Isolated MWCC BSS array [1]. */
static DVDInterruptBuffer *const dvdCurrentRead = &lbl_80318CB0.current;

static inline int dvdReadHitsCache(DVDInterruptBuffer *current, DVDInterruptBuffer *previous)
{
    unsigned long lastBlock = (previous->offset + previous->length - 1) >> 15;
    unsigned long currentBlock = current->offset >> 15;
    unsigned long cacheBlocks = (DVDGetCurrentDiskID()->streaming ? 1 : 0) ? 5 : 15;

    if (currentBlock > lastBlock - 2 || currentBlock < lastBlock + cacheBlocks + 3) {
        return 1;
    }
    return 0;
}

static inline void dvdReadNow(void *address, unsigned long length, unsigned long offset,
                              InterruptDVDCallback callback)
{
    dvdReadCommands[0].command = -1;
    *(volatile int *)&lbl_8033842C = 0;
    fn_801CCC60(address, length, offset, callback);
}

static inline void dvdReadAfterDelay(void *address, unsigned long length, unsigned long offset,
                                     InterruptDVDCallback callback, signed long long timeout)
{
    dvdReadCommands[0].command = 1;
    dvdReadCommands[0].address = address;
    dvdReadCommands[0].length = length;
    dvdReadCommands[0].offset = offset;
    dvdReadCommands[0].callback = callback;
    dvdReadCommands[1].command = -1;
    *(volatile int *)&lbl_8033842C = 0;
    OSCreateAlarm(dvdWorkaroundAlarm);
    func_801BE4C4(dvdWorkaroundAlarm, timeout, fn_801CCB6C);
}

int fn_801CCDF0(void *address, unsigned long length, unsigned long offset, InterruptDVDCallback callback)
{
    signed long long elapsed;
    unsigned long previous;

    fn_801CB964_DIRegs[6] = length;
    dvdCurrentRead->address = address;
    dvdCurrentRead->length = length;
    dvdCurrentRead->offset = offset;

    if (lbl_8033840C == 0) {
        dvdReadNow(address, length, offset, callback);
    } else if (lbl_8033840C == 1) {
        if (lbl_80337E78) {
            fn_801CCD70(address, length, offset, callback);
        } else {
            if (!dvdReadHitsCache(dvdCurrentRead, dvdPreviousRead)) {
                dvdReadNow(address, length, offset, callback);
            } else {
                previous = (dvdPreviousRead->offset + dvdPreviousRead->length - 1) >> 15;
                if (previous == dvdCurrentRead->offset >> 15 || previous + 1 == dvdCurrentRead->offset >> 15) {
                    elapsed = fn_801C3FE0() - lbl_80338418;
                    if ((5 * ((dvdBusClock / 4) / 1000)) < elapsed) {
                        dvdReadNow(address, length, offset, callback);
                    } else {
                        dvdReadAfterDelay(address, length, offset, callback,
                                        (5 * ((dvdBusClock / 4) / 1000)) - elapsed + ((500 * ((dvdBusClock / 4) / 125000)) / 8));
                    }
                } else {
                    fn_801CCD70(address, length, offset, callback);
                }
            }
        }
    }
    return 1;
}
#pragma pop

extern int lbl_803383E8;

extern void OSCreateAlarm(OSAlarm *alarm);

extern void func_801BE4C4(OSAlarm *alarm, signed long long ticks,
                         void (*handler)(OSAlarm *, OSContext *));

extern void fn_801CCBF0(OSAlarm *alarm, OSContext *context);

/* DVDLowSeek: submit a word-addressed seek and arm the timeout. */
int fn_801CD088(unsigned long offset, void (*callback)(unsigned long intType))
{
    unsigned long ticks;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CB964_DIRegs[2] = 0xab000000;
    fn_801CB964_DIRegs[3] = offset >> 2;
    fn_801CB964_DIRegs[7] = 1;
    ticks = 10 * (*(unsigned long *)0x800000f8 / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, ticks, fn_801CCBF0);
    return 1;
}



int fn_801CD148(sdk_fn_801CC2EC_DVDDiskID *buffer, void (*callback)(unsigned long intType))
{
    unsigned long ticks;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CB964_DIRegs[2] = 0xa8000040;
    fn_801CB964_DIRegs[3] = 0;
    fn_801CB964_DIRegs[4] = 32;
    fn_801CB964_DIRegs[5] = (unsigned long)buffer;
    fn_801CB964_DIRegs[6] = 32;
    fn_801CB964_DIRegs[7] = 3;
    ticks = 10 * (*(unsigned long *)0x800000f8 / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, ticks, fn_801CCBF0);
    return 1;
}



/* DVDLowRequestError; MKDD dvdlow.c corroborates the command and timeout.
 * Existing DVD DI register declaration supplies the absolute MMIO address. */
extern int lbl_803383E8;
extern void OSCreateAlarm(OSAlarm *alarm);
extern void func_801BE4C4(OSAlarm *alarm, signed long long ticks,
                         void (*handler)(OSAlarm *, OSContext *));
extern void fn_801CCBF0(OSAlarm *alarm, OSContext *context);

int fn_801CD278(void (*callback)(unsigned long intType))
{
    unsigned long ticks;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CB964_DIRegs[2] = 0xe0000000;
    fn_801CB964_DIRegs[7] = 1;
    ticks = 10 * (*(unsigned long *)0x800000f8 / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, ticks, fn_801CCBF0);
    return 1;
}

int fn_801CD304(fn_801CAC00_DVDDriveInfo *info,
                void (*callback)(unsigned long intType))
{
    unsigned long ticks;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CB964_DIRegs[2] = 0x12000000;
    fn_801CB964_DIRegs[4] = 32;
    fn_801CB964_DIRegs[5] = (unsigned long)info;
    fn_801CB964_DIRegs[6] = 32;
    fn_801CB964_DIRegs[7] = 3;
    ticks = 10 * (*(unsigned long *)0x800000f8 / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, ticks, fn_801CCBF0);
    return 1;
}

int fn_801CD3A0(unsigned long subcommand, unsigned long length,
                unsigned long offset, void (*callback)(unsigned long))
{
    unsigned long ticks;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CB964_DIRegs[2] = 0xe1000000 | subcommand;
    fn_801CB964_DIRegs[3] = offset >> 2;
    fn_801CB964_DIRegs[4] = length;
    fn_801CB964_DIRegs[7] = 1;
    ticks = 10 * (*(unsigned long *)0x800000f8 / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, ticks, fn_801CCBF0);
    return 1;
}

/* DVDLowRequestAudioStatus: command submission and timeout setup. */
extern volatile unsigned long fn_801CD438_DIRegs[10] : 0xCC006000;
extern int lbl_803383E8;
extern void fn_801CCBF0(OSAlarm *alarm, OSContext *context);
extern void OSCreateAlarm(OSAlarm *alarm);
extern void func_801BE4C4(OSAlarm *alarm, long long ticks,
                         void (*handler)(OSAlarm *, OSContext *));

int fn_801CD438(unsigned long subcommand, void (*callback)(unsigned long))
{
    unsigned long timeout;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CD438_DIRegs[2] = 0xE2000000 | subcommand;
    fn_801CD438_DIRegs[7] = 1;
    timeout = 10 * (*(unsigned long *)0x800000F8 / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, timeout, fn_801CCBF0);
    return 1;
}

int fn_801CD4C4(int enable, unsigned long length,
                void (*callback)(unsigned long intType))
{
    unsigned long ticks;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CD438_DIRegs[2] = 0xe4000000 | (enable ? 0x10000 : 0) | length;
    fn_801CD438_DIRegs[7] = 1;
    ticks = 10 * (*(unsigned long *)0x800000f8 / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, ticks, fn_801CCBF0);
    return 1;
}

extern volatile unsigned long fn_801CD560_PIRegs[12] : 0xCC003000;

extern signed long long fn_801C3FE0(void);

extern volatile unsigned long lbl_80338400;

extern volatile signed long long lbl_803383F8;

extern unsigned long fn_801CD560_BusClock : 0x800000F8;

void fn_801CD560(void)
{
    unsigned long reg;
    signed long long resetStart;

    fn_801CB964_DIRegs[1] = 2;
    reg = fn_801CD560_PIRegs[9];
    fn_801CD560_PIRegs[9] = (reg & ~4) | 1;
    resetStart = fn_801C3FE0();
    while ((fn_801C3FE0() - resetStart) < ((12 * ((fn_801CD560_BusClock / 4) / 125000)) / 8))
        ;
    fn_801CD560_PIRegs[9] = reg | 5;
    lbl_80338400 = 1;
    lbl_803383F8 = fn_801C3FE0();
}

extern int lbl_803383E8;
extern int lbl_80338408;

int fn_801CD61C(void)
{
    lbl_803383E8 = 1;
    lbl_80338408 = 1;
    return 1;
}

/* DVDLowClearCallback behavior; MKDD dvdlow.c has an additional revision-specific
 * WaitingCoverClose reset absent from this original function. */
typedef void (*DVDLowCallback)(unsigned long intType);
extern DVDLowCallback lbl_803383F0;
extern volatile unsigned long fn_801CD630_DIRegs[10] : 0xCC006000;

DVDLowCallback fn_801CD630(void)
{
    DVDLowCallback callback;

    fn_801CD630_DIRegs[1] = 0;
    callback = lbl_803383F0;
    lbl_803383F0 = 0;
    return callback;
}

extern int fn_801C0D3C(void);
extern int fn_801C0D64(int level);
extern volatile unsigned long lbl_8033840C;
extern unsigned long lbl_80338410;

void fn_801CD648(unsigned long type, unsigned long seekLocation)
{
    int enabled = fn_801C0D3C();

    lbl_8033840C = type;
    lbl_80338410 = seekLocation;
    fn_801C0D64(enabled);
}

extern volatile unsigned short fn_801CD68C_VIRegs[64] : 0xCC002000;
extern volatile unsigned long lbl_80338434;
extern unsigned long lbl_80338438;
extern unsigned char lbl_8033843C[8];
extern void (*lbl_80338444)(unsigned long);
extern void (*lbl_80338448)(unsigned long);
extern volatile unsigned long lbl_80338460;
extern volatile unsigned long long lbl_80338468;
extern unsigned long lbl_80338470;
extern unsigned long lbl_80338474;
extern unsigned long lbl_80338478;
extern unsigned long lbl_8033847C;
typedef struct fn_801CD68C_VIWork {
    volatile unsigned short regs[60];
    volatile unsigned short shadow[60];
    unsigned char configuration[0x58];
} fn_801CD68C_VIWork;
extern fn_801CD68C_VIWork lbl_80318D18;
extern unsigned long fn_801CEF1C(void);
extern void fn_801C8288(void);


extern unsigned long long fn_801B316C(unsigned long long value, int shift);
extern unsigned long long fn_801B3174(unsigned long long value, int shift);

static inline int fn_801CD68C_count(unsigned long long bit)
{
    unsigned long hi, lo;
    int value;
    hi = (unsigned long)fn_801B316C(bit, 32);
    lo = bit & 0xffffffff;
    value = __cntlzw(hi);
    if (value < 32) return value;
    return 32 + __cntlzw(lo);
}

void fn_801CD68C(short interrupt, OSContext *context)
{
  OSContext temporary;

  unsigned short reg;
  unsigned long interrupts = 0;
  fn_801CD68C_VIWork *base = &lbl_80318D18;

  reg = fn_801CD68C_VIRegs[24];
  if (reg & 0x8000)
  {
    fn_801CD68C_VIRegs[24] = reg & (~0x8000);
    interrupts |= 1;
  }
  reg = fn_801CD68C_VIRegs[26];
  if (reg & 0x8000)
  {
    fn_801CD68C_VIRegs[26] = reg & (~0x8000);
    interrupts |= 2;
  }
  reg = fn_801CD68C_VIRegs[28];
  if (reg & 0x8000)
  {
    fn_801CD68C_VIRegs[28] = reg & (~0x8000);
    interrupts |= 4;
  }
  reg = fn_801CD68C_VIRegs[30];
  if (reg & 0x8000)
  {
    fn_801CD68C_VIRegs[30] = reg & (~0x8000);
    interrupts |= 8;
  }
  if ((interrupts & 4) || (interrupts & 8))
  {
    func_801BF648(context);
    return;
  }
  ++lbl_80338434;
  func_801BF810(&temporary);
  func_801BF648(&temporary);
  if (lbl_80338444)
  {
    lbl_80338444(lbl_80338434);
  }
  if (lbl_80338438)
  {
    int applied;
    if (!((lbl_80338460 == 1) && (fn_801CEF1C() == 0)))
    {
      while (lbl_80338468 != 0)
      {

        int count;
        int shift;
        volatile unsigned short *indexedShadow;
        volatile unsigned short *shadow;
        shift = (unsigned long long)(count = fn_801CD68C_count(lbl_80338468));
        shift = 63 - shift;
        indexedShadow = (volatile unsigned short *) (((char *) base) + (count * 2));
        shadow = indexedShadow;
        fn_801CD68C_VIRegs[count] = shadow[60];
        lbl_80338468 &= ~fn_801B3174(interrupts = 1U, shift);

      }

      lbl_80338460 = 0;
      lbl_80338470 = *((unsigned long *) (((unsigned char *) base) + 0x144));
      lbl_80338474 = *((unsigned long *) (((unsigned char *) base) + 0x118));
      lbl_8033847C = lbl_80338478;
      applied = 1;
    }
    else
    {
      applied = 0;
    }
    if (applied)
    {
      lbl_80338438 = 0;
      fn_801C8288();
    }
  }
  if (lbl_80338448)
  {
    func_801BF810(&temporary);
    lbl_80338448(lbl_80338434);
  }
  fn_801C3E10(lbl_8033843C);
  func_801BF810(&temporary);
  func_801BF648(context);
}


extern volatile int lbl_80338388;
extern sdk_fn_801CC2EC_DVDCommandBlock lbl_80318B60;

/* DVDGetDriveStatus; command-status logic expanded to retain the unit's
 * existing command-block type and the original nested interrupt lock. */
signed long fn_801CB9F4(void)
{
    int enabled;
    signed long state;

    enabled = fn_801C0D3C();
    if (lbl_80338390) {
        state = -1;
    } else if (lbl_80338388) {
        state = 8;
    } else if (lbl_80338378 == 0) {
        state = 0;
    } else if (lbl_80338378 == &lbl_80318B60) {
        state = 0;
    } else {
        sdk_fn_801CC2EC_DVDCommandBlock *block = lbl_80338378;
        int innerEnabled = fn_801C0D3C();
        state = block->state;
        if (state == 3) {
            state = 1;
        }
        fn_801C0D64(innerEnabled);
    }
    fn_801C0D64(enabled);
    return state;
}

/* SIRegisterPollingHandler; adapted from the preserved MKDD SIBios.c. */
typedef void (*fn_801C71E8_Handler)(short interrupt, void *context);
extern fn_801C71E8_Handler lbl_80317AC0[4];


int fn_801C71E8(fn_801C71E8_Handler handler)
{
    int enabled;
    int i;

    enabled = fn_801C0D3C();
    for (i = 0; i < 4; ++i) {
        if (lbl_80317AC0[i] == handler) {
            fn_801C0D64(enabled);
            return 1;
        }
    }
    for (i = 0; i < 4; ++i) {
        if (lbl_80317AC0[i] == 0) {
            lbl_80317AC0[i] = handler;
            fn_801C7150(1);
            fn_801C0D64(enabled);
            return 1;
        }
    }
    fn_801C0D64(enabled);
    return 0;
}









extern void fn_801C7A14(struct OSAlarm *alarm, struct OSContext *context);

extern int fn_801C745C(signed long chan, void *output, unsigned long outputBytes,
                       void *input, unsigned long inputBytes,
                       void (*callback)(signed long, unsigned long, void *));

int fn_801C7AA0(signed long chan, void *output, unsigned long outputBytes,
                void *input, unsigned long inputBytes,
                void (*callback)(signed long, unsigned long, void *),
                signed long long delay)
{
    int enabled;
    unsigned long base = (unsigned long)lbl_80317920;
    fn_801C73A8_SIPacket *packet = &((fn_801C73A8_SIPacket *)base)[chan];
    signed long long now;
    signed long long fire;

    enabled = fn_801C0D3C();
    if (packet->chan != -1 || lbl_8024DB04.chan == chan) {
        fn_801C0D64(enabled);
        return 0;
    }
    now = fn_801C3FE0();
    if (delay == 0) {
        fire = now;
    } else {
        fire = delay + ((signed long long *)(base + 0x140))[chan];
    }
    if (now < fire) {
        delay = fire - now;
        /* Keep the channel offset grouped before the alarm-array offset. */
        func_801BE4C4((struct OSAlarm *)((0, (unsigned char *)base + chan * 40) + 0x80),
                     delay, fn_801C7A14);
    } else if (fn_801C745C(chan, output, outputBytes, input, inputBytes, callback)) {
        fn_801C0D64(enabled);
        return 1;
    }
    packet->chan = chan;
    packet->output = output;
    packet->outputBytes = outputBytes;
    packet->input = input;
    packet->inputBytes = inputBytes;
    packet->callback = callback;
    packet->fire = fire;
    fn_801C0D64(enabled);
    return 1;
}

/* SI cached type query and asynchronous refresh. */
extern signed long long lbl_80317A40[4];
extern unsigned long lbl_8033833C;

extern void fn_801C7C0C(signed long chan, unsigned long error, void *context);
extern int fn_801C7AA0(signed long chan, void *output, unsigned long outputBytes,
                      void *input, unsigned long inputBytes,
                      void (*callback)(signed long chan, unsigned long error, void *context),
                      signed long long time);

unsigned long fn_801C7EA4(signed long chan)
{
    int enabled;
    unsigned long type;
    signed long long diff;

    enabled = fn_801C0D3C();
    type = lbl_8024DB18[chan];
    diff = fn_801C3FE0() - lbl_80317A40[chan];
    if (lbl_8024DB04.poll & (0x80 >> chan)) {
        if (type != 8) {
            lbl_80317A40[chan] = fn_801C3FE0();
            fn_801C0D64(enabled);
            return type;
        }
        type = lbl_8024DB18[chan] = 0x80;
    } else if (diff <= (signed long long)(50 * ((*(volatile unsigned long *)0x800000f8 / 4) / 1000)) && type != 8) {
        fn_801C0D64(enabled);
        return type;
    } else if (diff <= (signed long long)(75 * ((*(volatile unsigned long *)0x800000f8 / 4) / 1000))) {
        lbl_8024DB18[chan] = 0x80;
    } else {
        type = lbl_8024DB18[chan] = 0x80;
    }
    lbl_80317A40[chan] = fn_801C3FE0();
    fn_801C7AA0(chan, &lbl_8033833C, 1, &lbl_8024DB18[chan], 3,
                 fn_801C7C0C, (65 * ((*(volatile unsigned long *)0x800000f8 / 4) / 125000)) / 8);
    fn_801C0D64(enabled);
    return type;
}

typedef struct fn_801C8DA8_Quaternion {
    float x, y, z, w;
} fn_801C8DA8_Quaternion;

typedef struct fn_801C8DA8_IndexCycle {
    int index[3];
} fn_801C8DA8_IndexCycle;

extern const fn_801C8DA8_IndexCycle lbl_8020E328; /* { 1, 2, 0 } */

extern const float lbl_80339684; /* 0.0f */

extern const double lbl_80339688; /* 0.5 */

extern const double lbl_80339690; /* 3.0 */

extern const float lbl_80339698; /* 1.0f */

extern const float lbl_8033969C; /* 0.5f */

extern double __frsqrte(double);

/* Rotation matrix to quaternion; original index cycle and sqrt rounding. */
void fn_801C8DA8(fn_801C8DA8_Quaternion *q, const float m[3][4])
{
    fn_801C8DA8_IndexCycle next = lbl_8020E328;
    float trace;
    float s;
    float v[3];
    int i, j, k;

    trace = m[0][0] + m[1][1] + m[2][2];
    {
        /* Keep the trace comparison zero local to this decision. */
        const float zero = lbl_80339684;
        if (trace > zero) {
            {
                volatile float y;
                if ((s = lbl_80339698 + trace) > zero) {
                    double guess = __frsqrte((double)s);
                    guess = lbl_80339688 * guess * (lbl_80339690 - guess * guess * s);
                    guess = lbl_80339688 * guess * (lbl_80339690 - guess * guess * s);
                    guess = lbl_80339688 * guess * (lbl_80339690 - guess * guess * s);
                    y = (float)(s * guess);
                    s = y;
                }
            }
            q->w = lbl_8033969C * s;
            s = lbl_8033969C / s;
            q->x = (m[2][1] - m[1][2]) * s;
            q->y = (m[0][2] - m[2][0]) * s;
            q->z = (m[1][0] - m[0][1]) * s;
        } else {
            i = 0;
            if (m[1][1] > m[0][0]) i = 1;
            if (m[2][2] > m[i][i]) i = 2;
            j = next.index[i];
            k = next.index[j];
            s = lbl_80339698 + (m[i][i] - (m[j][j] + m[k][k]));
            {
                volatile float y;
                /* Preserve the original reload before the second root. */
                if (s > *(const volatile float *)&lbl_80339684) {
                    double guess = __frsqrte((double)s);
                    guess = lbl_80339688 * guess * (lbl_80339690 - guess * guess * s);
                    guess = lbl_80339688 * guess * (lbl_80339690 - guess * guess * s);
                    guess = lbl_80339688 * guess * (lbl_80339690 - guess * guess * s);
                    y = (float)(s * guess);
                    s = y;
                }
            }
            v[i] = lbl_8033969C * s;
            if (lbl_80339684 != s) s = lbl_8033969C / s;
            q->w = (m[k][j] - m[j][k]) * s;
            v[j] = (m[i][j] + m[j][i]) * s;
            v[k] = (m[i][k] + m[k][i]) * s;
            q->x = v[0];
            q->y = v[1];
            q->z = v[2];
        }
    }
}

extern float func_801B5478(float x);

extern float func_801B5D1C(float x);





extern const float lbl_803396A4;

void fn_801C9000(float *p, float *q, float *out, float t)
{
    float dot, theta, sinTheta, weightP, weightQ;
    dot = p[0] * q[0] + p[1] * q[1] + p[2] * q[2] + p[3] * q[3];
    /* Keep the sign load independent of the later interpolation loads. */
    weightQ = *(const volatile float *)&lbl_80339698;
    if (dot < lbl_80339684) {
        dot = -dot;
        weightQ = -weightQ;
    }
    if (dot <= lbl_803396A4) {
        theta = func_801B5478(dot);
        sinTheta = func_801B5D1C(theta);
        {
            const float angle0 = lbl_80339698 - t;
            weightP = func_801B5D1C(angle0 * theta) / sinTheta;
        }
        weightQ *= func_801B5D1C(t * theta) / sinTheta;
    } else {
        weightP = lbl_80339698 - t;
        weightQ *= t;
    }
    out[0] = weightP * p[0] + weightQ * q[0];
    out[1] = weightP * p[1] + weightQ * q[1];
    out[2] = weightP * p[2] + weightQ * q[2];
    out[3] = weightP * p[3] + weightQ * q[3];
}

/* entryToPath and myStrncpy; adapted from preserved MKDD dvdfs.c (CC0). */
extern char *lbl_80338360;

extern inline unsigned long fn_801C964C_copy(char *dest, char *src, unsigned long maxlen)
{
    unsigned long i = maxlen;
    while ((i > 0) && (*src != 0)) {
        *dest++ = *src++;
        i--;
    }
    return maxlen - i;
};

unsigned long fn_801C964C(unsigned long entry, char *path, unsigned long maxlen)
{
    char *name;
    unsigned long loc;

    if (entry == 0) {
        return 0;
    }
    name = lbl_80338360 + (lbl_8033835C[entry].isDirAndStringOff & ~0xff000000);
    loc = fn_801C964C(lbl_8033835C[entry].parentOrPosition, path, maxlen);
    if (loc == maxlen) {
        return loc;
    }
    *(path + loc++) = '/';
    loc += fn_801C964C_copy(path + loc, name, maxlen - loc);
    return loc;
}

/* MKDD dvdfs.c callback adapter; original caller is DVDReadAsyncPrio-shaped. */
typedef struct sdk_fn_801C9930_DVDFileInfo sdk_fn_801C9930_DVDFileInfo;
typedef void (*sdk_fn_801C9930_DVDCallback)(sdk_fn_801CC2EC_s32 result,
                                         sdk_fn_801C9930_DVDFileInfo *fileInfo);
struct sdk_fn_801C9930_DVDFileInfo
{
    sdk_fn_801CC2EC_DVDCommandBlock cb;
    sdk_fn_801CC2EC_u32 startAddr;
    sdk_fn_801CC2EC_u32 length;
    sdk_fn_801C9930_DVDCallback callback;
};

void fn_801C9930(sdk_fn_801CC2EC_s32 result, sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    sdk_fn_801C9930_DVDFileInfo *fileInfo;

    fileInfo = (sdk_fn_801C9930_DVDFileInfo *)block;
    if (fileInfo->callback)
    {
        (fileInfo->callback)(result, fileInfo);
    }
}

void *fn_801C9960(void)
{
    extern DVDBootInfo *lbl_80338358;

    return lbl_80338358->fstStart;
}

/* DVD completion callback after the filesystem read. */



extern void fn_801C91C0(void);


extern void fn_801C9C3C(void);

void fn_801C9AD0(unsigned long intType)
{
    sdk_fn_801CC2EC_DVDCommandBlock *finished;

    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801C9C08();
    } else if (intType & 1) {
        lbl_803383AC = 0;
        fn_801C91C0();
        finished = lbl_80338378;
        lbl_80338378 = &lbl_80318B60;
        finished->state = 0;
        if (finished->callback != 0) {
            finished->callback(0, finished);
        }
        fn_801CA9D0();
    } else {
        fn_801C9C3C();
    }
}







/* SDK stateTimeout: record the timeout, reset, then enter fatal-error handling. */
void fn_801C9C08(void)
{
    fn_801CC468(0x01234568);
    fn_801CB964();
    fn_801C9B5C(0);
}









extern inline int fn_801CA0D4_CheckCancel(unsigned long resume)
{
    sdk_fn_801CC2EC_DVDCommandBlock *finished;

    if (*(volatile unsigned long *)&lbl_80338398) {
        lbl_803383A0 = resume;
        *(volatile unsigned long *)&lbl_80338398 = 0;
        finished = lbl_80338378;
        lbl_80338378 = &lbl_80318B60;
        finished->state = 10;
        if (finished->callback)
            finished->callback(-3, finished);
        if (lbl_8033839C)
            lbl_8033839C(0, finished);
        fn_801CA9D0();
        return 1;
    }
    return 0;
};

void fn_801CA0D4(unsigned long intType)
{
    if (intType == 0x10) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234568);
        fn_801CB964();
        fn_801C9B5C(0);
        return;
    }
    if (intType & 2) {
        lbl_80338378->state = -1;
        fn_801CC468(0x01234567);
        fn_801CD1EC(fn_801C9B5C);
        return;
    }
    *(volatile int *)&lbl_803383AC = 0;
    if ((*(volatile unsigned long *)&lbl_80338394 == 4) ||
        (*(volatile unsigned long *)&lbl_80338394 == 5) ||
        (*(volatile unsigned long *)&lbl_80338394 == 13) ||
        (*(volatile unsigned long *)&lbl_80338394 == 15)) {
        lbl_803383B0 = 1;
    }
    if (!fn_801CA0D4_CheckCancel(2)) {
        lbl_80338378->state = 11;
        fn_801CA8C4();
    }
}


extern void fn_801CA618(unsigned long intType);
extern int fn_801CD4C4(int enable, unsigned long size,
                     void (*callback)(unsigned long intType));

void fn_801CA30C(sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    fn_801CD4C4(lbl_8033837C->streaming, 10, fn_801CA618);
}

extern int fn_801CC294(void);







extern unsigned long lbl_803383A4;

extern int fn_801CD11C(void (*callback)(unsigned long intType));

extern void fn_801CA8EC(unsigned long intType);

/* DVD ready state: dequeue and resume recovery or dispatch the next command. */
void fn_801CA9D0(void)
{
    sdk_fn_801CC2EC_DVDCommandBlock *block;
    unsigned long base = (unsigned long)lbl_80318B20;

    if (!fn_801CC294()) {
        lbl_80338378 = 0;
        return;
    }
    if (lbl_80338384) {
        lbl_80338388 = 1;
        lbl_80338378 = 0;
        return;
    }
    lbl_80338378 = fn_801CC1F4();
    if (lbl_80338390) {
        lbl_80338378->state = -1;
        block = lbl_80338378;
        lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
        if (block->callback)
            block->callback(-1, block);
        fn_801CA9D0();
        return;
    }
    block = lbl_80338378;
    *(volatile unsigned long *)&lbl_80338394 = block->command;
    if (lbl_803383A0) {
        switch (lbl_803383A0) {
        case 2:
            block->state = 11;
            fn_801CD11C(fn_801CA8EC);
            break;
        case 3:
            block->state = 4;
            fn_801CD11C(fn_801CA8EC);
            break;
        case 4:
            block->state = 5;
            fn_801CD11C(fn_801CA8EC);
            break;
        case 1:
        case 6:
        case 7:
            block->state = 3;
            switch (lbl_80338394) {
            case 4:
            case 5:
            case 13:
            case 15:
                fn_801CC154();
                block = lbl_80338378;
                lbl_80338378 = (sdk_fn_801CC2EC_DVDCommandBlock *)(base + 0x40);
                if (block->callback)
                    block->callback(-4, block);
                fn_801CA9D0();
                break;
            default:
                fn_801CB964();
                OSCreateAlarm((struct OSAlarm *)(base + 0x70));
                func_801BE4C4((struct OSAlarm *)(base + 0x70),
                             1150 * ((*(unsigned long *)0x800000f8 / 4) / 1000),
                             (void (*)(struct OSAlarm *, struct OSContext *))fn_801CA714);
                break;
            }
            break;
        case 5:
            block->state = -1;
            fn_801CC468(lbl_803383A4);
            fn_801CD1EC(fn_801C9B5C);
            break;
        }
        lbl_803383A0 = 0;
    } else {
        block->state = 1;
        fn_801CAC00(lbl_80338378);
    }
}

extern void (*lbl_803383D0)(void);

/* __DVDPrintFatalMessage: invoke the optional fatal-message callback. */
void fn_801CC5DC(void)
{
    if (lbl_803383D0 != 0) {
        lbl_803383D0();
    }
}




/* SeekTwiceBeforeRead: queue a seek followed by the original read request. */
void fn_801CCD70(void *addr, unsigned long length, unsigned long offset,
                 void (*callback)(unsigned long intType))
{
    int *queue = lbl_80318C48.words;
    unsigned long seek;

    if ((offset & ~0x7fffUL) == 0)
        seek = 0;
    else
        seek = (offset & ~0x7fffUL) + lbl_80338410;

    queue[0] = 2;
    queue[3] = seek;
    queue[4] = (int)callback;
    queue[5] = 1;
    queue[6] = (int)addr;
    queue[7] = length;
    queue[8] = offset;
    queue[9] = (int)callback;
    queue[10] = -1;
    lbl_8033842C = 0;
    fn_801CD088(seek, callback);
}


extern volatile int lbl_80338404;



/* DVDLowWaitCoverClose; callback ABI agrees with fn_801CA8C4. */
int fn_801CD11C(void (*callback)(unsigned long intType))
{
    lbl_803383F0 = callback;
    lbl_80338404 = 1;
    *(volatile int *)&lbl_803383E8 = 0;
    fn_801CD630_DIRegs[1] = 2;
    return 1;
}

/* DVD low-level stop-motor command and timeout setup. */



extern volatile unsigned long fn_801CD1EC_DIRegs[10] : 0xCC006000;
extern unsigned long fn_801CD1EC_BusClock : 0x800000F8;

extern void func_801BE4C4(OSAlarm *alarm, signed long long tick,
                         void (*handler)(OSAlarm *, OSContext *));

int fn_801CD1EC(void (*callback)(unsigned long intType))
{
    unsigned long timeout;

    lbl_803383F0 = callback;
    lbl_803383E8 = 0;
    fn_801CD1EC_DIRegs[2] = 0xE3000000;
    fn_801CD1EC_DIRegs[7] = 1;
    timeout = 10 * (fn_801CD1EC_BusClock / 4);
    OSCreateAlarm(&lbl_80318CB0.timeoutAlarm);
    func_801BE4C4(&lbl_80318CB0.timeoutAlarm, timeout, fn_801CCBF0);
    return 1;
}

typedef unsigned long SISetXY_u32;
typedef struct SISetXY_Control {
    signed long chan;
    SISetXY_u32 poll;
    SISetXY_u32 inputBytes;
    void *input;
    void (*callback)(signed long chan, SISetXY_u32 sr, void *context);
} SISetXY_Control;
extern volatile SISetXY_u32 SISetXY_Regs[64] : 0xCC006400;
SISetXY_u32 fn_801C7708(SISetXY_u32 x, SISetXY_u32 y)
{
    SISetXY_u32 poll;
    int enabled;

    poll = x << 16;
    poll |= y << 8;

    enabled = fn_801C0D3C();
    lbl_8024DB04.poll &= ~(0x03ff0000 | 0x0000ff00);
    lbl_8024DB04.poll |= poll;
    poll = lbl_8024DB04.poll;
    SISetXY_Regs[12] = poll;
    fn_801C0D64(enabled);
    return poll;
}


typedef struct {
    signed long chan;
    unsigned long poll;
    unsigned long inputBytes;
    void *input;
    void (*callback)(signed long chan, unsigned long type, void *context);
} fn_801C7810_SIControl;
extern volatile unsigned long fn_801C7810_SIRegs[64] : 0xCC006400;
unsigned long fn_801C7810(unsigned long poll)
{
    int enabled;

    if (poll == 0) {
        return lbl_8024DB04.poll;
    }

    enabled = fn_801C0D3C();
    poll >>= 24;
    poll &= 0xf0;
    poll = lbl_8024DB04.poll & ~poll;
    fn_801C7810_SIRegs[12] = poll;
    lbl_8024DB04.poll = poll;
    fn_801C0D64(enabled);
    return poll;
}



/* defaultOptionalCommandChecker uses DVDLowCallback(u32), per SDK dvd.c and dvdlow.h. */
void fn_801C996C(sdk_fn_801CC2EC_DVDCommandBlock *block,
                 void (*callback)(unsigned long intType)) {
}


extern void fn_801CA374(unsigned long intType);
void fn_801CA340(sdk_fn_801CC2EC_DVDCommandBlock *block)
{
    fn_801CD4C4(lbl_8033837C->streaming, 10, fn_801CA374);
}



void fn_801CC154(void)
{
    unsigned long i;

    for (i = 0; i < 4; i++)
    {
        sdk_fn_801CC2EC_DVDCommandBlock *q;

        q = (sdk_fn_801CC2EC_DVDCommandBlock *)&lbl_80318BB8[i];
        q->next = q;
        q->prev = q;
    }
}

