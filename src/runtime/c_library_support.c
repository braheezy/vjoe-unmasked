#include "include_asm.h"

typedef struct RuntimeVaList {
    unsigned char gpr;
    unsigned char fpr;
    unsigned short reserved;
    void *overflow_arg_area;
    void *reg_save_area;
} RuntimeVaList;

struct RuntimeReent;
typedef struct RuntimeFile {
    unsigned char padding[0x5c];
    struct RuntimeReent *reent;
} RuntimeFile;
struct RuntimeReent {
    int error;
    RuntimeFile *input;
    RuntimeFile *output;
    unsigned char before_cleanup[0x30];
    void (*cleanup)(struct RuntimeReent *);
    unsigned char before_exit_blocks[0x108];
    struct RuntimeExitBlock *exit_blocks;
};
extern struct RuntimeReent *lbl_80337D64;
extern int func_801B936C(RuntimeFile *stream, const char *format, RuntimeVaList *args);

int func_801B7E38(const char *format, ...)
{
    RuntimeVaList args;
    __builtin_memcpy(&args, __builtin_saveregs(), sizeof(args));
    lbl_80337D64->output->reent = lbl_80337D64;
    return func_801B936C(lbl_80337D64->output, format, &args);
}

int func_801B7EE4(char *destination, const char *format, ...)
{
    RuntimeVaList args;
    union {
        RuntimeFile stream;
        struct {
            char *current;
            int read_count;
            int write_count;
            short flags;
            short descriptor;
            char *buffer;
            int buffer_size;
            unsigned char rest[0x44];
            struct RuntimeReent *reent;
        } fields;
    } file;
    int result;

    file.fields.flags = 0x208;
    file.fields.buffer = file.fields.current = destination;
    file.fields.buffer_size = file.fields.write_count = 0x7fffffff;
    file.fields.reent = lbl_80337D64;
    __builtin_memcpy(&args, __builtin_saveregs(), sizeof(args));
    result = func_801B936C(&file.stream, format, &args);
    *file.fields.current = 0;
    return result;
}



void func_801B803C(void *a, unsigned int n, unsigned int es, int (*cmp)())
{
#define SORT_SWAPCODE(TYPE, parmi, parmj, bytes) do { \
    int i = (bytes) / sizeof(TYPE); \
    register TYPE *pi = (TYPE *)(parmi); \
    register TYPE *pj = (TYPE *)(parmj); \
    do { register TYPE t = *pi; *pi++ = *pj; *pj++ = t; } while (--i > 0); \
} while (0)

    inline void sort_swapfunc(char *a, char *b, int n, int swaptype)
    {
        if (swaptype <= 1) SORT_SWAPCODE(long, a, b, n);
        else SORT_SWAPCODE(char, a, b, n);
    }
    inline char *sort_med3(char *a, char *b, char *c, int (*cmp)())
    {
        return cmp(a, b) < 0 ? (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a))
                            : (cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c));
    }

#define SORT_SWAP(x, y) if (swaptype == 0) { \
    long t = *(long *)(x); *(long *)(x) = *(long *)(y); *(long *)(y) = t; \
} else sort_swapfunc(x, y, es, swaptype)
#define SORT_VECSWAP(x, y, bytes) if ((bytes) > 0) sort_swapfunc(x, y, bytes, swaptype)
#define SORT_MED3(x, y, z) sort_med3(x, y, z, cmp)
#define SORT_MIN(x,y) ((x) < (y) ? (x) : (y))
    /* Equal records are collected at both ends, then moved around the pivot. */
    char *pa, *pb, *pc, *pd, *pl, *pm, *pn;
    int d, r, swaptype, swap_cnt;
loop:
    swaptype = (unsigned int)a % sizeof(long) || es % sizeof(long)
        ? 2 : es == sizeof(long) ? 0 : 1;
    swap_cnt = 0;
    if (n < 7) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es)
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es)
                SORT_SWAP(pl, pl - es);
        return;
    }
    pm = (char *)a + (n / 2) * es;
    if (n > 7) {
        pl = a;
        pn = (char *)a + (n - 1) * es;
        if (n > 40) {
            d = (n / 8) * es;
            pl = SORT_MED3(pl, pl + d, pl + 2 * d);
            pm = SORT_MED3(pm - d, pm, pm + d);
            pn = SORT_MED3(pn - 2 * d, pn - d, pn);
        }
        pm = SORT_MED3(pl, pm, pn);
    }
    SORT_SWAP(a, pm);
    pa = pb = (char *)a + es;
    pc = pd = (char *)a + (n - 1) * es;
    for (;;) {
        while (pb <= pc && (r = cmp(pb, a)) <= 0) {
            if (r == 0) { swap_cnt = 1; SORT_SWAP(pa, pb); pa += es; }
            pb += es;
        }
        while (pb <= pc && (r = cmp(pc, a)) >= 0) {
            if (r == 0) { swap_cnt = 1; SORT_SWAP(pc, pd); pd -= es; }
            pc -= es;
        }
        if (pb > pc) break;
        SORT_SWAP(pb, pc);
        swap_cnt = 1;
        pb += es;
        pc -= es;
    }
    if (swap_cnt == 0) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es)
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es)
                SORT_SWAP(pl, pl - es);
        return;
    }
    pn = (char *)a + n * es;
    r = SORT_MIN(pa - (char *)a, pb - pa);
    SORT_VECSWAP(a, pb - r, r);
    r = SORT_MIN(pd - pc, pn - pd - es);
    SORT_VECSWAP(pb, pn - r, r);
    if ((r = pb - pa) > es)
        func_801B803C(a, r / es, es, cmp);
    if ((r = pd - pc) > es) {
        a = pn - r;
        n = r / es;
        goto loop;
    }
#undef SORT_SWAPCODE
#undef SORT_SWAP
#undef SORT_VECSWAP
#undef SORT_MED3
#undef SORT_MIN
}

void *func_801B89C8(void *destination, const void *source, unsigned int count)
{
    unsigned char *dst = destination;
    const unsigned char *src = source;

    if (count >= 16 && (((unsigned int)src | (unsigned int)dst) & 3) == 0) {
        unsigned int *word_dst = (unsigned int *)dst;
        const unsigned int *word_src = (const unsigned int *)src;

        while (count >= 16) {
            *word_dst++ = *word_src++;
            *word_dst++ = *word_src++;
            *word_dst++ = *word_src++;
            *word_dst++ = *word_src++;
            count -= 16;
        }
        while (count >= 4) {
            *word_dst++ = *word_src++;
            count -= 4;
        }
        dst = (unsigned char *)word_dst;
        src = (const unsigned char *)word_src;
    }
    while (count--)
        *dst++ = *src++;
    return destination;
}

void *memset_like(void *destination, int value, unsigned int count)
{
    unsigned char *dst = destination;
    if (count >= 4 && ((unsigned int)dst & 3) == 0) {
        unsigned int *words = (unsigned int *)dst;
        register unsigned int pattern asm("r0");
        value &= 255;
        pattern = (value << 8) | value;
        pattern |= pattern << 16;
        asm("" : "+r"(count) : "r"(pattern));
        while (count >= 16) {
            *words++ = pattern;
            *words++ = pattern;
            *words++ = pattern;
            *words++ = pattern;
            count -= 16;
        }
        while (count >= 4) {
            *words++ = pattern;
            count -= 4;
        }
        dst = (unsigned char *)words;
    }
    while (count--) *dst++ = value;
    return destination;
}

int func_801B8B00(const char *s1, const char *s2)
{
    if ((((unsigned int)s1 | (unsigned int)s2) & 3) == 0) {
        const unsigned int *a1 = (const unsigned int *)s1;
        const unsigned int *a2 = (const unsigned int *)s2;
        while (*a1 == *a2) {
            if (((*a1 - 0x01010101U) & ~*a1 & 0x80808080U) != 0)
                return 0;
            ++a1;
            ++a2;
        }
        s1 = (const char *)a1;
        s2 = (const char *)a2;
    }
    while (*s1 && *s1 == *s2) {
        ++s1;
        ++s2;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}



unsigned int func_801B8C2C(const char *str)
{
    const char *start = str;
    if (((unsigned int)str & 3) == 0) {
        const unsigned int *aligned = (const unsigned int *)str;
        while (((*aligned - 0x01010101U) & ~*aligned & 0x80808080U) == 0)
            ++aligned;
        str = (const char *)aligned;
    }
    while (*str)
        ++str;
    return str - start;
}

int func_801B8C98(unsigned char *digits, int count)
{
    if (count > 0 && (signed char)digits[--count] > '4') {
        do {
            digits[count] = '0';
        } while (--count > 0 && digits[count] == '9');
        if (digits[count] == '9')
            return 0;
        digits[count]++;
    }
    return 1;
}

void func_801B8CF4(unsigned char *s)
{
    int end = 0;
    int start;
    while (s[end])
        ++end;
    start = 0;
    --end;
    while (start < end) {
        unsigned char last = s[end];
        unsigned char first = s[start];
        s[start] = last;
        s[end] = first;
        ++start;
        --end;
    }
}

extern unsigned char lbl_8024AFE8[];
extern void func_801B8CF4(unsigned char *s);

void func_801B8D40(unsigned int value, unsigned char *out, unsigned int base)
{
    unsigned int negative = value >> 31;
    int count;
    if (negative && base == 10)
        value = -value;
    count = 0;
    do {
        out[count++] = lbl_8024AFE8[value % base];
        value /= base;
    } while (value);
    if (negative)
        out[count++] = '-';
    out[count] = 0;
    func_801B8CF4(out);
}

extern unsigned char lbl_8020E170[];
extern unsigned char lbl_8020E174[];
extern unsigned char lbl_8020E17C[];
extern unsigned char lbl_8020E180[];
extern unsigned char lbl_80316BA0[];
extern double func_801B7218(double);
extern double fn_801F5620(double, double);
extern int func_801B8C98(unsigned char *, int);
extern void func_801B8D40(unsigned int, unsigned char *, unsigned int);

unsigned char *func_801B8DBC(double value, int precision, int format, int trim)
{
    union { double d; struct { int hi, lo; } words; } bits;
    unsigned char *out;
    int digits;
    int requested;
    int exponent, last, count, digit;
    double integer, epsilon;

    /* Keep argument copies before examining the binary64 representation. */
    asm("" : : "r"(precision), "r"(format), "f"(value));
    bits.d = value;
    digits = bits.words.hi & (int)0xffff0000;
    /* Keep the switch pivot load after the high-word mask. */
    asm("" : : "r"(digits));
    switch (digits) {
    case 0x7ff00000: return lbl_8020E170;
    case (int)0xfff00000: return lbl_8020E174;
    case 0x7ff80000:
    case 0x7ffc0000:
    case (int)0xfffc0000: return lbl_8020E17C;
    case (int)0xfff80000: return lbl_8020E180;
    }
    requested = precision;
    digits = 0;
    if (value < 0.0) {
        lbl_80316BA0[0] = '-';
        out = lbl_80316BA0 + 1;
        value = -value;
    } else {
        out = lbl_80316BA0;
    }
    if (value >= 1.0) {
        integer = func_801B7218(value);
        value -= integer;
        do {
            digit = (int)fn_801F5620(integer, 10.0);
            out[digits++] = digit + '0';
            integer -= digit;
            integer /= 10.0;
        } while (integer >= 1.0);
        {
            int start = 0;
            int end = digits - 1;
            while (start < end) {
                unsigned char temp = out[end];
                unsigned char first = out[start];
                out[start] = temp;
                out[end] = first;
                ++start;
                --end;
            }
        }
    }
    exponent = digits;
    if (exponent == 0) {
        if (format != 'f') {
            if (value != 0.0) {
                value *= 10.0;
                while (value < 1.0 && exponent > -1021) {
                    value *= 10.0;
                    --exponent;
                }
                --exponent;
            }
            if (value >= 1.0) {
                value /= 10.0;
                requested = precision + 1;
            }
        } else {
            out[digits++] = '0';
        }
    }
    if (exponent < 0) last = requested;
    else if (format == 'f') last = requested + (exponent < 1 ? 1 : exponent);
    else last = requested + 1;
    epsilon = 5.551115123125783e-17;
    for (;;) {
        value *= 10.0;
        digit = (int)value;
        value -= digit;
        epsilon *= 10.0;
        if (digits < last && value >= epsilon && value <= 1.0 - epsilon) {
            out[digits++] = digit + '0';
        } else {
            break;
        }
    }
    if (value >= 0.5) ++digit;
    out[digits++] = digit + '0';
    while (digits <= last) out[digits++] = '0';
    count = last + 1;
    if (!func_801B8C98(out, count)) {
        out[0] = '1';
        last = count;
        ++exponent;
    }
    if (precision) {
        int position;
        if (format == 'f') {
            if (exponent > 0)
                position = exponent;
            else
                position = 1;
        } else {
            position = 1;
        }
        for (digits = last; digits > position; --digits)
            out[digits] = out[digits - 1];
        out[position] = '.';
    } else {
        --last;
    }
    if (trim) {
        while (last && out[last] == '0') --last;
        if (out[last] == '.') --last;
    }
    if (format != 'f') {
        out[++last] = format;
        if (exponent >= 0) {
            out[++last] = '+';
            if (exponent) --exponent;
            if (exponent <= 9) out[++last] = '0';
        } else {
            out[++last] = '-';
            if (exponent > -10) out[++last] = '0';
            exponent = -exponent;
        }
        func_801B8D40(exponent, out + ++last, 10);
    } else {
        out[last + 1] = 0;
    }
    return lbl_80316BA0;
}

extern char lbl_80316C20[];
extern int lbl_80337D38;
extern int lbl_80337D3C;
extern char *lbl_80337D40;
extern int fn_801F5600(int descriptor, const void *data, int size);

int func_801B9294(int descriptor, const char *data, unsigned int size, int flush)
{
    unsigned int i;
    if (flush == 1) {
        int result = fn_801F5600(descriptor, lbl_80316C20, lbl_80337D38);
        lbl_80337D38 = 0;
        lbl_80337D40 = lbl_80316C20;
        return result;
    }
    for (i = 0; i < size; ++i) {
        *lbl_80337D40 = data[i];
        ++lbl_80337D40;
        if (++lbl_80337D38 > lbl_80337D3C) {
            int result = fn_801F5600(descriptor, lbl_80316C20, lbl_80337D3C);
            lbl_80337D40 = lbl_80316C20;
            lbl_80337D38 = 0;
            if (result == 0)
                return 0;
        }
    }
    return i;
}

extern int func_801B9444(struct RuntimeReent *, RuntimeFile *, const char *, RuntimeVaList *);
extern int func_801BA95C();

int func_801B936C(RuntimeFile *stream, const char *format, RuntimeVaList *args)
{
    const char *p;
    for (p = format; *p; ++p) {
        if (*p == '%' && p[1]) {
            struct RuntimeReent *reent = stream->reent;
            for (++p; *p <= '@' && p[1]; ++p)
                ;
            switch (*p) {
            case 'E':
            case 'G':
            case 'L':
            case 'e':
            case 'f':
            case 'g':
                return func_801B9444(reent, stream, format, args);
            }
        }
    }
    return func_801BA95C(stream->reent, stream, format, args);
}

struct RuntimeLocaleInfo;

int func_801B9444(struct RuntimeReent *reent, RuntimeFile *stream,
                  const char *format, RuntimeVaList *ap)
{
    struct FormatFile {
        char *current;
        int read_count;
        int write_count;
        short flags;
        short descriptor;
    };
    struct FormatFile *fp = (struct FormatFile *)stream;
    extern const struct RuntimeLocaleInfo *func_801BBC5C(void);
    extern int func_801BBC80(struct RuntimeReent *, unsigned int *, const char *, unsigned int, int *);
    extern unsigned int lbl_80337D50;
    extern int func_801B9294(int, const char *, unsigned int, int);
    extern void *memcpy() __attribute__((alias("func_801B89C8")));
    extern unsigned int func_801B8C2C(const char *);
    extern void *func_801BBF9C(const void *, int, unsigned int);
    extern unsigned char *func_801B8DBC(double, int, int, int);
    extern double fn_801F59AC(double);
    extern unsigned long long func_801BD180();
    extern unsigned long long func_801BCC9C();
    extern const char lbl_8020E1B8[16], lbl_8020E1C8[16];
    extern const char lbl_8020E1D8[], lbl_8020E1EC[], lbl_8020E1F4[], lbl_8020E208[];
    register char *fmt;
    register int ch;
    register int n, m;
    register char *cp;
    register int flags;
    int ret;
    int width;
    int prec;
    char sign;
    unsigned int wc;
    double number, exponent;
    unsigned long long value;
    enum { OCT, DEC, HEX } base;
    int dprec;
    int realsz;
    int size;
    const char *xdigs;
    /* Retain the inherited Newlib exponent workspace in the local layout. */
    char expstr[7];
    char buf[348];
    char ox[2];
    int state;
    int zeros, trim;
    unsigned int *wcp; int *stp;
    register int zero asm("r0");
    register int default_descriptor asm("r14");

#define ARG(t) (*(t *)({ \
    void *argp; \
    int index = (signed char)ap->gpr; \
    if ((unsigned int)(index + (sizeof(t) > 4 ? 2 : 1)) <= 8) { \
        if (sizeof(t) > 4 && (ap->gpr & 1)) ++ap->gpr; \
        argp = (char *)ap->reg_save_area + (signed char)ap->gpr * 4; \
        ap->gpr += sizeof(t) > 4 ? 2 : 1; \
    } else { \
        if (index <= 7) { argp = ap->overflow_arg_area; ap->gpr = 8; asm("" : : "r"(argp)); } \
        else argp = ap->overflow_arg_area; \
        ap->overflow_arg_area = (char *)argp + (sizeof(t) > 4 ? 8 : 4); \
    } \
    (char *)argp + (sizeof(t) < 4 ? 4 - sizeof(t) : 0); \
}))
#define FARG() (*({ \
    double *argp; \
    if ((signed char)ap->fpr <= 7) { \
        argp = (double *)((char *)ap->reg_save_area + 32 + (signed char)ap->fpr * 8); \
        ++ap->fpr; \
    } else { \
        argp = ap->overflow_arg_area; \
        ap->overflow_arg_area = (char *)argp + 8; \
    } \
    argp; \
}))
#define SARG() ((flags & 0x20) ? ARG(long long) : \
                (flags & 0x10) ? (long long)ARG(long) : \
                (flags & 0x40) ? (long long)ARG(short) : (long long)ARG(int))
#define UARG() ((flags & 0x20) ? ARG(unsigned long long) : \
                (flags & 0x10) ? (unsigned long long)ARG(unsigned long) : \
                (flags & 0x40) ? (unsigned long long)ARG(unsigned short) : (unsigned long long)ARG(unsigned int))
#define PRINT(p, len) { \
    if (fp->flags & 0x200) { \
        memcpy(fp->current, (p), (len)); \
        fp->current += (len); \
    } else { \
        if (*(int *)&fp->flags == 0) fp->descriptor = (__builtin_constant_p(len) && (len) == 16) ? 1 : default_descriptor; \
        func_801B9294(fp->descriptor, (p), (len), 0); \
    } \
}
#define PAD(howmany, pad) { \
    if ((n = (howmany)) > 0) { \
        while (n > 16) { PRINT((pad), 16); n -= 16; } \
        PRINT((pad), n); \
    } \
}

    fmt = (char *)format;
    ret = 0;
    asm("" : "+r"(ret));
    func_801BBC5C();
    default_descriptor = 1;
    asm("" : "+r"(default_descriptor));
    /* Keep entry setup and the two decoder pointers in the original order. */
    zero = 0;
    asm("" : : "r"(zero));
    wcp = &wc;
    stp = &state;
    asm("" : : "r"(wcp), "r"(stp));
    state = zero;
    asm("" : "+r"(stp) : : "memory");
    for (;;) {
        cp = (char *)fmt;
        while ((n = func_801BBC80(lbl_80337D64, wcp, fmt, lbl_80337D50, stp)) > 0) {
            fmt += n;
            if (wc == '%') { --fmt; break; }
        }
        if ((m = fmt - cp) != 0) { PRINT(cp, m); ret += m; }
        if (n <= 0) goto done;
        ++fmt;
        flags = 0;
        dprec = 0;
        width = 0;
        sign = 0;
reset_precision:
        prec = -1;
next:
        ch = (signed char)*fmt++;
reswitch:
        switch (ch) {
        case ' ': if (!sign) sign = ch; goto next;
        case '#': flags |= 1; goto next;
        case '*':
            width = ARG(int);
            if (width >= 0) goto next;
            width = -width;
        case '-': flags |= 4; goto next;
        case '+': sign = ch; goto next;
        case '.':
            ch = (signed char)*fmt++;
            if (ch == '*') {
                n = ARG(int); prec = n;
                if (prec >= -1) goto next;
                goto reset_precision;
            }
            n = 0;
            while ((unsigned int)(ch - '0') <= 9) {
                n = 10 * n + (ch - '0'); ch = (signed char)*fmt++;
            }
            prec = n;
            if (prec < -1) prec = -1;
            goto reswitch;
        case '0': flags |= 0x80; goto next;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            n = 0;
            do { n = 10 * n + (ch - '0'); ch = (signed char)*fmt++; }
            while ((unsigned int)(ch - '0') <= 9);
            width = n;
            goto reswitch;
        case 'L': flags |= 8; goto next;
        case 'h': flags |= 0x40; goto next;
        case 'l':
            if (*fmt != 'l') goto long_flag;
            ++fmt;
        case 'q':
quad:   flags |= 0x20; goto next;
long_flag: flags |= 0x10; goto next;
        case 'c':
            cp = buf; *cp = ARG(char); size = 1; sign = 0; break;
        case 'D': flags |= 0x10;
        case 'd': case 'i':
            value = SARG();
            if ((long long)value < 0) { value = -value; sign = '-'; }
            base = 1; goto number;
        case 'e': case 'E': case 'f': case 'g': case 'G':
            trim = 0;
            if (prec == -1) prec = 6;
            number = FARG();
            if (ch == 'g' || ch == 'G') {
                if (number != 0.0) exponent = fn_801F59AC(number < 0.0 ? -number : number);
                else exponent = 1.0;
                if (exponent < -4.0 || exponent >= prec) ch = ch == 'g' ? 'e' : 'E';
                else ch = 'f';
                trim = 1;
            }
            if (flags & 1) { if (prec == 0) prec = 1; trim = 0; }
            {
                register double conversion_number asm("fr1") = number;
                register int conversion asm("r4") = (signed char)ch;
                asm("" : : "f"(conversion_number), "r"(conversion));
                cp = (char *)func_801B8DBC(conversion_number, prec, conversion, trim);
            }
            size = func_801B8C2C(cp);
            goto formatted;
        case 'n':
            if (flags & 0x20) *ARG(long long *) = ret;
            else if (flags & 0x10) *ARG(long *) = ret;
            else if (flags & 0x40) *ARG(short *) = ret;
            else *ARG(int *) = ret;
            continue;
        case 'O': flags |= 0x10;
        case 'o': value = UARG(); base = 0; goto unsigned_number;
        case 'p':
            value = (unsigned int)ARG(void *);
            xdigs = lbl_8020E1D8;
            flags |= 2; base = 2; ch = 'x'; goto unsigned_number;
        case 's':
            cp = ARG(char *);
            if (!cp) cp = lbl_8020E1EC;
            if (prec >= 0) {
                const char *end = func_801BBF9C(cp, 0, prec);
                if (end) { size = end - cp; if (size > prec) size = prec; }
                else size = prec;
            } else size = func_801B8C2C(cp);
            sign = 0; break;
        case 'U': flags |= 0x10;
        case 'u': value = UARG(); base = 1; goto unsigned_number;
        case 'X': xdigs = lbl_8020E1F4; goto hex;
        case 'x': xdigs = lbl_8020E1D8;
hex:
            value = UARG(); base = 2;
            if ((flags & 1) && value != 0) flags |= 2;
unsigned_number:
            sign = 0;
number:
            dprec = prec;
            if (dprec >= 0) flags &= ~0x80;
            cp = buf + sizeof(buf);
            if (value != 0 || prec != 0) {
                switch (base) {
                case 0:
                    do { *--cp = (value & 7) + '0'; value >>= 3; } while (value);
                    if ((flags & 1) && *cp != '0') *--cp = '0';
                    break;
                case 1:
                    while (value > 9) {
                        *--cp = func_801BD180(value, 10ULL) + '0';
                        value = func_801BCC9C(value, 10ULL);
                    }
                    *--cp = value + '0'; break;
                case 2:
                    do { *--cp = xdigs[value & 15]; value >>= 4; } while (value);
                    break;
                default: cp = lbl_8020E208;
string_length:
                    size = func_801B8C2C(cp); goto formatted;
                }
            }
            size = buf + sizeof(buf) - cp;
            break;
        default:
            if (ch == 0) goto done;
            buf[0] = ch; sign = 0; cp = buf; size = 1; break;
        }
formatted:
        realsz = size;
        if (realsz < dprec) realsz = dprec;
        if (sign) ++realsz;
        else if (flags & 2) realsz += 2;
        zeros = dprec - size;
        if (!(flags & 0x84)) { PAD(width - realsz, lbl_8020E1B8); }
        if (sign) { PRINT(&sign, 1); }
        else if (flags & 2) { ox[0] = '0'; ox[1] = ch; PRINT(ox, 2); }
        if ((flags & 0x84) == 0x80) { PAD(width - realsz, lbl_8020E1C8); }
        PAD(zeros, lbl_8020E1C8);
        PRINT(cp, size);
        if (flags & 4) { PAD(width - realsz, lbl_8020E1B8); }
        ret += realsz >= width ? realsz : width;
    }
done:
    if (!(fp->flags & 0x200)) func_801B9294(fp->descriptor, 0, 0, 1);
    return ret;
#undef ARG
#undef FARG
#undef SARG
#undef UARG
#undef PRINT
#undef PAD
}



int func_801BA95C(struct RuntimeReent *reent, RuntimeFile *stream,
                  const char *format, RuntimeVaList *args)
{
    extern unsigned int lbl_80337D50;
    extern int func_801BBC80(struct RuntimeReent *, unsigned int *, const char *, unsigned int, int *);
    extern int func_801BA884(int, const char *, unsigned int, int);
    extern void *func_801BBF9C(const void *, int, unsigned int);
    extern unsigned int func_801B8C2C(const char *);
    extern const char lbl_8020E248[16], lbl_8020E258[16];
    extern const char lbl_8020E268[], lbl_8020E284[];
    extern char lbl_8020E27C[], lbl_8020E298[];
    extern void *memcpy() __attribute__((alias("func_801B89C8")));
    extern unsigned long long __udivdi3() __attribute__((alias("func_801BCC9C")));
    extern unsigned long long __umoddi3() __attribute__((alias("func_801BD180")));

    register const char *fmt asm("r22");
    int ch, n;
    int m;
    char *cp;
    register int flags asm("r24");
    unsigned long long value;
    unsigned int base;
    int width, prec;
    char sign;
    register int ret asm("r15");
    int dprec;
    register int realsz asm("r25");
    register int size asm("r21");
    const char *xdigs;
    char buf[40];
    char ox[2];
    unsigned int wc;
    int state = 0;
    register int default_descriptor asm("r14");
    register int gpr_limit asm("r18");
#define CURRENT (*(char **)stream)
#define FLAGS (*(short *)((char *)stream + 12))
#define DESCRIPTOR (*(short *)((char *)stream + 14))
#define COMBINED (*(int *)((char *)stream + 12))
#define ARG(T) ARG_IMPL(T,)
#define LARG(T) ARG_IMPL(T,asm(""))
#define ARG_IMPL(T, extra) (*({ T *p; \
    if ((unsigned int)((signed char)args->gpr + (sizeof(T) == 8 ? 2 : 1)) <= 8) { \
        if (sizeof(T) == 8 && (args->gpr & 1)) ++args->gpr; \
        p = (T *)((char *)args->reg_save_area + (signed char)args->gpr * 4); \
        args->gpr += sizeof(T) == 8 ? 2 : 1; \
    } else { \
        if ((signed char)args->gpr < 8) { \
            p = (T *)args->overflow_arg_area; args->gpr = gpr_limit; extra; \
        } else p = (T *)args->overflow_arg_area; \
        args->overflow_arg_area = (char *)p + (sizeof(T) == 8 ? 8 : 4); \
    } p; }))
#define UARG() ((flags & 0x20) ? ARG(unsigned long long) : \
    (flags & 0x10) ? LARG(unsigned long) : \
    (flags & 0x40) ? (unsigned short)ARG(int) : ARG(unsigned int))
#define SARG() ((flags & 0x20) ? ARG(long long) : \
    (flags & 0x10) ? LARG(long) : \
    (flags & 0x40) ? (short)ARG(int) : ARG(int))
#define PRINT(p, len) PRINT_FLAGS(p, len, FLAGS)
#define PRINT_FLAGS(p, len, f) do { \
    if ((f) & 0x200) { \
        __builtin_memcpy(CURRENT, (p), (len)); CURRENT += (len); \
    } else { \
        if (COMBINED == 0) DESCRIPTOR = (__builtin_constant_p(len) && (len) == 16) ? 1 : default_descriptor; \
        func_801BA884(DESCRIPTOR, (p), (len), 0); \
    } \
    asm(""); \
} while (0)
#define PAD(howmany, with) do { \
    if ((n = (howmany)) > 0) { \
        while (n > 16) { PRINT(with, 16); n -= 16; } \
        PRINT(with, n); \
    } \
} while (0)
    fmt = format;
    ret = 0;
    default_descriptor = 1;
    gpr_limit = 8;
    for (;;) {
        cp = (char *)fmt;
        {
            register char *held asm("r26") = cp;
            asm("" : "+r"(held));
            cp = held;
        }
        while ((n = func_801BBC80(lbl_80337D64, &wc, fmt, lbl_80337D50, &state)) > 0) {
            fmt += n;
            if (wc == '%') { --fmt; break; }
        }
        asm volatile("" : : : "r24", "r25", "r27");
        if ((m = fmt - cp) != 0) {
            asm("" : : : "r27", "r25", "r24", "r21");
            PRINT(cp, m);
            ret += m;
        }
        if (n <= 0) goto done;
        ++fmt;
        width = 0;
        sign = '\0';
        flags = 0;
        dprec = 0;
        prec = -1;
    rflag:
        ch = *fmt++;
    reswitch:
        switch (ch) {
        case ' ': if (sign) goto rflag;
        case '+': sign = ch; goto rflag;
        case '#': flags |= 1; goto rflag;
        case '*':
            if ((width = ARG(int)) >= 0) goto rflag;
            width = -width;
        case '-': flags |= 4; goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = ARG(int);
                prec = n;
                if (prec < -1) prec = -1;
                goto rflag;
            }
            n = 0;
            while ((unsigned int)(ch - '0') <= 9) {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            }
            prec = n;
            if (prec < -1) prec = -1;
            goto reswitch;
        case '0': flags |= 0x80; goto rflag;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            } while ((unsigned int)(ch - '0') <= 9);
            width = n;
            goto reswitch;
        case 'h': flags |= 0x40; goto rflag;
        case 'l':
            if (*fmt == 'l') { ++fmt; flags |= 0x20; }
            else flags |= 0x10;
            goto rflag;
        case 'q': flags |= 0x20; goto rflag;
        case 'c':
            cp = buf;
            buf[0] = ARG(int);
            size = 1;
            sign = '\0';
            break;
        case 'D': flags |= 0x10;
        case 'd': case 'i':
            value = SARG();
            if ((long long)value < 0) { value = -value; sign = '-'; }
            base = 1;
            goto number;
        case 'n':
            if (flags & 0x20) *ARG(long long *) = ret;
            else if (flags & 0x10) *LARG(long *) = ret;
            else if (flags & 0x40) *ARG(short *) = ret;
            else *ARG(int *) = ret;
            continue;
        case 'O': flags |= 0x10;
        case 'o': value = UARG(); base = 0; goto nosign;
        case 'p':
            value = (unsigned long)ARG(void *);
            base = 2;
            xdigs = lbl_8020E268;
            flags |= 2;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = ARG(char *)) == 0) cp = lbl_8020E27C;
            if (prec >= 0) {
                char *p = func_801BBF9C(cp, 0, prec);
                if (p) { size = p - cp; if (size > prec) size = prec; }
                else size = prec;
            } else size = func_801B8C2C(cp);
            sign = '\0';
            break;
        case 'U': flags |= 0x10;
        case 'u': value = UARG(); base = 1; goto nosign;
        case 'X': xdigs = lbl_8020E284; goto hex;
        case 'x': xdigs = lbl_8020E268;
        hex:
            value = UARG(); base = 2;
            if ((flags & 1) && value != 0) flags |= 2;
        nosign:
            sign = '\0';
        number:
            dprec = prec;
            if (dprec >= 0) flags &= ~0x80;
            cp = buf + sizeof(buf);
            if (value != 0 || prec != 0) {
                switch (base) {
                case 0:
                    do { *--cp = (value & 7) + '0'; value >>= 3; } while (value);
                    if ((flags & 1) && *cp != '0') *--cp = '0';
                    break;
                case 1:
                    while (value > 9) {
                        *--cp = (value % 10) + '0';
                        value /= 10;
                    }
                    *--cp = value + '0';
                    break;
                case 2:
                    do { *--cp = xdigs[value & 15]; value >>= 4; } while (value);
                    break;
                default:
                    cp = lbl_8020E298;
                    size = func_801B8C2C(cp);
                    goto output;
                }
            }
            { register int diff asm("r9") = buf - cp; size = diff + sizeof(buf); }
            break;
        default:
            if (ch == 0) goto done;
            cp = buf;
            buf[0] = ch;
            size = 1;
            sign = '\0';
            break;
        }
    output:
        { register int held asm("r27") = ch; asm("" : "+r"(held)); ch = held; }
        { register char *held asm("r26") = cp; asm("" : "+r"(held)); cp = held; }
        realsz = size;
        if (realsz < dprec) realsz = dprec;
        if (sign) ++realsz;
        else if (flags & 2) realsz += 2;
        if (!(flags & 0x84)) PAD(width - realsz, lbl_8020E248);
        asm("" : : : "memory");
        if (sign) {
            if (FLAGS & 0x200) {
                __builtin_memcpy(CURRENT, &sign, 1);
                CURRENT += 1;
            } else {
                if (COMBINED == 0) DESCRIPTOR = default_descriptor;
                func_801BA884(DESCRIPTOR, &sign, 1, 0);
            }
        } else if (flags & 2) {
            unsigned short prefix_flags = FLAGS;
            asm("" : : "r"(prefix_flags));
            ox[0] = '0'; ox[1] = ch;
            PRINT_FLAGS(ox, 2, prefix_flags);
        }
        if ((flags & 0x84) == 0x80) PAD(width - realsz, lbl_8020E258);
        PAD(dprec - size, lbl_8020E258);
        PRINT(cp, size);
        if (flags & 4) PAD(width - realsz, lbl_8020E248);
        { register int count asm("r0") = realsz;
            asm("" : "+r"(count));
            if (count < width) count = width;
            ret += count; }
    }
 done:
    if (!(FLAGS & 0x200)) func_801BA884(DESCRIPTOR, 0, 0, 1);
    return ret;
#undef CURRENT
#undef FLAGS
#undef DESCRIPTOR
#undef COMBINED
#undef ARG_IMPL
#undef LARG
#undef ARG
#undef SARG
#undef UARG
#undef PRINT_FLAGS
#undef PRINT
#undef PAD
}

struct RuntimeReent;

struct RuntimeLocaleInfo;

extern const struct RuntimeLocaleInfo lbl_8020E2B4;

const struct RuntimeLocaleInfo *func_801BBC50(struct RuntimeReent *reent)
{
    return &lbl_8020E2B4;
}

extern struct RuntimeReent *lbl_80337D64;
extern const struct RuntimeLocaleInfo *func_801BBC50(struct RuntimeReent *reent);

const struct RuntimeLocaleInfo *func_801BBC5C(void) {
    return func_801BBC50(lbl_80337D64);
}

extern unsigned int func_801B8C2C(const char *str);

extern int func_801B8B00(const char *s1, const char *s2);

extern const char lbl_8020E30C[];

extern const char lbl_8020E314[];

extern const char lbl_8020E31C[];

extern const unsigned int lbl_8024B4C4[][9];

extern const unsigned int lbl_8024B314[][9];

int func_801BBC80(struct RuntimeReent *reent, unsigned int *pwc,
                  const char *s, unsigned int n, int *state)
{
    unsigned int dummy;
    const unsigned char *t = (const unsigned char *)s;
    if (pwc == 0)
        pwc = &dummy;
    if (s != 0 && n == 0)
        return -1;
    if (*(char **)((char *)reent + 0x34) != 0 &&
        func_801B8C2C(*(char **)((char *)reent + 0x34)) > 1) {
        if (func_801B8B00(*(char **)((char *)reent + 0x34), lbl_8020E30C) == 0) {
            int ch = *t;
            if (s == 0)
                return 0;
            if ((ch >= 0x81 && ch <= 0x9f) || (ch >= 0xe0 && ch <= 0xef)) {
                int ch2 = t[1];
                if (n <= 1)
                    return -1;
                if ((ch2 >= 0x40 && ch2 <= 0x7e) || (ch2 >= 0x80 && ch2 <= 0xfc)) {
                    *pwc = (ch << 8) + ch2;
                    return 2;
                }
                return -1;
            }
        } else if (func_801B8B00(*(char **)((char *)reent + 0x34), lbl_8020E314) == 0) {
            int ch = *t;
            if (s == 0)
                return 0;
            if (ch >= 0xa1 && ch <= 0xfe) {
                int ch2 = t[1];
                if (n <= 1)
                    return -1;
                if (ch2 >= 0xa1 && ch2 <= 0xfe) {
                    *pwc = (ch << 8) + ch2;
                    return 2;
                }
                return -1;
            }
        } else if (func_801B8B00(*(char **)((char *)reent + 0x34), lbl_8020E31C) == 0) {
            unsigned int current;
            unsigned int i;
            const unsigned char *ptr;
            if (s == 0) {
                *state = 0;
                return 1;
            }
            current = *state != 0 ? 3 : 0;
            ptr = t;
            for (i = 0; i < n; ++i) {
                unsigned int type;
                unsigned int action;
                int ch = t[i];
                switch (ch) {
                case 0x1b: type = 0; break;
                case '$': type = 1; break;
                case '@': type = 3; break;
                case '(': type = 2; break;
                case 'B': type = 4; break;
                case 'J': type = 5; break;
                case 0: type = 6; break;
                default:
                    if (ch >= 0x21 && ch <= 0x7e)
                        type = 7;
                    else
                        type = 8;
                    break;
                }
                action = lbl_8024B4C4[current][type];
                current = lbl_8024B314[current][type];
                switch (action) {
                case 6:
                    *state = 0;
                    *pwc = 0;
                    return i;
                case 0:
                    *state = 0;
                    *pwc = *ptr;
                    return i + 1;
                case 1:
                    *state = 0;
                    *pwc = (*ptr << 8) + ptr[1];
                    return i + 1;
                case 2:
                    *state = 1;
                    *pwc = (*ptr << 8) + ptr[1];
                    return ptr - t + 2;
                case 3:
                case 4:
                    ptr = t + i + 1;
                    break;
                case 5:
                    break;
                case 7:
                default:
                    return -1;
                }
            }
            return -1;
        }
    }
    if (s == 0)
        return 0;
    *pwc = *t;
    if (*t == 0)
        return 0;
    return 1;
}

void *func_801BBF9C(const void *src, int value, unsigned int count)
{
    const unsigned char *p = src;
    unsigned char c = value;
    if (count > 3 && ((unsigned int)p & 3) == 0) {
        const unsigned int *words = (const unsigned int *)p;
        unsigned int mask = 0;
        int i;
        for (i = 0; i < 4; ++i)
            mask = (mask << 8) + c;
        while (count > 3) {
            unsigned int x = *words ^ mask;
            if (((x - 0x01010101U) & ~x & 0x80808080U) != 0) {
                p = (const unsigned char *)words;
                for (i = 0; i < 4; ++i) {
                    if (*p == c)
                        return (void *)p;
                    ++p;
                }
            }
            count -= 4;
            ++words;
        }
        p = (const unsigned char *)words;
    }
    while (count--) {
        if (*p == c)
            return (void *)p;
        ++p;
    }
    return 0;
}

extern void (*lbl_801F6B60[])(void);

void func_801BC05C(void)
{
    unsigned int count = (unsigned int)lbl_801F6B60[0];
    void (**entry)(void);

    if (count == (unsigned int)-1) {
        for (count = 0; lbl_801F6B60[count + 1] != 0; ++count)
            ;
    }
    {
        register unsigned int remaining asm("r0") = count;
        if (remaining) {
            entry = lbl_801F6B60 + remaining;
            do {
                (*entry--)();
            } while (entry != lbl_801F6B60);
        }
    }
}

extern int lbl_80316D20[8];
extern void func_801BC05C(void);

void func_801BC0EC(void)
{
    if (lbl_80316D20[0] == 0) {
        lbl_80316D20[0] = 1;
        func_801BC05C();
    }
}

unsigned long long func_801BC124(unsigned long long value, int shift)
{
    typedef union {
        unsigned long long value;
        struct { unsigned int high, low; } words;
    } RuntimeDoubleWord;

    RuntimeDoubleWord input, output;
    int remaining;
    input.value = value;
    if (shift == 0) return value;
    remaining = 32 - shift;
    if (remaining <= 0) {
        output.words.low = 0;
        output.words.high = input.words.low << -remaining;
    } else {
        unsigned int carry = input.words.low >> remaining;
        output.words.low = input.words.low << shift;
        output.words.high = (input.words.high << shift) | carry;
    }
    return output.value;
}

long long func_801BC164(long long value, int count)
{
    union {
        long long value;
        struct { int high, low; } words;
    } input, result;
    int remaining;

    if (count == 0)
        return value;
    input.value = value;
    remaining = 32 - count;
    if (remaining <= 0) {
        result.words.high = input.words.high >> 31;
        result.words.low = input.words.high >> -remaining;
    } else {
        unsigned int carry = (unsigned int)input.words.high << remaining;
        result.words.high = input.words.high >> count;
        result.words.low = ((unsigned int)input.words.low >> count) | carry;
    }
    return result.value;
}

extern const unsigned char lbl_8033916C[] __attribute__((section(".sdata2")));

long long func_801BC1A4(long long u, long long v)
{
    /*
     * Signed double-word division, adapted from GCC 2.95 libgcc2.c and the
     * generic C primitives in longlong.h. Inline helpers stay local so their
     * intermediate word operations preserve the original compiler ABI.
     *
     * Copyright (C) 1989, 1991, 1992, 1994-1999 Free Software Foundation, Inc.
     * This code is free software under GNU GPL version 2 or (at your option)
     * any later version, without any warranty, including MERCHANTABILITY or
     * FITNESS FOR A PARTICULAR PURPOSE. See the GNU GPL for details.
     * As a special exception, linking this library with other files, some of
     * which are compiled with GCC, does not by itself cause the resulting
     * executable to be covered by the GNU GPL. Other reasons may still apply.
     * Upstream: https://github.com/gcc-mirror/gcc/tree/releases/gcc-2.95/gcc
     */
    typedef int SItype;
    typedef unsigned int USItype;
    typedef long long DItype;
    typedef unsigned long long UDItype;
    typedef int word_type;
    typedef union
    {
        struct { SItype high, low; } s;
        DItype ll;
    } DIunion;
    inline DItype negate_words(DItype u)
    {
        DIunion w;
        DIunion uu;
        uu.ll = u;
        w.s.low = -(USItype)uu.s.low;
        w.s.high = -(USItype)uu.s.high - ((USItype) w.s.low > 0);
        return w.ll;
    }
    inline UDItype divide_unsigned(UDItype n, UDItype d, UDItype *rp)
    {
        DIunion ww;
        DIunion nn, dd;
        DIunion rr;
        USItype d0, d1, n0, n1, n2;
        USItype q0, q1;
        USItype b, bm;
        nn.ll = n;
        dd.ll = d;
        d0 = dd.s.low;
        d1 = dd.s.high;
        n0 = nn.s.low;
        n1 = nn.s.high;
        if (d1 == 0)
        {
            if (d0 > n1)
            {
                do
                {
                    USItype __xr = (d0);
                    USItype __a;
                    if (32 <= 32)
                    {
                        __a = __xr < ((USItype)1<<2*8) ? (__xr < ((USItype)1<<8) ? 0 : 8) : (__xr < ((USItype)1<<3*8) ? 2*8 : 3*8);
                    }
                    else
                    {
                        for (__a = 32 - 8; __a > 0; __a -= 8) if (((__xr >> __a) & 0xff) != 0) break;
                    }
                    (bm) = 32 - (lbl_8033916C[__xr >> __a] + __a);
                }
                while (0);
                if (bm != 0)
                {
                    d0 = d0 << bm;
                    n1 = (n1 << bm) | (n0 >> (32 - bm));
                    n0 = n0 << bm;
                }
                do
                {
                    USItype __d1, __d0, __q1, __q0;
                    USItype __r1, __r0, __m;
                    __d1 = ((USItype)(d0) / (1U << 16));
                    __d0 = ((USItype)(d0) % (1U << 16));
                    __r1 = (n1) % __d1;
                    __q1 = (n1) / __d1;
                    __m = (USItype) __q1 * __d0;
                    __r1 = __r1 * (1U << 16) | ((USItype)(n0) / (1U << 16));
                    if (__r1 < __m)
                    {
                        __q1--, __r1 += (d0);
                        if (__r1 >= (d0))
                            if (__r1 < __m)
                                __q1--, __r1 += (d0);
                    }
                    __r1 -= __m;
                    __r0 = __r1 % __d1;
                    __q0 = __r1 / __d1;
                    __m = (USItype) __q0 * __d0;
                    __r0 = __r0 * (1U << 16) | ((USItype)(n0) % (1U << 16));
                    if (__r0 < __m)
                    {
                        __q0--, __r0 += (d0);
                        if (__r0 >= (d0))
                            if (__r0 < __m)
                                __q0--, __r0 += (d0);
                    }
                    __r0 -= __m;
                    (q0) = (USItype) __q1 * (1U << 16) | __q0;
                    (n0) = __r0;
                }
                while (0);
                q1 = 0;
            }
            else
            {
                if (d0 == 0)
                    d0 = 1 / d0;
                do
                {
                    USItype __xr = (d0);
                    USItype __a;
                    if (32 <= 32)
                    {
                        __a = __xr < ((USItype)1<<2*8) ? (__xr < ((USItype)1<<8) ? 0 : 8) : (__xr < ((USItype)1<<3*8) ? 2*8 : 3*8);
                    }
                    else
                    {
                        for (__a = 32 - 8; __a > 0; __a -= 8) if (((__xr >> __a) & 0xff) != 0) break;
                    }
                    (bm) = 32 - (lbl_8033916C[__xr >> __a] + __a);
                }
                while (0);
                if (bm == 0)
                {
                    n1 -= d0;
                    q1 = 1;
                }
                else
                {
                    b = 32 - bm;
                    d0 = d0 << bm;
                    n2 = n1 >> b;
                    n1 = (n1 << bm) | (n0 >> b);
                    n0 = n0 << bm;
                    do
                    {
                        USItype __d1, __d0, __q1, __q0;
                        USItype __r1, __r0, __m;
                        __d1 = ((USItype)(d0) / (1U << 16));
                        __d0 = ((USItype)(d0) % (1U << 16));
                        __r1 = (n2) % __d1;
                        __q1 = (n2) / __d1;
                        __m = (USItype) __q1 * __d0;
                        __r1 = __r1 * (1U << 16) | ((USItype)(n1) / (1U << 16));
                        if (__r1 < __m)
                        {
                            __q1--, __r1 += (d0);
                            if (__r1 >= (d0))
                                if (__r1 < __m)
                                    __q1--, __r1 += (d0);
                        }
                        __r1 -= __m;
                        __r0 = __r1 % __d1;
                        __q0 = __r1 / __d1;
                        __m = (USItype) __q0 * __d0;
                        __r0 = __r0 * (1U << 16) | ((USItype)(n1) % (1U << 16));
                        if (__r0 < __m)
                        {
                            __q0--, __r0 += (d0);
                            if (__r0 >= (d0))
                                if (__r0 < __m)
                                    __q0--, __r0 += (d0);
                        }
                        __r0 -= __m;
                        (q1) = (USItype) __q1 * (1U << 16) | __q0;
                        (n1) = __r0;
                    }
                    while (0);
                }
                do
                {
                    USItype __d1, __d0, __q1, __q0;
                    USItype __r1, __r0, __m;
                    __d1 = ((USItype)(d0) / (1U << 16));
                    __d0 = ((USItype)(d0) % (1U << 16));
                    __r1 = (n1) % __d1;
                    __q1 = (n1) / __d1;
                    __m = (USItype) __q1 * __d0;
                    __r1 = __r1 * (1U << 16) | ((USItype)(n0) / (1U << 16));
                    if (__r1 < __m)
                    {
                        __q1--, __r1 += (d0);
                        if (__r1 >= (d0))
                            if (__r1 < __m)
                                __q1--, __r1 += (d0);
                    }
                    __r1 -= __m;
                    __r0 = __r1 % __d1;
                    __q0 = __r1 / __d1;
                    __m = (USItype) __q0 * __d0;
                    __r0 = __r0 * (1U << 16) | ((USItype)(n0) % (1U << 16));
                    if (__r0 < __m)
                    {
                        __q0--, __r0 += (d0);
                        if (__r0 >= (d0))
                            if (__r0 < __m)
                                __q0--, __r0 += (d0);
                    }
                    __r0 -= __m;
                    (q0) = (USItype) __q1 * (1U << 16) | __q0;
                    (n0) = __r0;
                }
                while (0);
            }
            if (rp != 0)
            {
                rr.s.low = n0 >> bm;
                rr.s.high = 0;
                *rp = rr.ll;
            }
        }
        else
        {
            if (d1 > n1)
            {
                q0 = 0;
                q1 = 0;
                if (rp != 0)
                {
                    rr.s.low = n0;
                    rr.s.high = n1;
                    *rp = rr.ll;
                }
            }
            else
            {
                do
                {
                    USItype __xr = (d1);
                    USItype __a;
                    if (32 <= 32)
                    {
                        __a = __xr < ((USItype)1<<2*8) ? (__xr < ((USItype)1<<8) ? 0 : 8) : (__xr < ((USItype)1<<3*8) ? 2*8 : 3*8);
                    }
                    else
                    {
                        for (__a = 32 - 8; __a > 0; __a -= 8) if (((__xr >> __a) & 0xff) != 0) break;
                    }
                    (bm) = 32 - (lbl_8033916C[__xr >> __a] + __a);
                }
                while (0);
                if (bm == 0)
                {
                    if (n1 > d1 || n0 >= d0)
                    {
                        q0 = 1;
                        do
                        {
                            USItype __x;
                            __x = (n0) - (d0);
                            (n1) = (n1) - (d1) - (__x > (n0));
                            (n0) = __x;
                        }
                        while (0);
                    }
                    else
                    q0 = 0;
                    q1 = 0;
                    if (rp != 0)
                    {
                        rr.s.low = n0;
                        rr.s.high = n1;
                        *rp = rr.ll;
                    }
                }
                else
                {
                    USItype m1, m0;
                    b = 32 - bm;
                    d1 = (d1 << bm) | (d0 >> b);
                    d0 = d0 << bm;
                    n2 = n1 >> b;
                    n1 = (n1 << bm) | (n0 >> b);
                    n0 = n0 << bm;
                    do
                    {
                        USItype __d1, __d0, __q1, __q0;
                        USItype __r1, __r0, __m;
                        __d1 = ((USItype)(d1) / (1U << 16));
                        __d0 = ((USItype)(d1) % (1U << 16));
                        __r1 = (n2) % __d1;
                        __q1 = (n2) / __d1;
                        __m = (USItype) __q1 * __d0;
                        __r1 = __r1 * (1U << 16) | ((USItype)(n1) / (1U << 16));
                        if (__r1 < __m)
                        {
                            __q1--, __r1 += (d1);
                            if (__r1 >= (d1))
                                if (__r1 < __m)
                                    __q1--, __r1 += (d1);
                        }
                        __r1 -= __m;
                        __r0 = __r1 % __d1;
                        __q0 = __r1 / __d1;
                        __m = (USItype) __q0 * __d0;
                        __r0 = __r0 * (1U << 16) | ((USItype)(n1) % (1U << 16));
                        if (__r0 < __m)
                        {
                            __q0--, __r0 += (d1);
                            if (__r0 >= (d1))
                                if (__r0 < __m)
                                    __q0--, __r0 += (d1);
                        }
                        __r0 -= __m;
                        (q0) = (USItype) __q1 * (1U << 16) | __q0;
                        (n1) = __r0;
                    }
                    while (0);
                    do
                    {
                        USItype __x0, __x1, __x2, __x3;
                        USItype __ul, __vl, __uh, __vh;
                        __ul = ((USItype)(q0) % (1U << 16));
                        __uh = ((USItype)(q0) / (1U << 16));
                        __vl = ((USItype)(d0) % (1U << 16));
                        __vh = ((USItype)(d0) / (1U << 16));
                        __x0 = (USItype) __ul * __vl;
                        __x1 = (USItype) __ul * __vh;
                        __x2 = (USItype) __uh * __vl;
                        __x3 = (USItype) __uh * __vh;
                        __x1 += ((USItype)(__x0) / (1U << 16));
                        __x1 += __x2;
                        if (__x1 < __x2) __x3 += (1U << 16);
                        (m1) = __x3 + ((USItype)(__x1) / (1U << 16));
                        (m0) = ((USItype)(__x1) % (1U << 16)) * (1U << 16) + ((USItype)(__x0) % (1U << 16));
                    }
                    while (0);
                    if (m1 > n1 || (m1 == n1 && m0 > n0))
                    {
                        q0--;
                        do
                        {
                            USItype __x;
                            __x = (m0) - (d0);
                            (m1) = (m1) - (d1) - (__x > (m0));
                            (m0) = __x;
                        }
                        while (0);
                    }
                    q1 = 0;
                    if (rp != 0)
                    {
                        do
                        {
                            USItype __x;
                            __x = (n0) - (m0);
                            (n1) = (n1) - (m1) - (__x > (n0));
                            (n0) = __x;
                        }
                        while (0);
                        rr.s.low = (n1 << b) | (n0 >> bm);
                        rr.s.high = n1 >> bm;
                        *rp = rr.ll;
                    }
                }
            }
        }
        ww.s.low = q0;
        ww.s.high = q1;
        return ww.ll;
    }
    word_type c = 0;
    DIunion uu, vv;
    DItype w;
    uu.ll = u;
    vv.ll = v;
    if (uu.s.high < 0) {
        c = ~c;
        uu.ll = negate_words(uu.ll);
    }
    if (vv.s.high < 0) {
        c = ~c;
        vv.ll = negate_words(vv.ll);
    }
    w = divide_unsigned(uu.ll, vv.ll, (UDItype *) 0);
    if (c)
        w = negate_words(w);
    return w;
}

unsigned long long func_801BC728(unsigned long long value, int shift)
{
    union { unsigned long long value; struct { unsigned int high, low; } words; } input, output;
    int complement;
    if (shift == 0)
        return value;
    input.value = value;
    complement = 32 - shift;
    if (complement <= 0) {
        output.words.high = 0;
        output.words.low = input.words.high >> -complement;
    } else {
        unsigned int carry = input.words.high << complement;
        output.words.high = input.words.high >> shift;
        output.words.low = (input.words.low >> shift) | carry;
    }
    return output.value;
}

extern const unsigned char lbl_8033926C[256] __attribute__((section(".sdata2")));

long long func_801BC768(long long u, long long v)
{
    /* Signed remainder with normalized base-65536 unsigned division.
     * Local inline helpers retain the original ABI-support source shape and
     * introduce no additional exported or out-of-line functions.
     *
     * Adapted from GCC 2.95.3 libgcc2.c and generic longlong.h operations.
     */
    /* Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

    This file is part of GNU CC.

    GNU CC is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2, or (at your option)
    any later version.

    GNU CC is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with GNU CC; see the file COPYING.  If not, write to
    the Free Software Foundation, 59 Temple Place - Suite 330,
    Boston, MA 02111-1307, USA.  */

    /* As a special exception, if you link this library with other files,
       some of which are compiled with GCC, to produce an executable,
       this library does not by itself cause the resulting executable
       to be covered by the GNU General Public License.
       This exception does not however invalidate any other reasons why
       the executable file might be covered by the GNU General Public License.  */
    /* Generic multiword arithmetic operations from longlong.h:
       Copyright (C) 1991, 92, 94, 95, 96, 1997, 1998
       Free Software Foundation, Inc.  GNU GPL version 2 or later. */

    typedef int SItype;
    typedef unsigned int USItype;
    typedef long long DItype;
    typedef unsigned long long UDItype;
    typedef int word_type;
    struct DIstruct {SItype high, low;};
    typedef union {struct DIstruct s; DItype ll;} DIunion;
    inline DItype __negdi2(DItype u)
    {
        DIunion w;
        DIunion uu;
        uu.ll = u;
        w.s.low = -uu.s.low;
        w.s.high = -uu.s.high - ((USItype) w.s.low > 0);
        return w.ll;
    }
    inline UDItype __udivmoddi4(UDItype n, UDItype d, UDItype *rp)
    {
        DIunion ww;
        DIunion nn, dd;
        DIunion rr;
        USItype d0, d1, n0, n1, n2;
        USItype q0, q1;
        USItype b, bm;
        nn.ll = n;
        dd.ll = d;
        d0 = dd.s.low;
        d1 = dd.s.high;
        n0 = nn.s.low;
        n1 = nn.s.high;
        if (d1 == 0)
        {
            if (d0 > n1)
            {
                do {
                    USItype __xr = (d0);
                    USItype __a;
                    __a = __xr < 65536U ? (__xr < 256U ? 0 : 8) : (__xr < 16777216U ? 16 : 24);
                    (bm) = 32 - (lbl_8033926C[__xr >> __a] + __a);
                }
                while (0);
                if (bm != 0)
                {
                    d0 = d0 << bm;
                    n1 = (n1 << bm) | (n0 >> (32 - bm));
                    n0 = n0 << bm;
                }
                do {
                    USItype __d1, __d0, __q1, __q0;
                    USItype __r1, __r0, __m;
                    __d1 = ((USItype) (d0) / 65536L);
                    __d0 = ((USItype) (d0) % 65536L);
                    __r1 = (n1) % __d1;
                    __q1 = (n1) / __d1;
                    __m = (USItype) __q1 * __d0;
                    __r1 = __r1 * 65536L | ((USItype) (n0) / 65536L);
                    if (__r1 < __m) {
                        __q1--, __r1 += (d0);
                        if (__r1 >= (d0)) if (__r1 < __m) __q1--, __r1 += (d0);
                    }
                    __r1 -= __m;
                    __r0 = __r1 % __d1;
                    __q0 = __r1 / __d1;
                    __m = (USItype) __q0 * __d0;
                    __r0 = __r0 * 65536L | ((USItype) (n0) % 65536L);
                    if (__r0 < __m) {
                        __q0--, __r0 += (d0);
                        if (__r0 >= (d0)) if (__r0 < __m) __q0--, __r0 += (d0);
                    }
                    __r0 -= __m;
                    (q0) = (USItype) __q1 * 65536L | __q0;
                    (n0) = __r0;
                }
                while (0);
                q1 = 0;
            }
            else
            {
                if (d0 == 0)
                    d0 = 1 / d0;
                do {
                    USItype __xr = (d0);
                    USItype __a;
                    __a = __xr < 65536U ? (__xr < 256U ? 0 : 8) : (__xr < 16777216U ? 16 : 24);
                    (bm) = 32 - (lbl_8033926C[__xr >> __a] + __a);
                }
                while (0);
                if (bm == 0)
                {
                    n1 -= d0;
                    q1 = 1;
                }
                else
                {
                    b = 32 - bm;
                    d0 = d0 << bm;
                    n2 = n1 >> b;
                    n1 = (n1 << bm) | (n0 >> b);
                    n0 = n0 << bm;
                    do {
                        USItype __d1, __d0, __q1, __q0;
                        USItype __r1, __r0, __m;
                        __d1 = ((USItype) (d0) / 65536L);
                        __d0 = ((USItype) (d0) % 65536L);
                        __r1 = (n2) % __d1;
                        __q1 = (n2) / __d1;
                        __m = (USItype) __q1 * __d0;
                        __r1 = __r1 * 65536L | ((USItype) (n1) / 65536L);
                        if (__r1 < __m) {
                            __q1--, __r1 += (d0);
                            if (__r1 >= (d0)) if (__r1 < __m) __q1--, __r1 += (d0);
                        }
                        __r1 -= __m;
                        __r0 = __r1 % __d1;
                        __q0 = __r1 / __d1;
                        __m = (USItype) __q0 * __d0;
                        __r0 = __r0 * 65536L | ((USItype) (n1) % 65536L);
                        if (__r0 < __m) {
                            __q0--, __r0 += (d0);
                            if (__r0 >= (d0)) if (__r0 < __m) __q0--, __r0 += (d0);
                        }
                        __r0 -= __m;
                        (q1) = (USItype) __q1 * 65536L | __q0;
                        (n1) = __r0;
                    }
                    while (0);
                }
                do {
                    USItype __d1, __d0, __q1, __q0;
                    USItype __r1, __r0, __m;
                    __d1 = ((USItype) (d0) / 65536L);
                    __d0 = ((USItype) (d0) % 65536L);
                    __r1 = (n1) % __d1;
                    __q1 = (n1) / __d1;
                    __m = (USItype) __q1 * __d0;
                    __r1 = __r1 * 65536L | ((USItype) (n0) / 65536L);
                    if (__r1 < __m) {
                        __q1--, __r1 += (d0);
                        if (__r1 >= (d0)) if (__r1 < __m) __q1--, __r1 += (d0);
                    }
                    __r1 -= __m;
                    __r0 = __r1 % __d1;
                    __q0 = __r1 / __d1;
                    __m = (USItype) __q0 * __d0;
                    __r0 = __r0 * 65536L | ((USItype) (n0) % 65536L);
                    if (__r0 < __m) {
                        __q0--, __r0 += (d0);
                        if (__r0 >= (d0)) if (__r0 < __m) __q0--, __r0 += (d0);
                    }
                    __r0 -= __m;
                    (q0) = (USItype) __q1 * 65536L | __q0;
                    (n0) = __r0;
                }
                while (0);
            }
            if (rp != 0)
            {
                rr.s.low = n0 >> bm;
                rr.s.high = 0;
                *rp = rr.ll;
            }
        }
        else
        {
            if (d1 > n1)
            {
                q0 = 0;
                q1 = 0;
                if (rp != 0)
                {
                    rr.s.low = n0;
                    rr.s.high = n1;
                    *rp = rr.ll;
                }
            }
            else
            {
                do {
                    USItype __xr = (d1);
                    USItype __a;
                    __a = __xr < 65536U ? (__xr < 256U ? 0 : 8) : (__xr < 16777216U ? 16 : 24);
                    (bm) = 32 - (lbl_8033926C[__xr >> __a] + __a);
                }
                while (0);
                if (bm == 0)
                {
                    if (n1 > d1 || n0 >= d0)
                    {
                        q0 = 1;
                        do {
                            USItype __x;
                            __x = (n0) - (d0);
                            (n1) = (n1) - (d1) - (__x > (n0));
                            (n0) = __x;
                        } while (0);
                    }
                    else
                        q0 = 0;
                    q1 = 0;
                    if (rp != 0)
                    {
                        rr.s.low = n0;
                        rr.s.high = n1;
                        *rp = rr.ll;
                    }
                }
                else
                {
                    USItype m1, m0;
                    b = 32 - bm;
                    d1 = (d1 << bm) | (d0 >> b);
                    d0 = d0 << bm;
                    n2 = n1 >> b;
                    n1 = (n1 << bm) | (n0 >> b);
                    n0 = n0 << bm;
                    do {
                        USItype __d1, __d0, __q1, __q0;
                        USItype __r1, __r0, __m;
                        __d1 = ((USItype) (d1) / 65536L);
                        __d0 = ((USItype) (d1) % 65536L);
                        __r1 = (n2) % __d1;
                        __q1 = (n2) / __d1;
                        __m = (USItype) __q1 * __d0;
                        __r1 = __r1 * 65536L | ((USItype) (n1) / 65536L);
                        if (__r1 < __m) {
                            __q1--, __r1 += (d1);
                            if (__r1 >= (d1)) if (__r1 < __m) __q1--, __r1 += (d1);
                        }
                        __r1 -= __m;
                        __r0 = __r1 % __d1;
                        __q0 = __r1 / __d1;
                        __m = (USItype) __q0 * __d0;
                        __r0 = __r0 * 65536L | ((USItype) (n1) % 65536L);
                        if (__r0 < __m) {
                            __q0--, __r0 += (d1);
                            if (__r0 >= (d1)) if (__r0 < __m) __q0--, __r0 += (d1);
                        }
                        __r0 -= __m;
                        (q0) = (USItype) __q1 * 65536L | __q0;
                        (n1) = __r0;
                    }
                    while (0);
                    do {
                        USItype __x0, __x1, __x2, __x3;
                        USItype __ul, __vl, __uh, __vh;
                        __ul = ((USItype) (q0) % 65536L);
                        __uh = ((USItype) (q0) / 65536L);
                        __vl = ((USItype) (d0) % 65536L);
                        __vh = ((USItype) (d0) / 65536L);
                        __x0 = (USItype) __ul * __vl;
                        __x1 = (USItype) __ul * __vh;
                        __x2 = (USItype) __uh * __vl;
                        __x3 = (USItype) __uh * __vh;
                        __x1 += ((USItype) (__x0) / 65536L);
                        __x1 += __x2;
                        if (__x1 < __x2) __x3 += 65536L;
                        (m1) = __x3 + ((USItype) (__x1) / 65536L);
                        (m0) = ((USItype) (__x1) % 65536L) * 65536L + ((USItype) (__x0) % 65536L);
                    }
                    while (0);
                    if (m1 > n1 || (m1 == n1 && m0 > n0))
                    {
                        q0--;
                        do {
                            USItype __x;
                            __x = (m0) - (d0);
                            (m1) = (m1) - (d1) - (__x > (m0));
                            (m0) = __x;
                        } while (0);
                    }
                    q1 = 0;
                    if (rp != 0)
                    {
                        do {
                            USItype __x;
                            __x = (n0) - (m0);
                            (n1) = (n1) - (m1) - (__x > (n0));
                            (n0) = __x;
                        } while (0);
                        rr.s.low = (n1 << b) | (n0 >> bm);
                        rr.s.high = n1 >> bm;
                        *rp = rr.ll;
                    }
                }
            }
        }
        ww.s.low = q0;
        ww.s.high = q1;
        return ww.ll;
    }

    word_type c = 0;
    DIunion uu, vv;
    DItype w;
    uu.ll = u;
    vv.ll = v;
    if (uu.s.high < 0)
        c = ~c,
        uu.ll = __negdi2 (uu.ll);
    if (vv.s.high < 0)
        vv.ll = __negdi2 (vv.ll);
    (void) __udivmoddi4 (uu.ll, vv.ll, &w);
    if (c)
        w = __negdi2 (w);
    return w;
}

extern const unsigned char lbl_8033936C[] __attribute__((section(".sdata2")));

unsigned long long func_801BCC9C(unsigned long long numerator,
                               unsigned long long denominator)
{
    union {
        unsigned long long value;
        struct { unsigned int high, low; } words;
    } nn, dd, rr;
    unsigned int d0, d1, n0, n1, n2;
    unsigned int q0, q1;
    unsigned int b, bm;
    nn.value = numerator;
    dd.value = denominator;
    d0 = dd.words.low;
    d1 = dd.words.high;
    n0 = nn.words.low;
    n1 = nn.words.high;
    if (d1 == 0) {
        if (d0 > n1) {
            do {
                unsigned int leading_value = (d0);
                unsigned int leading_shift;
                if (leading_value < 0x10000U)
                    leading_shift = leading_value < 0x100U ? 0 : 8;
                else
                    leading_shift = leading_value < 0x1000000U ? 16 : 24;
                (bm) = 32 - (lbl_8033936C[leading_value >> leading_shift] + leading_shift);
            } while (0);
            if (bm != 0) {
                d0 <<= bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 <<= bm;
            }
            do {
                unsigned int divisor_high, divisor_low, quotient_high, quotient_low;
                unsigned int remainder_high, remainder_low, product;
                divisor_high = ((d0) >> 16);
                divisor_low = ((d0) & 0xffffU);
                remainder_high = (n1) % divisor_high;
                quotient_high = (n1) / divisor_high;
                product = quotient_high * divisor_low;
                remainder_high = remainder_high * 0x10000U | ((n0) >> 16);
                if (remainder_high < product) {
                    quotient_high--;
                    remainder_high += (d0);
                    if (remainder_high >= (d0) && remainder_high < product) {
                        quotient_high--;
                        remainder_high += (d0);
                    }
                }
                remainder_high -= product;
                remainder_low = remainder_high % divisor_high;
                quotient_low = remainder_high / divisor_high;
                product = quotient_low * divisor_low;
                remainder_low = remainder_low * 0x10000U | ((n0) & 0xffffU);
                if (remainder_low < product) {
                    quotient_low--;
                    remainder_low += (d0);
                    if (remainder_low >= (d0) && remainder_low < product) {
                        quotient_low--;
                        remainder_low += (d0);
                    }
                }
                (n0) = remainder_low - product;
                (q0) = quotient_high * 0x10000U | quotient_low;
            } while (0);
            q1 = 0;
        } else {
            if (d0 == 0) {
                /* Retain the original zero-divisor register without emitting code. */
                asm("" : : "r"(d1));
                d0 = 1 / d1;
            }
            do {
                unsigned int leading_value = (d0);
                unsigned int leading_shift;
                if (leading_value < 0x10000U)
                    leading_shift = leading_value < 0x100U ? 0 : 8;
                else
                    leading_shift = leading_value < 0x1000000U ? 16 : 24;
                (bm) = 32 - (lbl_8033936C[leading_value >> leading_shift] + leading_shift);
            } while (0);
            if (bm == 0) {
                n1 -= d0;
                q1 = 1;
            } else {
                b = 32 - bm;
                d0 <<= bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 <<= bm;
                do {
                    unsigned int divisor_high, divisor_low, quotient_high, quotient_low;
                    unsigned int remainder_high, remainder_low, product;
                    divisor_high = ((d0) >> 16);
                    divisor_low = ((d0) & 0xffffU);
                    remainder_high = (n2) % divisor_high;
                    quotient_high = (n2) / divisor_high;
                    product = quotient_high * divisor_low;
                    remainder_high = remainder_high * 0x10000U | ((n1) >> 16);
                    if (remainder_high < product) {
                        quotient_high--;
                        remainder_high += (d0);
                        if (remainder_high >= (d0) && remainder_high < product) {
                            quotient_high--;
                            remainder_high += (d0);
                        }
                    }
                    remainder_high -= product;
                    remainder_low = remainder_high % divisor_high;
                    quotient_low = remainder_high / divisor_high;
                    product = quotient_low * divisor_low;
                    remainder_low = remainder_low * 0x10000U | ((n1) & 0xffffU);
                    if (remainder_low < product) {
                        quotient_low--;
                        remainder_low += (d0);
                        if (remainder_low >= (d0) && remainder_low < product) {
                            quotient_low--;
                            remainder_low += (d0);
                        }
                    }
                    (n1) = remainder_low - product;
                    (q1) = quotient_high * 0x10000U | quotient_low;
                } while (0);
            }
            do {
                unsigned int divisor_high, divisor_low, quotient_high, quotient_low;
                unsigned int remainder_high, remainder_low, product;
                divisor_high = ((d0) >> 16);
                divisor_low = ((d0) & 0xffffU);
                remainder_high = (n1) % divisor_high;
                quotient_high = (n1) / divisor_high;
                product = quotient_high * divisor_low;
                remainder_high = remainder_high * 0x10000U | ((n0) >> 16);
                if (remainder_high < product) {
                    quotient_high--;
                    remainder_high += (d0);
                    if (remainder_high >= (d0) && remainder_high < product) {
                        quotient_high--;
                        remainder_high += (d0);
                    }
                }
                remainder_high -= product;
                remainder_low = remainder_high % divisor_high;
                quotient_low = remainder_high / divisor_high;
                product = quotient_low * divisor_low;
                remainder_low = remainder_low * 0x10000U | ((n0) & 0xffffU);
                if (remainder_low < product) {
                    quotient_low--;
                    remainder_low += (d0);
                    if (remainder_low >= (d0) && remainder_low < product) {
                        quotient_low--;
                        remainder_low += (d0);
                    }
                }
                (n0) = remainder_low - product;
                (q0) = quotient_high * 0x10000U | quotient_low;
            } while (0);
        }
    } else {
        if (d1 > n1) {
            q0 = 0;
            q1 = 0;
        } else {
            do {
                unsigned int leading_value = (d1);
                unsigned int leading_shift;
                if (leading_value < 0x10000U)
                    leading_shift = leading_value < 0x100U ? 0 : 8;
                else
                    leading_shift = leading_value < 0x1000000U ? 16 : 24;
                (bm) = 32 - (lbl_8033936C[leading_value >> leading_shift] + leading_shift);
            } while (0);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) q0 = 1;
                else q0 = 0;
                q1 = 0;
            } else {
                unsigned int m1, m0;
                /* Keep the normalized remainder in the original scratch register. */
                register unsigned int remainder asm("r7");
                b = 32 - bm;
                d1 = (d1 << bm) | (d0 >> b);
                d0 <<= bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 <<= bm;
                do {
                    unsigned int divisor_high, divisor_low, quotient_high, quotient_low;
                    unsigned int remainder_high, remainder_low, product;
                    divisor_high = ((d1) >> 16);
                    divisor_low = ((d1) & 0xffffU);
                    remainder_high = (n2) % divisor_high;
                    quotient_high = (n2) / divisor_high;
                    product = quotient_high * divisor_low;
                    remainder_high = remainder_high * 0x10000U | ((n1) >> 16);
                    if (remainder_high < product) {
                        quotient_high--;
                        remainder_high += (d1);
                        if (remainder_high >= (d1) && remainder_high < product) {
                            quotient_high--;
                            remainder_high += (d1);
                        }
                    }
                    remainder_high -= product;
                    remainder_low = remainder_high % divisor_high;
                    quotient_low = remainder_high / divisor_high;
                    product = quotient_low * divisor_low;
                    remainder_low = remainder_low * 0x10000U | ((n1) & 0xffffU);
                    if (remainder_low < product) {
                        quotient_low--;
                        remainder_low += (d1);
                        if (remainder_low >= (d1) && remainder_low < product) {
                            quotient_low--;
                            remainder_low += (d1);
                        }
                    }
                    (remainder) = remainder_low - product;
                    (q0) = quotient_high * 0x10000U | quotient_low;
                } while (0);
                do {
                    unsigned int u_low, v_low, u_high, v_high;
                    unsigned int product_low, product_cross, product_other, product_high;
                    u_low = ((q0) & 0xffffU);
                    u_high = ((q0) >> 16);
                    v_low = ((d0) & 0xffffU);
                    v_high = ((d0) >> 16);
                    product_low = u_low * v_low;
                    product_cross = u_low * v_high;
                    product_other = u_high * v_low;
                    product_high = u_high * v_high;
                    product_cross += ((product_low) >> 16);
                    product_cross += product_other;
                    if (product_cross < product_other) product_high += 0x10000U;
                    (m1) = product_high + ((product_cross) >> 16);
                    (m0) = product_cross * 0x10000U + ((product_low) & 0xffffU);
                } while (0);
                if (m1 > remainder || (m1 == remainder && m0 > n0)) --q0;
                q1 = 0;
            }
        }
    }
    rr.words.low = q0;
    rr.words.high = q1;
    return rr.value;
}

extern const unsigned char lbl_8033946C[] __attribute__((section(".sdata")));

unsigned long long func_801BD180(unsigned long long u, unsigned long long v)
{
    /* Normalize and reduce two-word unsigned integers in base 65536. */
    typedef unsigned int UW;
    typedef union { unsigned long long ll; struct { UW high, low; } s; } DW;
    DW nn, dd, rr, ww;
    UW d0, d1, n0, n1, n2;
    UW q0, q1;
    UW b, bm;
    unsigned long long *rp = &ww.ll;
#define HI(x) ((x) >> 16)
#define LO(x) ((x) & 65535U)
#define CLZ(count, x) do { \
    UW a, t = (x); \
    if (t < 0x10000U) a = t < 0x100U ? 0 : 8; \
    else a = t < 0x1000000U ? 16 : 24; \
    (count) = 32 - (lbl_8033946C[t >> a] + a); \
} while (0)
#define DIV(q, r, n1_, n0_, d) do { \
    UW dh, dl, qh, ql, rh, rl, m; \
    dh = HI(d); dl = LO(d); \
    rh = (n1_) % dh; qh = (n1_) / dh; \
    m = qh * dl; rh = (rh << 16) | HI(n0_); \
    if (rh < m) { qh--; rh += (d); \
        if (rh >= (d)) if (rh < m) { qh--; rh += (d); } \
    } \
    rh -= m; \
    rl = rh % dh; ql = rh / dh; \
    m = ql * dl; rl = (rl << 16) | LO(n0_); \
    if (rl < m) { ql--; rl += (d); \
        if (rl >= (d)) if (rl < m) { ql--; rl += (d); } \
    } \
    /* Keep the quotient assignment before the remainder output. */ \
    rl -= m; (q) = (qh << 16) | ql; (r) = rl; \
} while (0)
#define SUB(sh, sl, ah, al, bh, bl) do { \
    UW z = (al) - (bl); \
    (sh) = (ah) - (bh) - (z > (al)); \
    (sl) = z; \
} while (0)
#define MUL(ph, pl, a, b) do { \
    UW al, ah, bl, bh, x0, x1, x2, x3; \
    al = LO(a); ah = HI(a); bl = LO(b); bh = HI(b); \
    x0 = al * bl; x1 = al * bh; x2 = ah * bl; x3 = ah * bh; \
    x1 += HI(x0); x1 += x2; \
    if (x1 < x2) x3 += 65536U; \
    (ph) = x3 + HI(x1); (pl) = (x1 << 16) + LO(x0); \
} while (0)
    nn.ll = u; dd.ll = v;
    d0 = dd.s.low; d1 = dd.s.high;
    n0 = nn.s.low; n1 = nn.s.high;
    if (d1 == 0) {
        if (d0 > n1) {
            CLZ(bm, d0);
            if (bm != 0) {
                d0 <<= bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 <<= bm;
            }
            DIV(q0, n0, n1, n0, d0);
            q1 = 0;
        } else {
            if (d0 == 0) d0 = 1 / d0;
            CLZ(bm, d0);
            if (bm == 0) { n1 -= d0; q1 = 1; }
            else {
                b = 32 - bm;
                d0 <<= bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 <<= bm;
                DIV(q1, n1, n2, n1, d0);
            }
            DIV(q0, n0, n1, n0, d0);
        }
        if (rp != 0) {
            rr.s.low = n0 >> bm; rr.s.high = 0;
            *rp = rr.ll;
        }
    } else {
        if (d1 > n1) {
            q0 = 0; q1 = 0;
            if (rp != 0) { rr.s.low = n0; rr.s.high = n1; *rp = rr.ll; }
        } else {
            CLZ(bm, d1);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    SUB(n1, n0, n1, n0, d1, d0);
                } else q0 = 0;
                q1 = 0;
                if (rp != 0) { rr.s.low = n0; rr.s.high = n1; *rp = rr.ll; }
            } else {
                UW m1, m0;
                b = 32 - bm;
                d1 = (d1 << bm) | (d0 >> b);
                d0 <<= bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 <<= bm;
                DIV(q0, n1, n2, n1, d1);
                MUL(m1, m0, q0, d0);
                if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                    q0--;
                    SUB(m1, m0, m1, m0, d1, d0);
                }
                q1 = 0;
                if (rp != 0) {
                    SUB(n1, n0, n1, n0, m1, m0);
                    rr.s.low = (n1 << b) | (n0 >> bm);
                    rr.s.high = n1 >> bm;
                    *rp = rr.ll;
                }
            }
        }
    }
#undef HI
#undef LO
#undef CLZ
#undef DIV
#undef SUB
#undef MUL
    return ww.ll;
}

extern char lbl_80316CA0[128];

extern int lbl_80337D44;

extern int lbl_80337D48;

extern char *lbl_80337D4C;



int func_801BA884(int descriptor, const char *data, unsigned int length, int flush)
{
    unsigned int i;
    if (flush == 1) {
        int result = fn_801F5600(descriptor, lbl_80316CA0, lbl_80337D44);
        lbl_80337D44 = 0;
        lbl_80337D4C = lbl_80316CA0;
        return result;
    }
    for (i = 0; i < length; ++i) {
        *lbl_80337D4C = data[i];
        ++lbl_80337D4C;
        if (++lbl_80337D44 > lbl_80337D48) {
            int result = fn_801F5600(descriptor, lbl_80316CA0, lbl_80337D48);
            lbl_80337D4C = lbl_80316CA0;
            lbl_80337D44 = 0;
            if (result == 0)
                return 0;
        }
    }
    return i;
}

char *func_801B8BA8(char *dst, const char *src)
{
    char *out = dst;
    if ((((unsigned int)src | (unsigned int)dst) & 3) == 0) {
        unsigned int *aligned_out = (unsigned int *)dst;
        const unsigned int *aligned_src = (const unsigned int *)src;
        while (((*aligned_src - 0x01010101U) & ~*aligned_src & 0x80808080U) == 0) {
            *aligned_out++ = *aligned_src++;
        }
        out = (char *)aligned_out;
        src = (const char *)aligned_src;
    }
    while ((*out++ = *src++) != 0)
        ;
    return dst;
}

struct RuntimeExitBlock {
    struct RuntimeExitBlock *next;
    int count;
    void (*callbacks[0])(void);
};




extern void func_801BC720(int status) __attribute__((noreturn));

void func_801B7FBC(int status)
{
    struct RuntimeExitBlock *block;
    int i;
    for (block = lbl_80337D64->exit_blocks; block; block = block->next) {
        for (i = block->count; --i >= 0; )
            block->callbacks[i]();
    }
    if (lbl_80337D64->cleanup)
        lbl_80337D64->cleanup(lbl_80337D64);
    func_801BC720(status);
}
