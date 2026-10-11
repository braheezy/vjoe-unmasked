typedef struct ActionActor {
    unsigned char pad[0x7d0];
    unsigned char active;
    unsigned char spare1;
    unsigned char spare2;
    unsigned char reset;
    unsigned char sequence5;
    unsigned char sequence67;
} ActionActor;
extern void fn_800FE8C0(ActionActor *, int, int);
extern void fn_800FE8D8(ActionActor *, int, int, int, int);
