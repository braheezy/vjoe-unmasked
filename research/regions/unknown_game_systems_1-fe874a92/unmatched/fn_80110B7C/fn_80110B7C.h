typedef unsigned char u8; typedef unsigned short u16;
typedef struct { u8 p[0x38]; u16 flags; } NodeState;
typedef struct { u8 p[0x114]; NodeState state; } Node;
typedef struct { u8 p[0xd8]; Node *first[32]; Node *second[16]; } Event;
