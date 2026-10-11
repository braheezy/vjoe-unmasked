typedef struct AuxEffectRecord {
    unsigned char reserved00[0x1d4];
    float coloration, mix, time, damping, predelay, crosstalk;
} AuxEffectRecord;
extern char lbl_802060E0[], lbl_80206108[], lbl_80206130[];
extern char lbl_80206158[], lbl_80206180[], lbl_802061A8[];
extern void fn_800C2610(int, int, int, int, const char *, ...);
