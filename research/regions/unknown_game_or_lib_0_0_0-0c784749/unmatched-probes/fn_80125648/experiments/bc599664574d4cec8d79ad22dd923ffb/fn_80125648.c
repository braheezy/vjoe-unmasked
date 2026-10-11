#include "fn_80125648.h"

int fn_80125648(StreamRecord *stream, int channel) {
    SoundVoiceRecord *record = fn_801262CC(stream, channel);
    if (record == 0) {
        debug_printf(lbl_802054D0);
        return 1;
    }
    stream->left_record = record;
    stream->left_voice = fn_801D3884(31, 0, 0);
    if (stream->left_voice == 0) {
        debug_printf(lbl_802054F4);
        return 1;
    }
    if (!(stream->format_flags & 2)) {
        record = fn_801262CC(stream, (signed char)(channel + 1));
        if (record == 0) {
            debug_printf(lbl_80205518);
            return 1;
        }
        stream->right_record = record;
        stream->right_voice = fn_801D3884(31, 0, 0);
        if (stream->right_voice == 0) {
            debug_printf(lbl_8020553C);
            return 1;
        }
    }
    return 0;
}
