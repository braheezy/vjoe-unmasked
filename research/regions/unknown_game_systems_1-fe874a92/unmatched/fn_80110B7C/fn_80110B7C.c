#include "fn_80110B7C.h"
void fn_80110B7C(Event *e) {
 short i;
 for(i=0;i<16;i++) { Node *n=e->second[i]; NodeState *s=&n->state; e->second[i]=0; if(n) s->flags=0; }
 for(i=0;i<32;i++) { Node *n=e->first[i]; NodeState *s=&n->state; e->first[i]=0; if(n) s->flags=0; }
}
