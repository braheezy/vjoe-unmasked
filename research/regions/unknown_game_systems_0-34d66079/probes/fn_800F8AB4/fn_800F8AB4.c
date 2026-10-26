#include "fn_800F8AB4.h"
void fn_800F8AB4(Mtx out,Vec3 *scale) {
 Mtx tmp;
 fn_801C872C(tmp,scale->x,scale->y,scale->z);
 fn_801C83C4(out,tmp,out);
}
