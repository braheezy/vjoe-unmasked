typedef struct SoundVoiceRecord {
    unsigned short flags, index;
    int request_id;
    unsigned char field08, field09, type;
    unsigned char pad0b;
    int field0c;
    int release_mode;
    void *voice;
    unsigned short field18, field1a;
    signed char priority, midi_player, midi_channel, midi_note;
} SoundVoiceRecord;
typedef struct MidiPlayerStorage { unsigned char bytes[0x327c]; } MidiPlayerStorage;
extern MidiPlayerStorage lbl_802DE2F4[];
extern void fn_801238E8(void *, int, int, int);
extern void fn_80121E50(void *, int);
