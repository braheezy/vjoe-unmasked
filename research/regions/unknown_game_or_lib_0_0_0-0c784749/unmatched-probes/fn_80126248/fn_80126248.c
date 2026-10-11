#include "fn_80126248.h"

void fn_80126248(SoundVoiceRecord *record) {
    if (record->type == 2) {
        fn_801238E8(lbl_802DE2F4[record->midi_player].bytes + 0x24,
                     ((unsigned char)record->midi_channel) | 0x90,
                     (unsigned char)record->midi_note, 0);
        { int zero32 = 0; unsigned short zero16 = 0;
          record->voice = (void *)zero32;
          record->flags = zero16;
        }
    } else {
        fn_80121E50(record->voice, record->release_mode);
    }
}
