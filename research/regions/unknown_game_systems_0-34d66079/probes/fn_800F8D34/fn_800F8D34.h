typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8 *lbl_803381B0;
extern int fn_801CFE10(void);
extern void fn_801D03D4(int);
extern int fn_801CFC0C(u32);
extern u32 lbl_80338220,lbl_80338224,lbl_80338228;
