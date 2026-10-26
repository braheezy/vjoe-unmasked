#include "fn_800518BC.h"
void fn_800518BC(Actor *a) {
 if (a->kind==13) {
  if (a->value9dc<=0.0f) {
   if (a->value9d4<=0.0f) a->mode=0; else a->mode=2;
  } else {
   if (a->value9d4<=0.0f) a->mode=1; else a->mode=3;
  }
 }
}
