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
extern u8* lbl_803381B0;
typedef struct Cue {u16 duration; u8 unused; u8 code;} Cue;
typedef struct CueState {int flags; Cue* cursor; int countdown;} CueState;
extern int fn_800D8224(void*);
extern unsigned char lbl_802230B8[][28][2];
