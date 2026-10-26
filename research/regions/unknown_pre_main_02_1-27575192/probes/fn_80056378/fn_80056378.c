#include "fn_80056378.h"

void fn_80056378(Actor *a) {
 fn_80129D10(0,0x46);
 if (!a->attached) {
  a->attached=fn_800C503C(0x105,3,a->model,0);
  if (a->attached) a->attached->value98=2.5f;
 }
}
