#include "fn_801265D4.h"

SoundVoiceRecord *fn_801265D4(int bank, int number) {
    SoundVoiceRecord *record = lbl_802DB7B4;
    int i;
    for (i = 0; i < 64; ++i, ++record) {
        if (record->flags && record->type == 1 &&
            record->bank == bank && record->number == number)
            return record;
    }
    return 0;
}
