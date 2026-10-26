#include "fn_8011930C.h"
void fn_8011930C(void) {
 int result=fn_80009728(4);
 if(result==0) { lbl_80338100->status=result; fn_8011A628(11,0); }
 else if(result==1) { lbl_80338100->status=result; fn_8011A628(11,0); }
 if(lbl_8026E958[0]&0x200) { fn_80129D10(1,4); lbl_80338100->status=-1; fn_8011A628(1,0); }
}
