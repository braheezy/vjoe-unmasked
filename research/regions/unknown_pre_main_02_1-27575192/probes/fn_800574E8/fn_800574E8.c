#include "fn_800574E8.h"

void fn_800574E8(Actor *a) {
 fn_80129D10(0,0x46);
 if (!a->attached) {
  a->attached=fn_800C503C(0x105,3,a->model,0);
  if (a->attached) a->attached->value98=2.5f;
 }
}
