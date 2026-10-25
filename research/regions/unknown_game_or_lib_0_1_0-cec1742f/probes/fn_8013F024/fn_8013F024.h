#pragma once
typedef unsigned int u32;
typedef struct Lookup { unsigned char pad[0x8c]; u32 flags; } Lookup;
typedef struct Event { unsigned char pad[0xa0]; short toggle; unsigned char pad2[6]; float timer; } Event;
extern Lookup *fn_8011C894(int);
