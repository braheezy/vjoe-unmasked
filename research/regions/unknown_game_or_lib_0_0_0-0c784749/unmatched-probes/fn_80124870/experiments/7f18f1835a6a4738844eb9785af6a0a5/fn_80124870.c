#include "fn_80124870.h"

int fn_80124870(StreamRecord *stream) {
    int step, target;
    if (stream->flags & 0x200) {
        target = stream->target52;
        if (stream->volume == target) {
            stream->flags &= 0xFDFF;
        } else {
            step = stream->step50;
            fn_801248F8(stream, step, target);
        }
    } else if (stream->flags & 0x100) {
        target = stream->fade_target;
        if (stream->volume == target) {
            stream->flags &= 0xFEFF;
            if (target == 0) {
                fn_801249BC(stream);
                return 1;
            }
        } else {
            step = stream->fade_step;
            fn_801248F8(stream, step, target);
        }
    }
    return 0;
}
