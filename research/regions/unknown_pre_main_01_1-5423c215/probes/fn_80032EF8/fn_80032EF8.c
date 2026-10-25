#include "fn_80032EF8.h"


float fn_80032EF8(float x) {
    float period = lbl_803381B0->period;
    float half = period * 0.5f;
    for (;;) {
        if (x > half) x -= period;
        else if (x < -half) x += period;
        else return x;
    }
}
