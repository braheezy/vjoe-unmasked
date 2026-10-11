#include "fn_80124870.h"

int fn_80124870(StreamRecord *stream) {
    if (stream->flags & 0x200) {
        if (stream->volume == stream->target52) {
            stream->flags &= 0xFDFF;
        } else {
            fn_801248F8(stream, stream->step50, stream->target52);
        }
    } else if (stream->flags & 0x100) {
        if (stream->volume == stream->fade_target) {
            stream->flags &= 0xFEFF;
            if (stream->fade_target == 0) {
                fn_801249BC(stream);
                return 1;
            }
        } else {
            fn_801248F8(stream, stream->fade_step, stream->fade_target);
        }
    }
    return 0;
}
