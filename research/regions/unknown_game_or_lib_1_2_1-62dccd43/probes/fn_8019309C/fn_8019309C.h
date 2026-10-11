typedef unsigned int u32;
typedef struct EventActor { char p0[0x90]; unsigned char state; } EventActor;
typedef struct GameContext {
 char p0[0x100]; u32 flags100;
 char p104[0xA8C-0x104]; u32 flagsA8C;
 char pA90[0xAB0-0xA90]; u32 flagsAB0;
} GameContext;
extern GameContext *lbl_803381B0;
extern void fn_8019CF9C(EventActor *);
extern void (*lbl_8024A520[])(EventActor *);
