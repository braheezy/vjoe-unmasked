typedef struct Actor {
    unsigned char pad[0x7d2];
    unsigned char alternating;
    unsigned char spare[2];
    unsigned char active;
} Actor;
extern int fn_800A1BEC(int);
extern void fn_800FE8C0(Actor *, int, int);
