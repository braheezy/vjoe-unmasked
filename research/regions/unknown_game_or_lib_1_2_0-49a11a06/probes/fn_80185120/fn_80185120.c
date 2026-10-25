#include "fn_80185120.h"
void fn_80185120(Event *e) {
    Actor *actor = &lbl_802C6280;
    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        e->state++;
    case 1:
        if (fn_80188E78(e, 6)) e->state = 100;
        break;
    case 100:
        e->state++;
        break;
    case 101:
        if (fn_8018AF60(e, 4)) break;
        e->state = 110;
    case 110:
        fn_8019C7CC(e->link0);
        fn_8019C7CC(e->link1);
        fn_801894D8(1);
        fn_8018AB50(actor, 1, 0.0f, 3000.0f, 0.0f);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}
