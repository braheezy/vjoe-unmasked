#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    unsigned char unknown0[2];
    unsigned short index;
    unsigned char rest[0x327c - 4];
} SeqSlot;

extern SeqSlot lbl_802DE2F4[4];

void fn_8012371C(void)
{
    unsigned int i;
    for (i = 0; i < 4; ++i) {
        unsigned char *p = (unsigned char *)&lbl_802DE2F4[i];
        unsigned int n;
        for (n = sizeof(SeqSlot); n != 0; --n)
            *p++ = 0;
        lbl_802DE2F4[i].index = (unsigned short)i;
    }
}
#ifdef __cplusplus
}
#endif
