typedef struct Actor {
    unsigned char pad[0x9B6]; unsigned short flags;
    unsigned char pad9b8[0x1C]; float gauge;
} Actor;
extern void fn_80032268(Actor *);
