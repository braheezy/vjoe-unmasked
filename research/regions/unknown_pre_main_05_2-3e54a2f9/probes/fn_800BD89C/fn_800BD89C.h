typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define S(p,o) (*(s16*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define I(p,o) (*(int*)((u8*)(p)+(o)))
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8* lbl_803381B0;
extern void fn_800FE8C0(void*,int,int);
extern void (*lbl_8021F20C[])(void*);
extern void fn_800054D8(void);
extern void fn_8019C5C0(void*);
extern void fn_8019CBF4(void*);
extern void fn_800A402C(void*);
typedef struct ChildActor { u8 pad[0x1060]; void* links[132]; } ChildActor;
