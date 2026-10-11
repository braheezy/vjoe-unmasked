#include "fn_8012587C.h"

void fn_8012587C(StreamRecord *stream) {
    stream->volume = 0;
    fn_80125AD4(stream);
    if (stream->left_voice->running != 0) {
        fn_801DAF50(stream->left_voice, stream->volume_level);
        fn_801D5E34(stream->left_voice, 0);
    }
    if (!(stream->format_flags & 2)) {
        if (stream->right_voice->running != 0) {
            fn_801DAF50(stream->right_voice, stream->volume_level);
            fn_801D5E34(stream->right_voice, 0);
        }
    }
}
