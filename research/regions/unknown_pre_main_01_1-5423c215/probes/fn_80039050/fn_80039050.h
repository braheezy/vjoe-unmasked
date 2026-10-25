typedef struct Actor {
    unsigned char pad0[0x64]; float y;
    unsigned char pad68[0x2A]; unsigned char stage;
    unsigned char pad93[0x71D]; float phase;
    unsigned char pad7b4[0x224]; float reset_timer;
    unsigned char pad9dc[0x10]; float timescale;
} Actor;
typedef struct Context { unsigned char pad[0x52484]; float frame; } Context;
extern Context *lbl_803381B0;
extern float func_801B5D1C(float);
extern void (*lbl_80216960[])(Actor *);
