typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8 *lbl_803381B0;
typedef struct OMRecord { u8 pad0[0x8c]; u32 flags; u8 pad90[4]; u8 id; u8 rest[0xa88-0x95]; } OMRecord;
typedef struct OMContext {u8 pad0[8]; OMRecord *pool; u8 padc[0x30]; u32 count;} OMContext;
extern OMContext *context_alias;
