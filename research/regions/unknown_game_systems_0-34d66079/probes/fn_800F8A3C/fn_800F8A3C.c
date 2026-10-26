#include "fn_800F8A3C.h"
void fn_800F8A3C(Mtx out,Vec3 *rot) {
 Mtx tmp;
 fn_801C85D8(out,'y',rot->y);
 fn_801C85D8(tmp,'x',rot->x);
 fn_801C83C4(out,tmp,out);
 fn_801C85D8(tmp,'z',rot->z);
 fn_801C83C4(out,tmp,out);
}
