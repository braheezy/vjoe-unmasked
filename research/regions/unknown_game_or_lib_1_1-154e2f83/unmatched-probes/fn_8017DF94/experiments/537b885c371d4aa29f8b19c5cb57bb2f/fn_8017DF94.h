typedef unsigned int u32;
typedef struct EventRecord { char pad[0xb0]; float timer; } EventRecord;
typedef struct GameContext { char pad[0x52484]; float delta; } GameContext;
typedef struct Actor { char pad[0x18c]; float z; } Actor;
typedef struct ZLanes { float z[3]; } ZLanes;
extern GameContext *lbl_803381B0;
extern Actor lbl_802C6280;
extern const ZLanes lbl_8020C394;
extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, u32, int, int);
