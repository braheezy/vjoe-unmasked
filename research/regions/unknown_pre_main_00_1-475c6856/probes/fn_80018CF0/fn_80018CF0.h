typedef struct ActorFlags {
    unsigned char pad0[0x94];
    unsigned char type;
    unsigned char pad1[0x17c - 0x95];
    unsigned int flags;
} ActorFlags;
extern void fn_8005D564(ActorFlags *actor);
