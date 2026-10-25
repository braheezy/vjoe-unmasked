typedef unsigned int u32;
typedef struct ModelInfo { u32 flags; char pad[0x40]; } ModelInfo;
typedef struct Context { char a[0x28]; ModelInfo *model_info; char b[0x5E - 0x2C]; short model_info_count; } Context;
extern Context *lbl_803381B0;
extern void *memset_like(void *dest, int value, unsigned int size, ...);
extern void debug_printf(char *format, ...);
extern char lbl_8020D730[];
