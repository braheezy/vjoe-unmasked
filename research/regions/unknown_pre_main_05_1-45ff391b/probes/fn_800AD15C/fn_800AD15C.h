typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define H(p,o) (*(s16*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8* lbl_803381B0;
extern void fn_800FE8C0(void*,int,int);
typedef struct ActorA8Partial {
 u8 pad0[0x70]; float heading; u8 pad74[0x18]; u32 flags;
 u8 major; u8 pad91[4]; u8 subtype; u8 pad96[0xfe]; float heading_copy;
} ActorA8Partial;
