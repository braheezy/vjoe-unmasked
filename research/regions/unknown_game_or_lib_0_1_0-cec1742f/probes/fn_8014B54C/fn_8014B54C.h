#pragma once
typedef unsigned int u32;
typedef struct Node { u32 flags; } Node;
typedef struct Actor { unsigned char pad[0x304]; Node *node; } Actor;
typedef struct Event { unsigned char pad[0x91]; unsigned char phase; unsigned char pad2[0xe0-0x92]; Actor *actor0; Actor *actor1; } Event;
typedef struct Context { unsigned char pad[0xa90]; u32 flags; } Context;
extern Context *lbl_803381B0;
extern void fn_8014B8EC(Actor*);
extern void fn_8018A744(Event*,int);
extern void fn_8019CF9C(Event*);
