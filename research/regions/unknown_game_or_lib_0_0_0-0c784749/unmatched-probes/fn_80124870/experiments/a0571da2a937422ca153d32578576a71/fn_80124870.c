#include "fn_80124870.h"

int fn_80124870(StreamRecord *stream) {
    int step, target;
    unsigned int new_flags;
    if (stream->flags & 0x200) {
        if (stream->volume == (target = stream->target52)) {
            new_flags = stream->flags & 0xFDFF;
            goto reached;
        }
        step = stream->step50;
        goto advance;
    }
    if (stream->flags & 0x100) {
        if (stream->volume == (target = stream->fade_target)) {
            new_flags = stream->flags & 0xFEFF;
reached:
            if (target == 0) {
                stream->flags = new_flags;
                fn_801249BC(stream);
                return 1;
            } else {
                stream->flags = new_flags;
            }
        } else {
            step = stream->fade_step;
advance:
            fn_801248F8(stream, step, target);
        }
    }
    return 0;
}
