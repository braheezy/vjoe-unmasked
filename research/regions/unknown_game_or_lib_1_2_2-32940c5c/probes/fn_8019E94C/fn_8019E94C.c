#include "fn_8019E94C.h"
void fn_8019E94C(void) {
 if(lbl_8026E958[0]) lbl_80338244->idle=0;
 if(++lbl_80338244->idle > 480) {
  lbl_80338244->idle=0;
  lbl_80338244->state=11;
  lbl_80338244->phase=0;
  lbl_80338244->subphase=0;
 }
}
