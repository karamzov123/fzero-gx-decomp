#include "types.h"
#include "sofdec/mpv_tables.h"
#include "sofdec/mpv.h"

typedef struct DivResult {
    s32 quot;
    s32 rem;
} DivResult;

/* Active VLC table pointers (.bss 0x68F0..0x6948; reversed by -inline deferred) */
s16 *mpvvlc_mbai_i_0; /* mpvvlc_mbai_i_0 */
s16 *mpvvlc_mbai_i_1; /* mpvvlc_mbai_i_1 */
s16 *mpvvlc_mbai_p_0; /* mpvvlc_mbai_p_0 */
s16 *mpvvlc_mbai_p_1; /* mpvvlc_mbai_p_1 */
s16 *mpvvlc_mbai_b_0; /* mpvvlc_mbai_b_0 */
s16 *mpvvlc_mbai_b_1; /* mpvvlc_mbai_b_1 */
s16 *mpvvlc_p_mbtype; /* mpvvlc_p_mbtype */
s16 *mpvvlc_b_mbtype; /* mpvvlc_b_mbtype */
s16 *mpvvlc_motion_0; /* mpvvlc_motion_0 */
s16 *mpvvlc_motion_1; /* mpvvlc_motion_1 */
s16 *mpvvlc_cbp; /* mpvvlc_cbp */
s8 *mpvvlc_y_dcsiz;  /* mpvvlc_y_dcsiz */
s8 *mpvvlc_c_dcsiz;  /* mpvvlc_c_dcsiz */
s8 *mpvvlc2_y_dcsiz;  /* mpvvlc2_y_dcsiz */
s8 *mpvvlc2_c_dcsiz;  /* mpvvlc2_c_dcsiz */
const s16 *mpvvlc_run_level_0c; /* mpvvlc_run_level_0c */
const s16 *mpvvlc_run_level_0b; /* mpvvlc_run_level_0b */
const s16 *mpvvlc_run_level_0a; /* mpvvlc_run_level_0a */
const s16 *mpvvlc_run_level_1; /* mpvvlc_run_level_1 */
const s16 *mpvvlc_run_level_2; /* mpvvlc_run_level_2 */
const s16 *mpvvlc_run_level_4; /* mpvvlc_run_level_4 */
const u32 *mpvvlc_run_level_8; /* mpvvlc_run_level_8 */

/* Backing VLC tables (.bss 0x52F0..0x68F0; reversed by -inline deferred) */
s16 mpvvlt_mbai_i_0[0x100];               /* mpvvlt_mbai_i_0 */
s16 mpvvlt_mbai_i_1[0x40];                /* mpvvlt_mbai_i_1 */
s16 mpvvlt_mbai_p_0[0x80];                /* mpvvlt_mbai_p_0 */
s16 mpvvlt_mbai_p_1[0x20];                /* mpvvlt_mbai_p_1 */
s16 mpvvlt_mbai_b_0[0x80];                /* mpvvlt_mbai_b_0 */
s16 mpvvlt_mbai_b_1[0x20];                /* mpvvlt_mbai_b_1 */
u16 mpvvlt_p_mbtype[0x20];                /* mpvvlt_p_mbtype */
signed short mpvvlt_b_mbtype[0x40];       /* mpvvlt_b_mbtype */
s16 mpvvlt_motion_0[0x80];                /* mpvvlt_motion_0 */
s16 mpvvlt_motion_1[0x20];                /* mpvvlt_motion_1 */
s16 mpvvlt_cbp[0x200];                    /* .bss 0x5DF0 */
unsigned char mpvvlt_y_dcsiz[0x80];      /* mpvvlt_y_dcsiz */
unsigned char mpvvlt_c_dcsiz[0x80];      /* mpvvlt_c_dcsiz */
unsigned char mpvvlt2_y_dcsiz[0x400];     /* mpvvlt2_y_dcsiz */
unsigned char mpvvlt2_c_dcsiz[0x400];     /* mpvvlt2_c_dcsiz */
u32 mpvvlt_run_level_8[0x80];       /* mpvvlt_run_level_8 */

extern void UTY_MemcpyD(unsigned int *destination, unsigned int *source, unsigned int count);
extern DivResult div(s32 numer, s32 denom);
void mpvvlc_InitMbaiIpic(void);
void mpvvlc_InitMbaiPpic(void);
void mpvvlc_InitMbaiBpic(void);
void mpvvlc_InitMbTypePpic(void);
void mpvvlc_InitMbTypeBpic(void);
void mpvvlc_InitMotion(void);
signed short *mpvvlc_InitCbpSub1(signed short *output);
signed short *mpvvlc_InitCbpSub2(signed short *output);
void mpvvlc_InitDcSizY(void);
void mpvvlc_InitDcSizC(void);
void mpvvlc2_InitDcSizY(void);
void mpvvlc2_InitDcSizC(void);
void mpvvlc_InitIntRunLevel(void);
static inline void mpvvlc_EmitDc(signed char **output, long count, signed char value) {
    int i;
    for (i = 0; i < count; i++) {
        *(*output)++ = value;
    }
}


static inline void mpvvlc_fill_u8(signed char **output, long count, signed char value) {
    int i;
    for (i = 0; i < count; i++) {
        *(*output)++ = value;
    }
}


static inline void mpvvlc_EmitCbp(signed short **output, long count, signed short value) {
    int i;
    for (i = 0; i < count; i++) {
        *(*output)++ = value;
    }
}
typedef struct MpvContextView {
    u8 start_to_reconstruct_intra[0x2a8];
    void (*reconstruct_skipped)(struct MpvContextView *);
    u8 reconstruct_backward_to_motion[0x5c];
    s32 macroblock_index;
    u8 last_macroblock_index_and_type[0x08];
    s32 cbp_mask;
} MpvContextView;

void MPVVLC_SkipBMacroblocks(MpvContextView *movie, s32 count) {
    s32 last_macroblock;
    s32 macroblock;
    void (*callback)(MpvContextView *);

    last_macroblock = movie->macroblock_index;
    movie->cbp_mask = 0;
    macroblock = last_macroblock - count + 1;
    callback = movie->reconstruct_skipped;
    while (macroblock < last_macroblock) {
        movie->macroblock_index = macroblock;
        callback(movie);
        macroblock += 1;
    }
    movie->macroblock_index = last_macroblock;
}
struct MacroblockOffsetPair {
    u32 chroma;
    s32 luma;
};
struct MacroblockStrides {
    u8 pad_0[0xC];
    s16 chroma_stride;
    s16 luma_stride;
};

/* The block position of a macroblock. */
typedef struct MacroblockPos {
    s8 row;
    s8 column;
} MacroblockPos;

typedef struct MacroblockTable {
    u8 context_before_positions[0x1344];
    MacroblockPos positions[1];
} MacroblockTable;

/* Gives the offset of a macroblock in a chroma plane (8 lines) and in the luma plane (16 lines). */
void MPVVLC_GetMacroblockOffset(MacroblockTable *movie, s32 index, struct MacroblockOffsetPair *offset, struct MacroblockStrides *stride) {
    MacroblockPos *position;
    s16 column;
    s32 chroma_line;
    s16 luma_stride;
    s16 chroma_stride;
    s32 luma_line;

    position = &movie->positions[index];
    column = position->column;
    chroma_stride = stride->chroma_stride;
    luma_stride = stride->luma_stride;
    chroma_line = position->row * 8;
    luma_line = chroma_line * 2;
    offset->chroma = chroma_line * chroma_stride + column * 8;
    offset->luma = luma_line * luma_stride + column * 16;
}
typedef struct MpvRowView {
    u8 start_to_picture_height[0x1d8];
    u32 macroblocks_per_row;
} MpvRowView;

typedef struct MovieStrides {
    u8 planes[0x0c];
    s16 chroma_stride;
    s16 luma_stride;
} MovieStrides;

void MPVVLC_CalcMacroblockOffset(MpvRowView *movie, u32 index, u32 *out, const MovieStrides *strides) {
    DivResult d = div(index, movie->macroblocks_per_row);
    s32 chroma_stride = strides->chroma_stride;
    s32 luma_stride = strides->luma_stride;

    out[0] = (d.quot << 3) * chroma_stride + (d.rem << 3);
    out[1] = (d.quot << 4) * luma_stride + (d.rem << 4);
}
#define MPVVLC_VLC_AREA_SIZE 0x5B0

/* MPVVLC_IsVlcSizErr: tests the size of the tables that MPVVLC_InitTables copies to the work area. */
s32 MPVVLC_IsVlcSizErr(void) {
    s32 size = MPVVLC_VLC_AREA_SIZE;

    return size > MPVVLC_VLC_AREA_SIZE;
}


static const s16 mpvvlt_run_level_0c[16] = {
    0x1201, 0x1101, 0x1001, 0x0F01, 0x0306, 0x0210, 0x020F, 0x020E,
    0x020D, 0x020C, 0x020B, 0x011F, 0x011E, 0x011D, 0x011C, 0x011B,
};
static const s16 mpvvlt_run_level_0b[16] = {
    0x2800, 0x2700, 0x2600, 0x2500, 0x2400, 0x2300, 0x2200, 0x2100,
    0x2000, 0x0E01, 0x0D01, 0x0C01, 0x0B01, 0x0A01, 0x0901, 0x0801,
};
static const s16 mpvvlt_run_level_0a[16] = {
    0x1F00, 0x1E00, 0x1D00, 0x1C00, 0x1B00, 0x1A00, 0x1900, 0x1800,
    0x1700, 0x1600, 0x1500, 0x1400, 0x1300, 0x1200, 0x1100, 0x1000,
};
static const s16 mpvvlt_run_level_1[16] = {
    0x020A, 0x0209, 0x0305, 0x0403, 0x0502, 0x0701, 0x0601, 0x0F00,
    0x0E00, 0x0D00, 0x0C00, 0x011A, 0x0119, 0x0118, 0x0117, 0x0116,
};
static const s16 mpvvlt_run_level_2[16] = {
    0x0B00, 0x0208, 0x0304, 0x0A00, 0x0402, 0x0207, 0x0115, 0x0114,
    0x0900, 0x0113, 0x0112, 0x0501, 0x0303, 0x0800, 0x0206, 0x0111,
};
static const s16 mpvvlt_run_level_4[8] = {
    0x0110, 0x0205, 0x0700, 0x0302, 0x0401, 0x010F, 0x010E, 0x0204,
};

static inline void mpvvlc_InitCbp(void) {
    s16 *p = mpvvlc_InitCbpSub1(mpvvlt_cbp);
    mpvvlc_InitCbpSub2(p);
}

void MPVVLC_InitTables(u8 *vlc) {
    mpvvlc_InitMbaiIpic();
    mpvvlc_InitMbaiPpic();
    mpvvlc_InitMbaiBpic();
    mpvvlc_InitMbTypePpic();
    mpvvlc_InitMbTypeBpic();
    mpvvlc_InitMotion();
    mpvvlc_InitCbp();
    mpvvlc_InitDcSizY();
    mpvvlc_InitDcSizC();
    mpvvlc2_InitDcSizY();
    mpvvlc2_InitDcSizC();
    mpvvlc_InitIntRunLevel();

    mpvvlc_mbai_i_0 = mpvvlt_mbai_i_0;
    mpvvlc_mbai_i_1 = mpvvlt_mbai_i_1;
    mpvvlc_mbai_p_0 = mpvvlt_mbai_p_0;
    mpvvlc_mbai_p_1 = mpvvlt_mbai_p_1;
    mpvvlc_mbai_b_0 = mpvvlt_mbai_b_0;
    mpvvlc_mbai_b_1 = mpvvlt_mbai_b_1;
    mpvvlc_p_mbtype = (s16 *)mpvvlt_p_mbtype;
    mpvvlc_b_mbtype = mpvvlt_b_mbtype;
    mpvvlc_motion_0 = mpvvlt_motion_0;
    mpvvlc_motion_1 = mpvvlt_motion_1;
    mpvvlc_cbp = mpvvlt_cbp;
    mpvvlc_y_dcsiz = (s8 *)mpvvlt_y_dcsiz;
    mpvvlc_c_dcsiz = (s8 *)mpvvlt_c_dcsiz;
    mpvvlc2_y_dcsiz = (s8 *)mpvvlt2_y_dcsiz;
    mpvvlc2_c_dcsiz = (s8 *)mpvvlt2_c_dcsiz;
    mpvvlc_run_level_0c = mpvvlt_run_level_0c;
    mpvvlc_run_level_0b = mpvvlt_run_level_0b;
    mpvvlc_run_level_0a = mpvvlt_run_level_0a;
    mpvvlc_run_level_1 = mpvvlt_run_level_1;
    mpvvlc_run_level_2 = mpvvlt_run_level_2;
    mpvvlc_run_level_4 = mpvvlt_run_level_4;
    mpvvlc_run_level_8 = mpvvlt_run_level_8;

    if (vlc != 0) {
        u8 *p;
        u8 *rl;

        p = vlc + MPVVLC_VLC_AREA_SIZE;
        p -= sizeof(mpvvlt_run_level_8);
        mpvvlc_run_level_8 = (const u32 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_run_level_8, sizeof(mpvvlt_run_level_8) / 4);
        p -= sizeof(mpvvlt_run_level_4);
        mpvvlc_run_level_4 = (const s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_run_level_4, sizeof(mpvvlt_run_level_4) / 4);
        p -= sizeof(mpvvlt_run_level_2);
        mpvvlc_run_level_2 = (const s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_run_level_2, sizeof(mpvvlt_run_level_2) / 4);
        p -= sizeof(mpvvlt_run_level_1);
        mpvvlc_run_level_1 = (const s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_run_level_1, sizeof(mpvvlt_run_level_1) / 4);
        p -= sizeof(mpvvlt_run_level_0a);
        mpvvlc_run_level_0a = (const s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_run_level_0a, sizeof(mpvvlt_run_level_0a) / 4);
        p -= sizeof(mpvvlt_run_level_0b);
        mpvvlc_run_level_0b = (const s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_run_level_0b, sizeof(mpvvlt_run_level_0b) / 4);
        p -= sizeof(mpvvlt_run_level_0c);
        mpvvlc_run_level_0c = (const s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_run_level_0c, sizeof(mpvvlt_run_level_0c) / 4);
        rl = p;
        p -= sizeof(mpvvlt_y_dcsiz);
        mpvvlc_y_dcsiz = (s8 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_y_dcsiz, sizeof(mpvvlt_y_dcsiz) / 4);
        p = rl - (sizeof(mpvvlt_y_dcsiz) + sizeof(mpvvlt_c_dcsiz));
        mpvvlc_c_dcsiz = (s8 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_c_dcsiz, sizeof(mpvvlt_c_dcsiz) / 4);
        p = rl - (sizeof(mpvvlt_y_dcsiz) + sizeof(mpvvlt_c_dcsiz) + sizeof(mpvvlt_motion_0));
        mpvvlc_motion_0 = (s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_motion_0, sizeof(mpvvlt_motion_0) / 4);
        p = rl - (sizeof(mpvvlt_y_dcsiz) + sizeof(mpvvlt_c_dcsiz) + sizeof(mpvvlt_motion_0) +
                  sizeof(mpvvlt_motion_1));
        mpvvlc_motion_1 = (s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_motion_1, sizeof(mpvvlt_motion_1) / 4);
        p = rl - (sizeof(mpvvlt_y_dcsiz) + sizeof(mpvvlt_c_dcsiz) + sizeof(mpvvlt_motion_0) +
                  sizeof(mpvvlt_motion_1) + sizeof(mpvvlt_p_mbtype));
        mpvvlc_p_mbtype = (s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_p_mbtype, sizeof(mpvvlt_p_mbtype) / 4);
        p = rl - (sizeof(mpvvlt_y_dcsiz) + sizeof(mpvvlt_c_dcsiz) + sizeof(mpvvlt_motion_0) +
                  sizeof(mpvvlt_motion_1) + sizeof(mpvvlt_p_mbtype) + sizeof(mpvvlt_b_mbtype));
        mpvvlc_b_mbtype = (s16 *)p;
        UTY_MemcpyD((unsigned int *)p, (unsigned int *)mpvvlt_b_mbtype, sizeof(mpvvlt_b_mbtype) / 4);
    }
}
void mpvvlc_InitMbaiIpic(void) {
    s16 *p;
    s32 i;
    p = mpvvlt_mbai_i_0;
    for (i = 0; i < 16; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    for (i = 0; i < 2; i++)
        *p++ = (((0) << 10) | ((35) << 4) | (11));
    for (i = 0; i < 12; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    for (i = 0; i < 2; i++)
        *p++ = (((0) << 10) | ((34) << 4) | (11));
    for (i = 0; i < 16; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (33); k >= (22); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((11) + 2));
            for (i = 0; i < (1); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((11) + 1));
            for (i = 0; i < (1); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (21); k >= (16); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((10) + 2));
            for (i = 0; i < (2); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((10) + 1));
            for (i = 0; i < (2); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (15); k >= (10); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((8) + 2));
            for (i = 0; i < (8); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((8) + 1));
            for (i = 0; i < (8); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (9); k >= (8); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((7) + 2));
            for (i = 0; i < (16); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((7) + 1));
            for (i = 0; i < (16); i++)
                *p++ = v;
        }
    };
    p = mpvvlt_mbai_i_1;
    for (i = 0; i < 4; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (7); k >= (6); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((5) + 2));
            for (i = 0; i < (1); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((5) + 1));
            for (i = 0; i < (1); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (5); k >= (4); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((4) + 2));
            for (i = 0; i < (2); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((4) + 1));
            for (i = 0; i < (2); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (3); k >= (2); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((3) + 2));
            for (i = 0; i < (4); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((3) + 1));
            for (i = 0; i < (4); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (1); k >= (1); k--) {
            v = (((0x01 | 0x10) << 10) | ((k) << 4) | ((1) + 2));
            for (i = 0; i < (16); i++)
                *p++ = v;
            v = (((0x01) << 10) | ((k) << 4) | ((1) + 1));
            for (i = 0; i < (16); i++)
                *p++ = v;
        }
    };
}
void mpvvlc_InitMbaiPpic(void) {
    s16 *p;
    s32 i;
    p = mpvvlt_mbai_p_0;
    for (i = 0; i < 8; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    *p++ = (((0) << 10) | ((35) << 4) | (11));
    for (i = 0; i < 6; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    *p++ = (((0) << 10) | ((34) << 4) | (11));
    for (i = 0; i < 8; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    {
        s32 k;
        for (k = (33); k >= (22); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((11)));
        }
    };
    {
        s32 k;
        for (k = (21); k >= (16); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((10)));
            *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((10) + 1));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (15); k >= (10); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((8)));
            *p++ = ((((0x20 | 0x08)) << 10) | ((k) << 4) | ((8) + 3));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x02)) << 10) | ((k) << 4) | ((8) + 2));
            for (i = 0; i < 4; i++)
                *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((8) + 1));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (9); k >= (8); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((7)));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x08)) << 10) | ((k) << 4) | ((7) + 3));
            for (i = 0; i < 4; i++)
                *p++ = ((((0x20 | 0x02)) << 10) | ((k) << 4) | ((7) + 2));
            for (i = 0; i < 8; i++)
                *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((7) + 1));
        }
    };
    p = mpvvlt_mbai_p_1;
    for (i = 0; i < 2; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    {
        s32 k;
        for (k = (7); k >= (6); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((5)));
        }
    };
    {
        s32 k;
        for (k = (5); k >= (4); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((4)));
            *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((4) + 1));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (3); k >= (2); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((3)));
            *p++ = ((((0x20 | 0x02)) << 10) | ((k) << 4) | ((3) + 2));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((3) + 1));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (1); k >= (1); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((1)));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x08)) << 10) | ((k) << 4) | ((1) + 3));
            for (i = 0; i < 4; i++)
                *p++ = ((((0x20 | 0x02)) << 10) | ((k) << 4) | ((1) + 2));
            for (i = 0; i < 8; i++)
                *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((1) + 1));
        }
    };
}
void mpvvlc_InitMbaiBpic(void) {
    s16 *p;
    s32 i;
    p = mpvvlt_mbai_b_0;
    for (i = 0; i < 8; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    *p++ = (((0) << 10) | ((35) << 4) | (11));
    for (i = 0; i < 6; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    *p++ = (((0) << 10) | ((34) << 4) | (11));
    for (i = 0; i < 8; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    {
        s32 k;
        for (k = (33); k >= (22); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((11)));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (21); k >= (16); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((10)));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (15); k >= (10); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((8)));
            *p++ = ((((0x20 | 0x04)) << 10) | ((k) << 4) | ((8) + 3));
            *p++ = ((((0x20 | 0x04 | 0x02)) << 10) | ((k) << 4) | ((8) + 3));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x08 | 0x04)) << 10) | ((k) << 4) | ((8) + 2));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x08 | 0x04 | 0x02)) << 10) | ((k) << 4) | ((8) + 2));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (9); k >= (8); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((7)));
            *p++ = ((((0x20 | 0x08)) << 10) | ((k) << 4) | ((7) + 4));
            *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((7) + 4));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x04)) << 10) | ((k) << 4) | ((7) + 3));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x04 | 0x02)) << 10) | ((k) << 4) | ((7) + 3));
            for (i = 0; i < 4; i++)
                *p++ = ((((0x20 | 0x08 | 0x04)) << 10) | ((k) << 4) | ((7) + 2));
            for (i = 0; i < 4; i++)
                *p++ = ((((0x20 | 0x08 | 0x04 | 0x02)) << 10) | ((k) << 4) | ((7) + 2));
        }
    };
    p = mpvvlt_mbai_b_1;
    for (i = 0; i < 2; i++)
        *p++ = (((0) << 10) | ((36) << 4) | (0));
    {
        s32 k;
        for (k = (7); k >= (6); k--) {
            *p++ = (((0) << 10) | ((k) << 4) | ((5)));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (5); k >= (4); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((4)));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (3); k >= (2); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((3)));
            *p++ = ((((0x20 | 0x08 | 0x04)) << 10) | ((k) << 4) | ((3) + 2));
            *p++ = ((((0x20 | 0x08 | 0x04 | 0x02)) << 10) | ((k) << 4) | ((3) + 2));
        }
    };
    {
        s32 k;
        s32 i;
        for (k = (1); k >= (1); k--) {
            for (i = 0; i < 2; i++)
                *p++ = (((0) << 10) | ((k) << 4) | ((1)));
            *p++ = ((((0x20 | 0x08)) << 10) | ((k) << 4) | ((1) + 4));
            *p++ = ((((0x20 | 0x08 | 0x02)) << 10) | ((k) << 4) | ((1) + 4));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x04)) << 10) | ((k) << 4) | ((1) + 3));
            for (i = 0; i < 2; i++)
                *p++ = ((((0x20 | 0x04 | 0x02)) << 10) | ((k) << 4) | ((1) + 3));
            for (i = 0; i < 4; i++)
                *p++ = ((((0x20 | 0x08 | 0x04)) << 10) | ((k) << 4) | ((1) + 2));
            for (i = 0; i < 4; i++)
                *p++ = ((((0x20 | 0x08 | 0x04 | 0x02)) << 10) | ((k) << 4) | ((1) + 2));
        }
    };
}
void mpvvlc_InitMbTypePpic(void) {
    u16 *table = mpvvlt_p_mbtype;
    s32 i = 0;

    table[0] = 0x1106;
    table[1] = 0x1205;
    table[2] = 0x1a05;
    table[3] = 0x0105;
    table[4] = 0x0803;
    table[5] = 0x0803;
    table[6] = 0x0803;
    table[7] = 0x0803;
    table[8] = 0x0202;
    table[9] = 0x0202;
    table[10] = 0x0202;
    table[11] = 0x0202;
    table[12] = 0x0202;
    table[13] = 0x0202;
    table[14] = 0x0202;
    table[15] = 0x0202;
    if (i < 0x10) {
        table[16] = 0x0a01;
        table[17] = 0x0a01;
        table[18] = 0x0a01;
        table[19] = 0x0a01;
        table[20] = 0x0a01;
        table[21] = 0x0a01;
        table[22] = 0x0a01;
        table[23] = 0x0a01;
        table[24] = 0x0a01;
        table[25] = 0x0a01;
        table[26] = 0x0a01;
        table[27] = 0x0a01;
        table[28] = 0x0a01;
        table[29] = 0x0a01;
        table[30] = 0x0a01;
        table[31] = 0x0a01;
    }
}
void mpvvlc_InitMbTypeBpic(void) {
    signed short *output = mpvvlt_b_mbtype;
    int i;
    long entry_count = 16;
    *output++ = 0x1F00;
    *output++ = 0x1106;
    *output++ = 0x1606;
    *output++ = 0x1A06;
    for (i = 0; i < 2; i++)
        *output++ = 0x1E05;
    for (i = 0; i < 2; i++)
        *output++ = 0x0105;
    for (i = 0; i < 4; i++)
        *output++ = 0x0804;
    for (i = 0; i < 4; i++)
        *output++ = 0x0A04;
    for (i = 0; i < 8; i++)
        *output++ = 0x0403;
    for (i = 0; i < 8; i++)
        *output++ = 0x0603;
    for (i = 0; i < entry_count; i++)
        *output++ = 0x0C02;
    for (i = 0; i < entry_count; i++)
        *output++ = 0x0E02;
}

void mpvvlc_InitMotion(void) {
    s16 *p;
    s32 i;
    p = mpvvlt_motion_0;
    for (i = 0; i < 24; i++)
        *p++ = 0x7F;
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (16); k >= (11); k--) {
            v = (((11) << 8) | (u8)(k));
            for (i = 0; i < (1); i++)
                *p++ = v;
            v = (((11) << 8) | (u8)(-k));
            for (i = 0; i < (1); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (10); k >= (8); k--) {
            v = (((10) << 8) | (u8)(k));
            for (i = 0; i < (2); i++)
                *p++ = v;
            v = (((10) << 8) | (u8)(-k));
            for (i = 0; i < (2); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (7); k >= (5); k--) {
            v = (((8) << 8) | (u8)(k));
            for (i = 0; i < (8); i++)
                *p++ = v;
            v = (((8) << 8) | (u8)(-k));
            for (i = 0; i < (8); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (4); k >= (4); k--) {
            v = (((7) << 8) | (u8)(k));
            for (i = 0; i < (16); i++)
                *p++ = v;
            v = (((7) << 8) | (u8)(-k));
            for (i = 0; i < (16); i++)
                *p++ = v;
        }
    };
    p = mpvvlt_motion_1;
    for (i = 0; i < 2; i++)
        *p++ = 0x7F;
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (3); k >= (3); k--) {
            v = (((5) << 8) | (u8)(k));
            for (i = 0; i < (1); i++)
                *p++ = v;
            v = (((5) << 8) | (u8)(-k));
            for (i = 0; i < (1); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (2); k >= (2); k--) {
            v = (((4) << 8) | (u8)(k));
            for (i = 0; i < (2); i++)
                *p++ = v;
            v = (((4) << 8) | (u8)(-k));
            for (i = 0; i < (2); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (1); k >= (1); k--) {
            v = (((3) << 8) | (u8)(k));
            for (i = 0; i < (4); i++)
                *p++ = v;
            v = (((3) << 8) | (u8)(-k));
            for (i = 0; i < (4); i++)
                *p++ = v;
        }
    };
    {
        s32 k;
        s32 i;
        s16 v;
        for (k = (0); k >= (0); k--) {
            v = (((1) << 8) | (u8)(k));
            for (i = 0; i < (16); i++)
                *p++ = v;
        }
    };
}

signed short *mpvvlc_InitCbpSub1(signed short *output) {
    *output++ = 0;
    *output++ = 0;
    *output++ = -0x18F7;
    *output++ = -0x24F7;
    *output++ = -0x4F7;
    *output++ = -0x8F7;
    *output++ = -0x10F7;
    *output++ = -0x20F7;
    *output++ = -0x45F8;
    *output++ = -0x45F8;
    *output++ = -0x49F8;
    *output++ = -0x49F8;
    *output++ = -0x51F8;
    *output++ = -0x51F8;
    *output++ = -0x61F8;
    *output++ = -0x61F8;
    *output++ = 0x7908;
    *output++ = 0x7908;
    *output++ = 0x7508;
    *output++ = 0x7508;
    *output++ = 0x6D08;
    *output++ = 0x6D08;
    *output++ = 0x5D08;
    *output++ = 0x5D08;
    *output++ = -0x59F8;
    *output++ = -0x59F8;
    *output++ = -0x65F8;
    *output++ = -0x65F8;
    *output++ = 0x6508;
    *output++ = 0x6508;
    *output++ = 0x5908;
    *output++ = 0x5908;
    *output++ = -0x14F8;
    *output++ = -0x14F8;
    *output++ = -0x28F8;
    *output++ = -0x28F8;
    *output++ = -0xCF8;
    *output++ = -0xCF8;
    *output++ = -0x30F8;
    *output++ = -0x30F8;
    *output++ = -0x55F8;
    *output++ = -0x55F8;
    *output++ = -0x69F8;
    *output++ = -0x69F8;
    *output++ = -0x4DF8;
    *output++ = -0x4DF8;
    *output++ = -0x71F8;
    *output++ = -0x71F8;
    *output++ = 0x6908;
    *output++ = 0x6908;
    *output++ = 0x5508;
    *output++ = 0x5508;
    *output++ = 0x7108;
    *output++ = 0x7108;
    *output++ = 0x4D08;
    *output++ = 0x4D08;
    *output++ = -0x1CF8;
    *output++ = -0x1CF8;
    *output++ = -0x2CF8;
    *output++ = -0x2CF8;
    *output++ = -0x34F8;
    *output++ = -0x34F8;
    *output++ = -0x38F8;
    *output++ = -0x38F8;
    return output;
}
signed short *mpvvlc_InitCbpSub2(signed short *output) {
    int i;
    for (i = 0; i < 4; i++)
        *output++ = 0xA207;
    for (i = 0; i < 4; i++)
        *output++ = 0x9207;
    for (i = 0; i < 4; i++)
        *output++ = 0x8A07;
    for (i = 0; i < 4; i++)
        *output++ = 0x8607;
    for (i = 0; i < 4; i++)
        *output++ = 0x6107;
    for (i = 0; i < 4; i++)
        *output++ = 0x5107;
    for (i = 0; i < 4; i++)
        *output++ = 0x4907;
    for (i = 0; i < 4; i++)
        *output++ = 0x4507;
    for (i = 0; i < 8; i++)
        *output++ = 0xFF06;
    for (i = 0; i < 8; i++)
        *output++ = 0xC306;
    for (i = 0; i < 8; i++)
        *output++ = 0x2406;
    for (i = 0; i < 8; i++)
        *output++ = 0x1806;
    mpvvlc_EmitCbp(&output, 16, 0xBE05);
    mpvvlc_EmitCbp(&output, 16, 0x8205);
    mpvvlc_EmitCbp(&output, 16, 0x7D05);
    mpvvlc_EmitCbp(&output, 16, 0x4105);
    mpvvlc_EmitCbp(&output, 16, 0x3805);
    mpvvlc_EmitCbp(&output, 16, 0x3405);
    mpvvlc_EmitCbp(&output, 16, 0x2C05);
    mpvvlc_EmitCbp(&output, 16, 0x1C05);
    mpvvlc_EmitCbp(&output, 16, 0x2805);
    mpvvlc_EmitCbp(&output, 16, 0x1405);
    mpvvlc_EmitCbp(&output, 16, 0x3005);
    mpvvlc_EmitCbp(&output, 16, 0x0C05);
    mpvvlc_EmitCbp(&output, 32, 0x2004);
    mpvvlc_EmitCbp(&output, 32, 0x1004);
    mpvvlc_EmitCbp(&output, 32, 0x0804);
    mpvvlc_EmitCbp(&output, 32, 0x0404);
    mpvvlc_EmitCbp(&output, 64, 0x3C03);
    return output;
}

void mpvvlc_InitDcSizY(void) {
    signed char *output = (signed char *)mpvvlt_y_dcsiz;
    mpvvlc_fill_u8(&output, 32, 0x12);
    mpvvlc_fill_u8(&output, 32, 0x22);
    mpvvlc_fill_u8(&output, 16, 0x03);
    mpvvlc_fill_u8(&output, 16, 0x33);
    mpvvlc_fill_u8(&output, 16, 0x43);
    mpvvlc_fill_u8(&output, 8, 0x54);
    mpvvlc_fill_u8(&output, 4, 0x65);
    mpvvlc_fill_u8(&output, 2, 0x76);
    *output++ = 0x87;
    *output = 0x87;
}

void mpvvlc_InitDcSizC(void) {
    signed char *output = (signed char *)mpvvlt_c_dcsiz;
    mpvvlc_fill_u8(&output, 32, 0x02);
    mpvvlc_fill_u8(&output, 32, 0x12);
    mpvvlc_fill_u8(&output, 32, 0x22);
    mpvvlc_fill_u8(&output, 16, 0x33);
    mpvvlc_fill_u8(&output, 8, 0x44);
    mpvvlc_fill_u8(&output, 4, 0x55);
    mpvvlc_fill_u8(&output, 2, 0x66);
    *output++ = 0x77;
    *output = 0x88;
}
void mpvvlc2_InitDcSizY(void) {
    signed char *output = (signed char *)mpvvlt2_y_dcsiz;
    mpvvlc_EmitDc(&output, 256, 0x12);
    mpvvlc_EmitDc(&output, 256, 0x22);
    mpvvlc_EmitDc(&output, 128, 0x03);
    mpvvlc_EmitDc(&output, 128, 0x33);
    mpvvlc_EmitDc(&output, 128, 0x43);
    mpvvlc_EmitDc(&output, 64, 0x54);
    mpvvlc_EmitDc(&output, 32, 0x65);
    mpvvlc_EmitDc(&output, 16, 0x76);
    output[0] = 0x87;
    output[1] = 0x87;
    output[2] = 0x87;
    output[3] = 0x87;
    output[4] = 0x87;
    output[5] = 0x87;
    output[6] = 0x87;
    output[7] = 0x87;
    output[8] = 0x98;
    output[9] = 0x98;
    output[10] = 0x98;
    output[11] = 0x98;
    output[12] = 0xA9;
    output[13] = 0xA9;
    output[14] = 0xB9;
    output[15] = 0xB9;
}
void mpvvlc2_InitDcSizC(void) {
    signed char *output = (signed char *)mpvvlt2_c_dcsiz;
    mpvvlc_EmitDc(&output, 256, 0x02);
    mpvvlc_EmitDc(&output, 256, 0x12);
    mpvvlc_EmitDc(&output, 256, 0x22);
    mpvvlc_EmitDc(&output, 128, 0x33);
    mpvvlc_EmitDc(&output, 64, 0x44);
    mpvvlc_EmitDc(&output, 32, 0x55);
    mpvvlc_EmitDc(&output, 16, 0x66);
    output[0] = 0x77;
    output[1] = 0x77;
    output[2] = 0x77;
    output[3] = 0x77;
    output[4] = 0x77;
    output[5] = 0x77;
    output[6] = 0x77;
    output[7] = 0x77;
    output[8] = 0x88;
    output[9] = 0x88;
    output[10] = 0x88;
    output[11] = 0x88;
    output[12] = 0x99;
    output[13] = 0x99;
    output[14] = 0xAA;
    output[15] = 0xBA;
}

#define RL(len, level, run) (((len) << 16) | ((level) << 8) | (run))

void mpvvlc_InitIntRunLevel(void) {
    u32 *p;
    s32 i;

    p = mpvvlt_run_level_8;
    for (i = 0; i < 4; i++) *p++ = RL(0, 0, 0);
    for (i = 0; i < 4; i++) *p++ = RL(6, 0x40, 0x40);
    for (i = 0; i < 2; i++) *p++ = RL(8, 2, 2);
    for (i = 0; i < 2; i++) *p++ = RL(8, 1, 9);
    for (i = 0; i < 2; i++) *p++ = RL(8, 4, 0);
    for (i = 0; i < 2; i++) *p++ = RL(8, 1, 8);
    for (i = 0; i < 4; i++) *p++ = RL(7, 1, 7);
    for (i = 0; i < 4; i++) *p++ = RL(7, 1, 6);
    for (i = 0; i < 4; i++) *p++ = RL(7, 2, 1);
    for (i = 0; i < 4; i++) *p++ = RL(7, 1, 5);
    *p++ = RL(9, 1, 13);
    *p++ = RL(9, 6, 0);
    *p++ = RL(9, 1, 12);
    *p++ = RL(9, 1, 11);
    *p++ = RL(9, 2, 3);
    *p++ = RL(9, 3, 1);
    *p++ = RL(9, 5, 0);
    *p++ = RL(9, 1, 10);
    for (i = 0; i < 8; i++) *p++ = RL(6, 3, 0);
    for (i = 0; i < 8; i++) *p++ = RL(6, 1, 4);
    for (i = 0; i < 8; i++) *p++ = RL(6, 1, 3);
    for (i = 0; i < 16; i++) *p++ = RL(5, 2, 0);
    for (i = 0; i < 16; i++) *p++ = RL(5, 1, 2);
    for (i = 0; i < 32; i++) *p++ = RL(4, 1, 1);
}
