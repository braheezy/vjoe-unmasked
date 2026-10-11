typedef unsigned int u32;
typedef struct StageActor { char p0[0x92]; unsigned char substate; char p93[0x158-0x93]; void *effect; } StageActor;
typedef struct GameContext {
 char p0[0x158]; unsigned char next_a, next_b;
 char p15A[0xA74-0x15A]; u32 flagsA74;
 char pA78[8]; u32 flagsA80;
 char pA84[0xC97-0xA84]; unsigned char pending;
} GameContext;
extern GameContext *lbl_803381B0;
extern void fn_8018A744(StageActor *, int);
extern void fn_8018A344(int, int);
extern void fn_8019CAC0(void *);
extern int fn_80114120(void);
extern void fn_8019CF9C(StageActor *);
