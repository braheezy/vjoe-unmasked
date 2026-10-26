#include "fn_800F89C4.h"
void fn_800F89C4(Mtx out,Vec3 *rot) {
 Mtx tmp;
 fn_801C85D8(out,'z',rot->z);
 fn_801C85D8(tmp,'y',rot->y);
 fn_801C83C4(out,tmp,out);
 fn_801C85D8(tmp,'x',rot->x);
 fn_801C83C4(out,tmp,out);
}
