#include "fn_80008AAC.h"
int fn_80008AAC(void)
{
    if (lbl_80338100->states[0] == 1 || lbl_80338100->states[0] == 2 ||
        lbl_80338100->states[1] == 1 || lbl_80338100->states[1] == 2) {
        fn_80008264(4,0);
    } else {
        int answer;
        fn_80009384(7);
        answer = fn_80009728(0);
        if (answer == 0) fn_80008264(4,0);
        else if (answer == 1) fn_80008264(0,0);
    }
    return 0;
}
