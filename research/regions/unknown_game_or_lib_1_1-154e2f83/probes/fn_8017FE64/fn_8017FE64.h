typedef unsigned int u32;
typedef struct Actor Actor;
typedef struct EventRecord {
 char p0[0x90]; unsigned char state, phase, subphase;
 char p93[0xa4-0x93]; float timer;
 char pa8[0xd8-0xa8]; Actor *actor;
} EventRecord;
typedef struct GameContext {
 char p0[0xa78]; u32 flagsA78;
 char pa7c[0xaa4-0xa7c]; u32 flagsAA4;
 char paa8[0x1ba8-0xaa8]; float camera1ba8, camera1bac;
 char p1bb0[4]; float camera1bb4;
 char p1bb8[8]; float camera1bc0;
 char p1bc4[4]; float camera1bc8;
 char p1bcc[0x52484-0x1bcc]; float delta;
} GameContext;
extern GameContext *lbl_803381B0;
extern void fn_800050EC(int,int,int);
extern void fn_800E348C(Actor *,int,int,int,int);
extern void fn_80129D10(int,int);
extern void fn_80003568(void);
extern void fn_800FE8C0(EventRecord *,int,int);
