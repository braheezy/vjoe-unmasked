#include "include_asm.h"

extern unsigned char *lbl_80338248;
extern void fn_801A9BEC(int effect_index, void *source, void *destination, int half_size);
extern void fn_8000A76C(int);
extern void fn_801A94E0(void);
extern void fn_801A9614(int, int, int, int, int, int);
extern void fn_801A9AE4(int, int, int, int, int, int, int, int);
extern void fn_800E2288(void);

void fn_801AA000(int effect_index) {
    fn_801A9BEC(1, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_8000A76C((int)0x808080ffu);
    fn_801A94E0();
    fn_801A9614(0, -128, 0, 3, 1, 0);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    fn_801A9614(0, (int)0x80808080u, 1, 1, 1, 0);
    fn_801A9AE4(2, 2, 512, 448, 0, 0, 256, 256);
    fn_800E2288();
}

extern unsigned char *lbl_80338248;
extern void fn_801A9BEC(int effect_index, void *source, void *destination, int half_size);
extern void fn_8000A76C(int);
extern void fn_801A94E0(void);
extern void fn_801A9614(int, int, int, int, int, int);
extern void fn_801A9AE4(int, int, int, int, int, int, int, int);
extern void fn_800E2288(void);

void fn_801AA0D0(int effect_index) {
    fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_8000A76C(-1);
    fn_801A94E0();
    fn_801A9614(0, -128, 0, 3, 1, 0);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    fn_800E2288();
}
