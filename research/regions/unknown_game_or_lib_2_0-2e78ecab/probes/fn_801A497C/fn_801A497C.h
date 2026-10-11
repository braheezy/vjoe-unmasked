typedef struct { float x, y, z; } Vec;
typedef struct Actor Actor;
struct Actor { unsigned char pad0[0x60]; Vec position; unsigned char pad1[0x250-0x6C]; Actor *linked; float (*matrix)[4]; };
extern void fn_801C8A50(float (*)[4], const Vec *, Vec *);
extern int fn_800D31B8(const Vec *, int);
