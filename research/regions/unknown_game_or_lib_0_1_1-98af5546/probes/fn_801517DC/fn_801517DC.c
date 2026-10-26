#include "fn_801517DC.h"
void fn_801517DC(Object *object, float rate) {
    float step=lbl_803381B0->step;
    object->flags |= 0x10;
    object->timer += rate*step;
    if(object->timer >= 1.0f) object->timer -= 1.0f;
    fn_801C86F8(object->matrix,object->timer,0.0f,1.0f);
}
