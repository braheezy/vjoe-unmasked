/* Research only: observed two 0x6a8-byte states. Not registered source. */
typedef struct AuxEffectProbe {
    unsigned short flags;
    short bus;
    short effect;
    unsigned char rest[0x6a8 - 6];
} AuxEffectProbe;
extern AuxEffectProbe lbl_802D9664[2];

void fn_8011FD08(void) {
    unsigned int i;
    for (i = 0; i < 2; ++i) {
        unsigned char* bytes = (unsigned char*)&lbl_802D9664[i];
        unsigned int j;
        for (j = 0; j < sizeof(AuxEffectProbe); ++j) {
            bytes[j] = 0;
        }
        lbl_802D9664[i].bus = i;
        lbl_802D9664[i].effect = 0;
    }
}
