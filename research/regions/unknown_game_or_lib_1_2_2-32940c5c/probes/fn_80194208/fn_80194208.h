typedef struct Vec { float x,y,z; } Vec;
typedef float Mtx[3][4];
typedef struct Actor { char pad[0x184]; Vec displacement; } Actor;
extern void fn_800F89C4(Mtx matrix, Vec *angles);
extern void fn_801C8A50(Mtx matrix, Vec *input, Vec *output);
