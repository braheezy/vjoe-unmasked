#include "fn_80125648.h"

int fn_80125648(StreamRecord *stream, int channel) {
    SoundVoiceRecord *record;
    const char *error;
    record = fn_801262CC(stream, channel);
    if (record == 0) {
        error = lbl_802054D0;
    } else {
        stream->left_record = record;
        stream->left_voice = fn_801D3884(31, 0, 0);
        if (stream->left_voice == 0) {
            error = lbl_802054F4;
        } else {
            if (stream->format_flags & 2) return 0;
            record = fn_801262CC(stream, (signed char)(channel + 1));
            if (record == 0) {
                error = lbl_80205518;
            } else {
                stream->right_record = record;
                stream->right_voice = fn_801D3884(31, 0, 0);
                if (stream->right_voice != 0) return 0;
                error = lbl_8020553C;
            }
        }
    }
    debug_printf(error);
    return 1;
}
