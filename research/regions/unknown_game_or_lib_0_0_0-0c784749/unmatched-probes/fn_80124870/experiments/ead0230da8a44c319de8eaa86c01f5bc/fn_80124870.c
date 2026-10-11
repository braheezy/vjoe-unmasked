#include "fn_80124870.h"

int fn_80124870(StreamRecord *stream) {
    unsigned short flags = stream->flags;
    int step, target;
    if (flags & 0x200) {
        target = stream->target52;
        if (stream->volume != target) {
            step = stream->step50;
            goto advance;
        }
        flags &= 0xFDFF;
    } else {
        if (!(flags & 0x100)) goto done;
        target = stream->fade_target;
        if (stream->volume != target) {
            step = stream->fade_step;
            goto advance;
        }
        flags &= 0xFEFF;
    }
    stream->flags = flags;
    if (target == 0) {
        fn_801249BC(stream);
        return 1;
    }
    goto done;
advance:
    fn_801248F8(stream, step, target);
done:
    return 0;
}
