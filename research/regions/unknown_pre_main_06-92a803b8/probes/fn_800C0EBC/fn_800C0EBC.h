typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8* lbl_803381B0;
extern void (*lbl_8021F4E0[])(void*);
extern u8 lbl_8021F508[],lbl_8021F540[];
extern void fn_800A28EC(void*,int);
extern void fn_800A402C(void*);
extern void fn_800DD9A0(void*,void*);
extern void fn_800DD4C4(void*);
