typedef unsigned int u32;
typedef struct GameContext {
    char pad[0xA9C];
    u32 active[1];
    u32 previous[1];
} GameContext;
typedef struct ScreenState {
    char pad[0xE2];
    short e2, e4, e6, e8;
} ScreenState;
extern GameContext *lbl_803381B0;
extern ScreenState *lbl_80338248;
extern u32 fn_8019D630(void);
