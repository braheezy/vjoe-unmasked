/* Standalone reconstruction of the three functions in Hudson's debug library.
 * Compile with the movie-decoder profile. For the debug object use -O0 -inline off.
 * Define RETAIL_NAMES to resolve calls against the GVJE08 symbol map.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct {
    u8 dcv, bnm;
} Block;

typedef struct {
    u8 *ptr;
    u32 size, word;
    int shift;
} BitBuffer;

typedef struct {
    u8 before_scan[0x10];
    u16 bibUscan[4];
    u32 imgUscan[4];
    u16 plane_width;
    u8 before_shifts[6];
    u8 h_shift, v_shift;
    u8 before_count[2];
    u8 nblocks_mcb;
    u8 padding[3];
} Plane;

typedef struct {
    Plane pln[3];
    u8 before_aotcd[0x61dc - 3 * sizeof(Plane)];
    BitBuffer aotcd[3];
    u8 before_orientation[0x6260 - 0x61dc - 3 * sizeof(BitBuffer)];
    u8 landscape;
} VideoState;

typedef struct {
    u8 before_data[8];
    Block *data;
    u8 before_top[8];
    u8 *blk_top, *targ;
    u8 tail[0x18];
} MCPlane;

typedef struct {
    MCPlane pln[3];
} MCHandler;

#ifdef RETAIL_NAMES
#define _MotionComp_00 fn_801F18E4
#define _MotionComp_10 fn_801F1908
#define _MotionComp_01 fn_801F1A2C
#define _MotionComp_11 fn_801F1B40
#define PrediAotBlock fn_801F20A8
#define MCBlockDecMCNest fn_801F2F40
#define HELPER static inline
#else
#define HELPER
#endif

extern void _MotionComp_00(u8 *, int, u8 *, int);
extern void _MotionComp_10(u8 *, int, u8 *, int);
extern void _MotionComp_01(u8 *, int, u8 *, int);
extern void _MotionComp_11(u8 *, int, u8 *, int);
extern void PrediAotBlock(VideoState *, u8 *, u8 *, int, u8, u8 *, int, int, int, int);

#pragma use_lmw_stmw off

HELPER void OrgBlock(VideoState *ws, u8 *block, int blockWidth, int p)
{
    BitBuffer *str = &ws->aotcd[p];
    u32 *dp = (u32 *)str->ptr;
    u32 d0 = dp[0], d1 = dp[1], d2 = dp[2], d3 = dp[3];

    *(u32 *)block = d0;
    block += blockWidth;
    *(u32 *)block = d1;
    block += blockWidth;
    *(u32 *)block = d2;
    block += blockWidth;
    *(u32 *)block = d3;
    block += blockWidth;
    str->ptr = (u8 *)(dp + 4);
}

HELPER void _MotionComp(u8 *cP, int cWidth, u8 *tP, int tWidth, int x_half, int y_half)
{
    if (y_half) {
        if (x_half)
            _MotionComp_11(cP, cWidth, tP, tWidth);
        else
            _MotionComp_01(cP, cWidth, tP, tWidth);
    } else {
        if (x_half)
            _MotionComp_10(cP, cWidth, tP, tWidth);
        else
            _MotionComp_00(cP, cWidth, tP, tWidth);
    }
}

void MCBlockDecMCNest(VideoState *ws, MCHandler *mch, int tx, int ty)
{
    int c, i;
    u8 *nestP;
    int half_x, half_y;
    MCPlane *pmc;
    Plane *sip;
    int ttx, tty;
    u8 *t_top;
    u16 *bofsP;
    u32 *iofsP;
    int blocks;
    u8 nbasis;
    u8 *cP;
    u32 offset;
    int j;

    if (ws->landscape)
        nestP = (((tx >> 1) - 32) + mch->pln[0].targ) + ((ty >> 1) - 16) * ws->pln[0].plane_width;
    else
        nestP = (((tx >> 1) - 16) + mch->pln[0].targ) + ((ty >> 1) - 32) * ws->pln[0].plane_width;

    for (c = 0; c < 3; c++) {
        pmc = &mch->pln[c];
        sip = &ws->pln[c];
        ttx = tx >> sip->h_shift;
        tty = ty >> sip->v_shift;
        half_x = ttx & 1;
        half_y = tty & 1;
        ttx >>= 1;
        tty >>= 1;
        t_top = (ttx + tty * sip->plane_width) + pmc->targ;
        bofsP = sip->bibUscan;
        iofsP = sip->imgUscan;
        blocks = sip->nblocks_mcb;

        for (i = 0; i < blocks; i++) {
            nbasis = pmc->data[j = *bofsP++].bnm & 15;
            cP = pmc->blk_top + (offset = *iofsP++);
            if (nbasis == 6) {
                OrgBlock(ws, cP, sip->plane_width, c);
            } else {
                u8 *tP = t_top + offset;
                if (nbasis == 0)
                    _MotionComp(cP, sip->plane_width, tP, sip->plane_width, half_x, half_y);
                else
                    PrediAotBlock(ws, cP, tP, sip->plane_width, nbasis, nestP,
                                  ws->pln[0].plane_width, c, half_x, half_y);
            }
        }
    }
}
