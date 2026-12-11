/* Exact mixed C/PowerPC fallback for the GVJE08 save-restore handler.
 * The two mirror addresses use symbolic high-adjusted and low relocations.
 */
struct SavedWords {
    unsigned int words[16];
};
struct RestoreOptions {
    unsigned char pad00[0x0c];
    unsigned char mode158, mode159;
    unsigned short active;
    unsigned char pad10, mode15d, pad12, count;
    unsigned char pad14[4];
};
struct RestoreContext {
    unsigned char pad00[0xe0];
    unsigned short value_e0, value_e2, value_e4, value_e6;
    unsigned char pad_e8[9], mode_f1;
    short value_f2;
    unsigned char pad_f4[0x10];
    struct SavedWords words104;
    int value144, value148;
    struct RestoreOptions options;
    unsigned char pad164[0x418];
    signed char field57c;
    unsigned char pad57d[0x1b3];
    unsigned char data730[0x318];
    unsigned char pad_a48[0x1c];
    int value_a64, value_a68, value_a6c;
};
struct SavedHeader {
    unsigned char pad00[0x18];
    unsigned short value18, value1a;
    unsigned char pad1c[0x20];
    struct SavedWords words3c;
    struct RestoreOptions options;
    unsigned char data94[0x318];
};

void fn_8011A468(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_803381B4;
    extern unsigned char lbl_802D8FD0[], lbl_802C6280[];
    extern unsigned char lbl_802D8CAF[], lbl_802D905F[];
    extern void *func_801B89C8();
    extern void fn_800E0E2C(void);
    register struct SavedHeader *save asm("r31") = (struct SavedHeader *)lbl_802D8FD0;
    struct RestoreContext *context = (struct RestoreContext *)lbl_803381B0;
    struct RestoreContext *context1, *context2, *context3;
    register int raw_value asm("r9") = context->options.mode15d;
    register int changed asm("r30") = raw_value == 4;

    context->value_e2 = save->value1a;
    context->value_e0 = save->value18;
    func_801B89C8(&context->options, &save->options, sizeof(context->options));
    func_801B89C8(((struct RestoreContext *)lbl_803381B0)->data730, save->data94, sizeof(context->data730));
    {
        register struct SavedWords *block asm("r4") = &save->words3c;
        /* Preserve the copy-source lifetime without emitting instructions. */
        asm("" : "+r"(block));
        ((struct RestoreContext *)lbl_803381B0)->words104 = *block;
    }
    context1 = (struct RestoreContext *)lbl_803381B0;
    context1->field57c = -1;
    context1->value148 = 0;
    context2 = (struct RestoreContext *)lbl_803381B0;
    context1->value144 = 0;
    if (context2->mode_f1 == 0) {
        context2->value_f2 = 4;
    } else {
        context2->value_f2 = 2;
    }
    context3 = (struct RestoreContext *)lbl_803381B0;
    context3->value_e4 = context3->value_e6;
    context3->value_a64 = 0;
    context3->value_a68 = 0;
    context3->value_a6c = 0;
    {
        unsigned char *player = lbl_802C6280;
        *(short *)(player + 0x112a) = 0;
    }
    if ((signed char)context3->options.count < 100) {
        context3->options.count++;
    }
    {
        struct RestoreContext *context_a = (struct RestoreContext *)lbl_803381B0;
        register struct RestoreContext *context_b asm("r11");
        register struct RestoreContext *context_c asm("r10");
        unsigned char count;
        /* Retail reuses the saved header register for both counter mirrors. */
        register unsigned long mirror_page asm("r31");
        register unsigned int active asm("r9");

        asm volatile("lis %0,%1@ha"
                     : "=b"(mirror_page) : "i"(lbl_802D8CAF) : "memory");
        count = context_a->options.count;
        asm("" : "+r"(context_a) : "r"(count));
        context_b = context_a;
        asm("" : "+r"(context_b) : "r"(context_a));
        context_c = context_a;
        asm volatile("stb %0,%1@l(%2)"
                     : : "r"(count), "i"(lbl_802D8CAF),
                         "b"(mirror_page) : "memory");
        asm volatile("lis %0,%1@ha"
                     : "=b"(mirror_page) : "i"(lbl_802D905F) : "memory");
        asm volatile("stb %0,%1@l(%2)"
                     : : "r"(context_b->options.count), "i"(lbl_802D905F),
                         "b"(mirror_page) : "memory");
        active = context_c->options.active;
        if (active) {
            if (changed) fn_800E0E2C();
            ((struct RestoreContext *)lbl_803381B0)->options.mode158 = 8;
            ((struct RestoreContext *)lbl_803381B0)->options.mode159 = 0;
            { unsigned int *flags = &lbl_803381B4; *flags |= 0x100000; }
        }
    }
}
