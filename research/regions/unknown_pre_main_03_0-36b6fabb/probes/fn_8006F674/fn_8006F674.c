#include "fn_8006F674.h"

Vec fn_8006F674(Actor *a,Vec offset,Vec angles) {
    Vec input=offset;
    Vec result=angles;
    Matrix matrix;
    Vec rotation=result;
    fn_800F89C4(&matrix,&rotation);
    fn_801C8A50(&matrix,&input,&result);
    a->position.x+=result.x;
    a->position.y+=result.y;
    a->position.z+=result.z;
    return result;
}
