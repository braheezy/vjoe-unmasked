typedef struct SoundVoiceRecord {
    unsigned short flags, index;
    int request_id;
    unsigned char field08, field09, type, field0b;
    unsigned int age;
    int release_mode;
    void *voice;
    unsigned short bank, number;
    signed char priority, midi_player, midi_channel, midi_note;
} SoundVoiceRecord;
extern SoundVoiceRecord lbl_802DB7B4[];
