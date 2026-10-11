typedef struct GameState { unsigned char reserved000[0x574]; unsigned int flags574; } GameState;
typedef struct SoundControl { unsigned char reserved00[0x46]; short request_mode; unsigned short request_flags; } SoundControl;
extern GameState *lbl_803381B0;
extern SoundControl lbl_802D95C0;
extern int fn_8012032C(int, unsigned short, int);
