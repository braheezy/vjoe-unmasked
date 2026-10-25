typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Event {
    u8 pad00[0x8c];
    u32 flags;
    u8 pad90[0x170];
    u32 selector;
    u32 pad204;
} Event;
typedef struct Context {
    u8 pad00[0x20];
    Event *events;
    u8 pad24[0x30];
    u32 count;
    u8 pad58[0xa18];
    u32 flags;
} Context;
extern Context *lbl_803381B0;
extern void (*lbl_802495CC[])(Event *);
