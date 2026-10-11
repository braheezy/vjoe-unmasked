#include "fn_801A4044.h"
void fn_801A4044(void) {
    u8 *destination;
    PromptRow *row;
    unsigned int i;
    int j;
    u8 *source;
    u32 info;
    fn_801C0620();
    destination = (u8 *)0x808D0000;
    fn_801C0704((void *)0x80AD0000, (void *)0x80B60F00);
    row = lbl_8024AACC;
    for (i = 0; i < 10; row++, i++) {
        source = row->data;
        lbl_8030BD74[i] = destination;
        for (j = 0; j < row->count; j++) {
            source = fn_8000C14C(source, destination, &info);
            func_801BEECC(destination, 0x120);
            destination += 0x120;
            lbl_8030BD9C[i][j] = (u8)info;
        }
    }
}
