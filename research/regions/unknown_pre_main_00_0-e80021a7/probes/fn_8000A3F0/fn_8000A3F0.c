#include "fn_8000A3F0.h"
void fn_8000A3F0(Matrix object, Vector *scale, Vector *rotation, Vector *translation, u32 color)
{
    Matrix matrix;
    u32 local_color;
    fn_801A7E04();
    fn_801EDE70(lbl_803381B0->projection,0);
    if (color) {
        local_color=color;
        fn_801EB77C(4,&local_color);
        fn_801EB8B4(4,0,0,0,0,0,2);
        fn_801EB870(1);
        if ((unsigned char)color != 255)
            fn_801ED970(1,4,5,0);
    } else {
        fn_801EB8B4(4,0,1,1,0,0,2);
        fn_801EB870(1);
    }
    fn_801E9EB0(0);
    fn_801ED624(1);
    fn_801ED44C(0,255,255,4);
    fn_801A8B38(0,4);
    fn_801EA9B8(2);
    fn_800F8B00(matrix,object,scale,rotation,translation,1);
    fn_801C83C4(lbl_803381B0->view,matrix,matrix);
    fn_800EA148(matrix);
    fn_801EE044(matrix,0);
    fn_801EE0E4(0);
}
