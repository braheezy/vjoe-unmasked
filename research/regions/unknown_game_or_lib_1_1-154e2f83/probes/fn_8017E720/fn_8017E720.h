typedef unsigned int u32;
typedef struct EventRecord {
    char p0[0x90]; unsigned char state, phase;
    char p92[0x198-0x92]; u32 handle;
} EventRecord;
typedef struct GameContext {
    char p0[0x158]; unsigned char next_a, next_b;
    char p15a[0xc97-0x15a]; unsigned char pending;
} GameContext;
extern GameContext *lbl_803381B0;
extern void fn_8018A344(int, int);
extern u32 fn_800E28FC(u32, int, int, int, int);
extern int fn_800E2A20(u32);
extern void fn_8018A744(EventRecord *, int);
