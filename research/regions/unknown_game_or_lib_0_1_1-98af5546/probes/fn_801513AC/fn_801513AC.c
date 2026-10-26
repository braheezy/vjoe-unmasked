#include "fn_801513AC.h"
void fn_801513AC(Actor *actor) {
    actor->y += fn_8019D704()*300.0f;
    actor->z += fn_8019D704()*300.0f;
    actor->velocity -= fn_8019D704()*360.0f*3.1415927410125732f/180.0f;
    actor->sz=1.5f;
    actor->sy=1.5f;
    actor->sx=1.5f;
}
