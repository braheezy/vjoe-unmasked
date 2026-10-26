#pragma once
typedef unsigned char u8;
typedef signed short s16;
typedef struct Actor { u8 pad[0x104]; float channel104; } Actor;
typedef struct Event { u8 pad0[0x9E]; s16 timer; u8 pad1[0xCC-0xA0]; u8 resource_phase; u8 actor_phase; } Event;
extern Actor lbl_802C6280;
extern void fn_800F93A4(Actor *, int, int, unsigned int, int);
