#include "fn_80059CA4.h"

void fn_80059CA4(Actor *a) {
 if (!a->attached) {
  a->attached=fn_800C503C(0x105,3,a->model,0);
  if (a->attached) a->attached->value98=2.5f;
 }
}
