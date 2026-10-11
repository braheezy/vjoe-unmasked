#include "fn_801A9BEC.h"
void fn_801A9BEC(u32 format, void *texture, void *buffer, int downsample) {
    u32 width, height;
    fn_800E2288();
    if (downsample == 1) {
        width = 256;
        height = 224;
    } else {
        width = 512;
        height = 448;
    }
    fn_801EAAF4(0, 0, 512, 448);
    fn_801EABC0(width, height, format, downsample);
    fn_801EB274(buffer, 0);
    fn_801EA33C();
    fn_801EBC08(texture, buffer, width, height, format, 0, 0, 0);
    func_801BEF58((void *)0x805C8000, 0x80000);
}
