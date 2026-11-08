#include "include_asm.h"

typedef struct DebugTextVaState {
    unsigned char gpr;
    unsigned char fpr;
    unsigned short reserved;
    void *overflow_arg_area;
    void *reg_save_area;
} DebugTextVaState;

typedef DebugTextVaState DebugTextVaList[1];

extern void fn_800C2770(int x, int y, unsigned int style, unsigned char bank, unsigned int options);

extern void fn_800C2790(int width, int height, const char *format, DebugTextVaList args);

void fn_800C2610(int x, int y, unsigned int style, unsigned char bank, const char *format, ...)
{
    DebugTextVaList args;
    *args = *(DebugTextVaState *)__builtin_saveregs();
    fn_800C2770(x, y, style, bank, 0);
    fn_800C2790(8, 14, format, args);
}

void fn_800C26B8(int width, int height, int x, int y, unsigned int style, unsigned char bank, const char *format, ...)
{
    DebugTextVaList args;
    *args = *(DebugTextVaState *)__builtin_saveregs();
    fn_800C2770(x, y, style, bank, 0);
    fn_800C2790(width, height, format, args);
}

typedef struct DebugTextFormatState {
    unsigned char buffer[0x1000];
    unsigned short x;
    unsigned short y;
    unsigned int style;
    unsigned int options;
    unsigned char reserved;
    unsigned char bank;
} DebugTextFormatState;

extern DebugTextFormatState lbl_80263680;

void fn_800C2770(int x, int y, unsigned int style, unsigned char bank, unsigned int options)
{
    lbl_80263680.x = x;
    lbl_80263680.y = y;
    lbl_80263680.bank = bank;
    lbl_80263680.options = options;
    lbl_80263680.style = style;
}

extern char lbl_8021F630[];

extern char lbl_8021F641[];

extern char *fn_800C2ED4(char *, float, unsigned int, int, unsigned int);

extern void fn_800C3294(int, int, const char *);

void fn_800C2790(int width, int height, const char *format, DebugTextVaList incoming)
{
    /* Match the original register-save/overflow varargs traversal. */
#define NEXT_WORD(T) (*({ \
    void *slot; \
    int index = (signed char)args->gpr; \
    if ((unsigned int)(index + 1) <= 8) { \
        slot = (char *)args->reg_save_area + index * 4; \
        args->gpr++; \
    } else { \
        if (index < 8) { \
            slot = args->overflow_arg_area; \
            args->gpr = 8; \
        } else slot = args->overflow_arg_area; \
        args->overflow_arg_area = (char *)slot + 4; \
    } \
    (T *)slot; \
}))
#define NEXT_DOUBLE() (*({ \
    void *slot; \
    int index = (signed char)args->fpr; \
    if (index < 8) { \
        slot = (char *)args->reg_save_area + 32 + index * 8; \
        args->fpr++; \
    } else { \
        slot = args->overflow_arg_area; \
        args->overflow_arg_area = (char *)slot + 8; \
    } \
    (double *)slot; \
}))

    /* ProDG register hints preserve the original entry-save schedule. */
    register int saved_width asm("r21") = width;
    register int saved_height asm("r20") = height;
    register DebugTextVaState *args asm("r30") = incoming;
    char *out;
    char *digits;
    int converted = 0;
    int field;
    int precision;
    unsigned int flags;
    int i;
    union { int number; char *text; unsigned int bits; } value;
    float *vector;
    char code;
    int more;
    if (!*format)
        return;
    out = (char *)lbl_80263680.buffer;
    do {
        digits = lbl_8021F630;
        if (*format == '%') {
            ++converted;
            ++format;
            flags = 0;
            i = 1;
            do {
                switch (*format) {
                case '0': flags |= 1; ++format; break;
                case '+': flags |= 2; ++format; break;
                default: i = 0; break;
                }
            } while (i);
            field = 0;
            while ((unsigned int)((unsigned char)*format - '0') <= 9) {
                field *= 10;
                field += *format - '0';
                ++format;
            }
            if (*format == '.') {
                ++format;
                precision = *format++ - '0';
                if (precision > 6) precision = 6;
            } else {
                precision = 2;
            }
            code = *format++;
            switch (code) {
            case 's': {
                value.text = NEXT_WORD(char *);
                if (field) {
                    do {
                        *out++ = (unsigned int)((unsigned char)*value.text - 32) <= 90 ? *value.text : '.';
                        ++value.text;
                    } while (--field);
                } else {
                    while (*value.text) *out++ = *value.text++;
                }
                break;
            }
            case 'c': {
                value.number = NEXT_WORD(int);
                *out++ = value.number;
                break;
            }
            case 'd': {
                int sign;
                int count;
                int padding;
                int scan;
                value.number = NEXT_WORD(int);
                sign = 1;
                if (value.number < 0) {
                    *out++ = '-';
                    sign = -1;
                    value.number = -value.number;
                }
                count = 1;
                i = 1;
                scan = value.number;
                while (scan > 9) {
                    i *= 10;
                    ++count;
                    scan = value.number / i;
                }
                if (count < field) {
                    padding = field - count;
                    if (sign == -1) {
                        --field;
                        --padding;
                        while (padding > 0) {
                            *out = '-';
                            if (flags & 1) out[-1] = '0';
                            else out[-1] = ' ';
                            /* The original increments the byte here. */
                            ++*out;
                            --field;
                            --padding;
                        }
                    } else {
                        while (padding > 0) {
                            if (flags & 1) *out = '0';
                            else *out = ' ';
                            ++out;
                            --field;
                            --padding;
                        }
                    }
                    while (field) {
                        *out++ = digits[(value.number / i) % 10];
                        value.number %= i;
                        i /= 10;
                        --field;
                    }
                } else {
                    do {
                        *out++ = digits[(value.number / i) % 10];
                        value.number %= i;
                        i /= 10;
                        --count;
                    } while (count);
                }
                break;
            }
            case 'x': digits = lbl_8021F641;
            case 'X': {
                value.bits = NEXT_WORD(unsigned int);
                if (!field) {
                    int shift = 0;
                    do {
                        unsigned int scan = value.bits >> shift;
                        ++field;
                        shift += 4;
                        if (!(scan & ~15U)) break;
                    } while (1);
                }
                --field;
                do {
                    i = field * 4;
                    *out++ = digits[(value.bits & (15U << i)) >> i];
                    more = field;
                    --field;
                } while (more);
                break;
            }
            case 'b': {
                value.bits = NEXT_WORD(unsigned int);
                if (!field) {
                    do {
                        unsigned int scan = value.bits >> field;
                        ++field;
                        if (!(scan & ~1U)) break;
                    } while (1);
                }
                --field;
                do {
                    *out++ = digits[(value.bits & (1 << field)) != 0];
                    if (!(field & 7)) { *out = ' '; ++out; }
                    more = field;
                    --field;
                } while (more);
                break;
            }
            case 'f':
                out = fn_800C2ED4(out, (float)NEXT_DOUBLE(), field, precision, flags);
                break;
            case 'v': {
                char separator;
                vector = NEXT_WORD(float *);
                separator = ' ';
                i = 4;
                do {
                    out = fn_800C2ED4(out, *vector++, field, precision, flags);
                    *out++ = separator;
                } while (--i);
                break;
            }
            default:
                --converted;
                for (i = 0; i < converted; ++i) (void)NEXT_WORD(int);
                /* Preserve the original unknown-conversion fallback. */
                format = (const char *)i;
                goto emit_plain;
            case '%':
                *out++ = code;
                break;
            }
        } else {
        emit_plain:
            code = *format++;
            *out = code;
            ++out;
        }
    } while (*format);
    *out = 0;
    fn_800C3294(saved_width, saved_height, (char *)lbl_80263680.buffer);
#undef NEXT_WORD
#undef NEXT_DOUBLE
}

extern char lbl_8021F630[];

extern double lbl_8021F658[];

char *fn_800C2ED4(char *buffer, float value, unsigned int width, int precision, unsigned int flags)
{
    char *digits = lbl_8021F630;
    int sign = 1;
    unsigned int number;
    unsigned int count;
    int divisor;
    int padding;
    unsigned int scan;

    if (value < 0.0f) {
        *buffer++ = '-';
        sign = -1;
        value = -value;
    }
    value += (float)lbl_8021F658[precision];
    if (value > 100000000.0f)
        value = 100000000.0f;
    number = (unsigned int)value;
    count = 1;
    divisor = 1;
    scan = number;
    while (scan > 9) {
        divisor *= 10;
        ++count;
        scan = number / divisor;
    }
    if (count < width) {
        padding = width - count;
        if (sign == -1) {
            --width;
            --padding;
            while (padding > 0) {
                *buffer = '-';
                if (flags & 1)
                    buffer[-1] = '0';
                else
                    buffer[-1] = ' ';
                ++buffer;
                --width;
                --padding;
            }
        } else {
            while (padding > 0) {
                if (flags & 1)
                    *buffer = '0';
                else
                    *buffer = ' ';
                ++buffer;
                --width;
                --padding;
            }
        }
        while (width) {
            *buffer++ = digits[(number / divisor) % 10];
            number %= divisor;
            divisor /= 10;
            --width;
        }
    } else {
        do {
            *buffer++ = digits[(number / divisor) % 10];
            number %= divisor;
            divisor /= 10;
            --count;
        } while (count);
    }
    if (precision) {
        *buffer++ = '.';
        divisor = 10;
        do {
            number = (unsigned int)(value * (double)divisor);
            *buffer++ = digits[number % 10];
            divisor *= 10;
        } while (--precision);
    }
    return buffer;
}

typedef struct DebugFontTexture {
    unsigned short height, width;
    unsigned int format;
    unsigned int image_offset;
    int wrap_s, wrap_t;
    unsigned int min_filter, mag_filter;
    float lod_bias;
    unsigned char edge_lod, min_lod, max_lod, unpacked;
} DebugFontTexture;

typedef struct DebugFontResource {
    unsigned char header[0x14];
    DebugFontTexture texture;
} DebugFontResource;

extern DebugFontResource lbl_8021F6A0;

extern unsigned char lbl_80264690[32];

extern float lbl_802646B0[12];

extern void fn_801EBC08(void *, void *, unsigned short, unsigned short, unsigned int, int, int, unsigned char);

extern void fn_801EBEC4(void *, unsigned int, unsigned int, float, float, float, unsigned char, unsigned char, int);

extern void fn_801C872C(float *, float, float, float);

extern float lbl_80200788[6];

void fn_800C3194(void)
{
    DebugFontResource *resource = &lbl_8021F6A0;
    DebugFontTexture *texture = &resource->texture;
    fn_801EBC08(lbl_80264690, (unsigned char *)resource + texture->image_offset,
               texture->width, texture->height, texture->format,
               texture->wrap_s, texture->wrap_t, 0);
    fn_801EBEC4(lbl_80264690, 1, 1,
               (float)texture->min_lod, (float)texture->max_lod,
               texture->lod_bias, 0, texture->edge_lod, 0);
    {
        float ratio = 256 / texture->height;
        fn_801C872C(lbl_802646B0, 1.0f, ratio, 1.0f);
    }
}

extern unsigned char lbl_8026468D[];

extern unsigned char *lbl_80338184;

extern unsigned char *lbl_80264710[0x2880];

void fn_800C3294(int width, int height, const char *text)
{
    int index = *lbl_8026468D * 128;
    unsigned char *pool = lbl_80338184;
    unsigned char *output = 0;
    int remaining = 128;

    do {
        if (!lbl_80264710[index]) {
            output = pool;
            lbl_80264710[index] = output;
            break;
        }
        index++;
    } while (--remaining);

    if (output) {
        output[0] = lbl_80263680.x;
        output[1] = lbl_80263680.x >> 8;
        output[2] = lbl_80263680.y;
        output[3] = lbl_80263680.y >> 8;
        output[4] = lbl_80263680.style;
        output[5] = width;
        output[6] = height;
        output += 7;
        while (*text)
            *output++ = *text++;
        *output = 0;
        lbl_80338184 = output + 1;
    }
}
