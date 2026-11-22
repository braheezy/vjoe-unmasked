#ifdef __cplusplus
extern "C" {
#endif

extern int fn_8012272C(void);

int fn_80123F8C(const signed char *entry)
{
    if (fn_8012272C() == 2) {
        int value = entry[0x0f];
        if (value >= 0)
            return value;
    }
    return entry[4];
}

#ifdef __cplusplus
}
#endif
