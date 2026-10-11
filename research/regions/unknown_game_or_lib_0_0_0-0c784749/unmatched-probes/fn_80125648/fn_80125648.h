typedef struct SoundVoiceRecord SoundVoiceRecord;
typedef struct AXVoiceState AXVoiceState;
typedef struct StreamRecord {
    unsigned char reserved00[0x1c];
    unsigned int format_flags;
    unsigned char reserved20[0xa0];
    SoundVoiceRecord *left_record, *right_record;
    AXVoiceState *left_voice, *right_voice;
} StreamRecord;
extern SoundVoiceRecord *fn_801262CC(StreamRecord *, int);
extern AXVoiceState *fn_801D3884(int, void *, void *);
extern void debug_printf(const char *, ...);
extern char lbl_802054D0[], lbl_802054F4[], lbl_80205518[], lbl_8020553C[];
