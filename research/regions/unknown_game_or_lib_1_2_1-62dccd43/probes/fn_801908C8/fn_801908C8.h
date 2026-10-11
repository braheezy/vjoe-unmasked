typedef unsigned int u32;
typedef struct GameActor {
 char p0[0x790]; u32 flags790;
 char p794[0xA14-0x794]; u32 flagsA14;
 char pA18[0x1060-0xA18]; void *entries[3];
} GameActor;
typedef struct SequenceRecord {
 char p0[0x92]; unsigned char substate;
 char p93[0xA2-0x93]; short marker; float timer;
 char pA8[0xD8-0xA8]; GameActor *linked;
} SequenceRecord;
typedef struct GameContext { char p0[0x52440]; unsigned short sequence; } GameContext;
extern GameContext *lbl_803381B0;
extern void fn_8012A1C0(int);
extern int fn_8012A200(int);
extern void fn_8012A0E4(int, int);
extern void fn_800970B0(GameActor *);
extern void fn_800F6B54(void *, int);
