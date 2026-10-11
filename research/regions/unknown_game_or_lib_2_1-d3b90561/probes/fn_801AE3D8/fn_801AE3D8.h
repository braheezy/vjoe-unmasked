typedef struct ScreenState {
    char pad[0x108];
    short timer;
    char pad10a[0x148-0x10A];
    float phase0, phase1, phase2, phase3, offset0, offset1;
} ScreenState;
typedef struct GameContext {
    char pad[0x1ABC];
    float camera0;
    char pad1ac0[0x1AD4-0x1AC0];
    float camera1;
} GameContext;
extern ScreenState *lbl_80338248;
extern GameContext *lbl_803381B0;
