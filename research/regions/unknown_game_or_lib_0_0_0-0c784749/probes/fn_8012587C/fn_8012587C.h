typedef struct AXVoiceState {
    unsigned char reserved000[0x146];
    unsigned short running;
} AXVoiceState;
typedef struct StreamRecord {
    unsigned char reserved00[0x1c];
    unsigned int format_flags;
    unsigned char reserved20[0x14];
    int volume_level;
    unsigned char reserved38[0xe];
    short volume;
    unsigned char reserved48[0x80];
    AXVoiceState *left_voice, *right_voice;
} StreamRecord;
extern void fn_80125AD4(StreamRecord *);
extern void fn_801DAF50(AXVoiceState *, int);
extern void fn_801D5E34(AXVoiceState *, int);
