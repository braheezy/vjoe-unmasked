#pragma once
typedef unsigned int u32;
typedef struct { unsigned char pad0[0x91]; unsigned char phase; } Event;
typedef struct { unsigned char pad0[0x120]; u32 flags; } Game;
extern Game *lbl_803381B0;
extern unsigned char lbl_80242B6C[],lbl_80242AAC[],lbl_80243350[],lbl_80243290[];
extern void fn_80158B80(Event *event);
extern void fn_8018D1FC(Event *event, int count, const void *conditions, const void *groups, int option);
