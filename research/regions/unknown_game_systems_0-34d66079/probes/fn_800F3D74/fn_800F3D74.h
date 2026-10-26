typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8 *lbl_803381B0;

struct Object;
typedef struct Object {
 unsigned char pad0[0x78]; float scaleX,scaleY,scaleZ; unsigned char pad84[8]; unsigned int flags;
 unsigned char state[4]; unsigned char kind,variant;
 unsigned char pad96[0x274-0x96]; unsigned int parameter;
 unsigned char pad278[0x808-0x278]; struct Object *children[3];
} Object;
