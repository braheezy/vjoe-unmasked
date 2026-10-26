typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8 *lbl_803381B0;
extern u32 lbl_8026E958[];
extern void fn_800FE634(void*,int);
extern void fn_800FF638(void*,int);
extern int fn_800FFF8C(void*);
extern void fn_80100D68(void*);
