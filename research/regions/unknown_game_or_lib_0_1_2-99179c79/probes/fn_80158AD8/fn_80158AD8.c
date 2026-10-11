#include "fn_80158AD8.h"

void fn_80158AD8(Event *event) {
    switch (event->phase) {
    case 0:
        if (lbl_803381B0->flags & 0x4000) {
            fn_80158B80(event);
            event->phase = 1;
        } else fn_8018D1FC(event, 0x18, lbl_80242B6C, lbl_80242AAC, 0);
        break;
    case 1:
        fn_8018D1FC(event, 0x18, lbl_80243350, lbl_80243290, 0);
        break;
    }
}
