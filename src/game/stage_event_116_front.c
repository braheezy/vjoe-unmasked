#include "include_asm.h"

extern unsigned char *lbl_803381B0;

extern void fn_8019CF9C(void *);

extern void (*lbl_8024A520[8])(void *);

void fn_8019309C(void *actor) {
    unsigned char *state = lbl_803381B0;

    if ((*(unsigned int *)(state + 0x100) & 0x10000000) ||
        (*(unsigned int *)(state + 0xa8c) & 0x4000)) {
        fn_8019CF9C(actor);
    } else if (*(unsigned int *)(state + 0xab0) & 0x40) {
        lbl_8024A520[((unsigned char *)actor)[0x90]](actor);
    }
}

void fn_80193104(void* arg0) {
    ((unsigned char*)arg0)[0x90] = 1;
}
