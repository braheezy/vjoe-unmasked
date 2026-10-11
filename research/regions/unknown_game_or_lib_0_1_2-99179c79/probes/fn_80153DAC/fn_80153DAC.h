#pragma once
typedef unsigned int u32;
typedef struct { unsigned char pad[0x18c]; float z; } Actor;
typedef struct { unsigned char pad[0xa70]; u32 flags; } Game;
extern Actor lbl_802C6280;
extern Game *lbl_803381B0;
extern Actor *fn_800F4A14(int id, int variant);
