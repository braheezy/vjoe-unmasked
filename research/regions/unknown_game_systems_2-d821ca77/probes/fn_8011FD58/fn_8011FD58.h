typedef struct AuxEffectState {
    unsigned short flags;
    short bus;
    short effect;
    unsigned short pad;
    unsigned int allocation_size;
    unsigned char work[0x6A8 - 12];
} AuxEffectState;
typedef struct SoundControl {
    unsigned char unknown[0x5C];
    unsigned int allocation_size;
    unsigned char rest[0xA4 - 0x60];
} SoundControl;
extern AuxEffectState lbl_802D9664[2];
extern SoundControl lbl_802D95C0;
extern char *lbl_80337830[2];
extern char *lbl_8023B804[8];
extern char lbl_80205220[];
extern char lbl_80205244[];
extern char lbl_80205248[];
extern void debug_printf(const char *, ...);
extern void fn_8011FED4(AuxEffectState *);
extern void fn_8011FF98(AuxEffectState *);
extern int fn_8012005C(AuxEffectState *, int);
extern int fn_801201AC(AuxEffectState *, int);
extern void fn_8012024C(AuxEffectState *, int);
