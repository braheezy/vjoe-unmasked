typedef unsigned int u32;
typedef float Mtx[3][4];
typedef struct { float x, y, z; } Vec;
typedef struct Joint Joint;
struct Joint { Mtx world; Mtx local; Vec position; unsigned char pad0[0x84-0x6c]; Joint *next; unsigned char pad1[0xA0-0x88]; Vec world_position; unsigned char pad2[0xC4-0xAC]; u32 flags; Joint *parent; };
extern void fn_801C83C4(const Mtx, const Mtx, Mtx);
