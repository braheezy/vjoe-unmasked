typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define S(p,o) (*(s16*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
typedef struct LifecycleContext {
 u8 pad0[0x580]; u32 current0,current1;
 u8 pad588[0xc]; u32 saved0,saved1;
 u8 pad59c[0x9cc-0x59c]; u32 invalid0;
 u8 pad9d0[4]; u32 invalid1;
} LifecycleContext;
extern LifecycleContext* lbl_803381B0;
extern void* memset_like(void*,int,u32);
extern void fn_8011A244(void);
