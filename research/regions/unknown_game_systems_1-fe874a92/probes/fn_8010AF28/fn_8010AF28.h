typedef unsigned char u8; typedef unsigned int u32;
typedef struct { u8 p0[0x90]; u32 state; u8 p94[0x10e4-0x94]; u8 mode; u8 p10e5[0x1108-0x10e5]; float timer; } Player;
typedef struct { u8 p0[0xf4]; u32 unlocks; u8 pf8[6]; short count; u8 p100[0xa70-0x100]; u32 flags_a70; u8 pa74[0xaa4-0xa74]; u32 flags_aa4; u8 paa8[0x52484-0xaa8]; float step; } Context;
extern Context *lbl_803381B0; extern u32 lbl_8026E954[]; extern void fn_800FE8C0(Player *,int,int);
