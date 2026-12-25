#ifndef SOFDEC_MPV_CONTEXT_H
#define SOFDEC_MPV_CONTEXT_H

/* The CRI MPV/GC Ver.1.852 decoder handle (one 0x2000-byte slot of the MPV work area) and the records it
 * embeds. Member names follow the CC0 MK Deception reconstruction of the later Ver.1.933 library where F-Zero
 * GX's code proves the same member; that version is laid out differently from 0x220 on (its picture
 * attributes are 0x80 bytes, GX's 0x50; four words it keeps at 0x358 sit at 0x12D4 here), so every offset
 * below is GX's own. Members still unnamed carry their GX offset. */

#include "types.h"
#include "sofdec/sj.h"

typedef struct MPVContext MPVContext;

typedef struct MPVRunLevelEntry {
    const s16 *table;
    s32 shift;
} MPVRunLevelEntry;

/* The decoder tables mpv_bdec.c and DCT_FsriInitScaleTbl build at the start of the library's locked-cache
 * work area. Every handle points into it. */
typedef struct MPVIndexWork {
    u16 dc_sign_masks[16];      /* 0x000 */
    s8 scan[64];                /* 0x020: zigzag scan in the DCT's order */
    f32 coefficient_scale[64];  /* 0x060 */
    u8 group_table[32];         /* 0x160 */
    MPVRunLevelEntry run_levels[6]; /* 0x180 */
} MPVIndexWork;

#define MPVVLC_VLC_AREA_SIZE 0x5B0

/* The locked-cache part of the library's work area. */
typedef struct MPVCacheWork {
    MPVIndexWork index;
    u8 vlc[MPVVLC_VLC_AREA_SIZE];  /* 0x1B0 */
    u8 clip[0x400];                /* 0x760 */
} MPVCacheWork;

typedef struct MPVBitReader {
    u32 bits;
    u32 next_bits;
    s32 bit_offset;
    const u32 *words;
} MPVBitReader;

typedef struct MPVCodingBlock {
    s32 run;
    s32 level;
    s32 sign;
    u32 code_length;
    s32 first_scan;
    s32 current_scan;
    u8 unused_bytes[4];
    f32 *coefficients; /* 0x1C */
    const u8 *quant_matrix;
    s32 quantizer_scale;
    s32 *dc_predictor;
    const s8 *dc_size_lut;
} MPVCodingBlock;

typedef struct MPVCodingWorkspace {
    MPVCodingBlock block;
    s32 non_intra_mode; /* 0x30 */
} MPVCodingWorkspace;

/* One IDCT output block: 64 signed samples. */
typedef union DctFsriBlock {
    s16 samples[64];
    u32 packed[32];
} DctFsriBlock;

typedef struct DctFsriParams {
    s8 scan_results[6];
    u8 unused_bytes_06[0x12];
    s32 decoded; /* 0x18 */
    s32 skipped;
    u8 unused_bytes_20[8];
    s32 coded_block_pattern; /* 0x28 */
    f32 *coefficients;
    DctFsriBlock **output_blocks;
    u8 unused_bytes_34[0x14];
    f32 *workspace; /* 0x48 */
    u8 unused_bytes_4C[8];
} DctFsriParams;

typedef struct MPVMCContext MPVMCContext;
typedef void (*MPVMCFunction)(MPVMCContext *context);

/* one function per half-sample position of the reference block */
typedef struct MPVMCFunctionTable {
    MPVMCFunction functions[4];
} MPVMCFunctionTable;

struct MPVMCContext {
    MPVMCFunctionTable functions08;
    u8 unused_gap_bytes[4];
    f64 *block_output; /* 0x14: MPVCDEC_SkipPMacroblocks gathers 8x8 blocks here from reference0 */
    u8 *destination;   /* 0x18 */
    s32 block_stride;
    s32 reference_stride; /* 0x20 */
    const u8 *reference0;
    const u8 *reference1;
    u8 unused_bytes[8];
    MPVMCFunctionTable functions16; /* 0x34 */
};

typedef struct MPVMacroblockSources {
    u8 *clip; /* clip_base */
    s16 *residual;
    u8 *prediction0;
    u8 *prediction1;
} MPVMacroblockSources;

typedef struct MPVOutputBlock {
    u8 *destination;
    s32 stride;
} MPVOutputBlock;

typedef struct MPVOutputBlocks {
    s32 count;
    MPVOutputBlock blocks[6];
} MPVOutputBlocks;

/* The picture attributes MPV_GetPicAtr copies out (20 words). */
typedef struct MPVPictureAttributes {
    s32 width;
    s32 height;
    s32 macroblocks_per_row;
    s32 macroblock_rows;
    s32 frame_rate_code;
    s32 temporal_reference;
    s32 picture_type;
    s32 drop_frame_flag;
    s32 time_code_hours;
    s32 time_code_minutes;
    s32 time_code_seconds;
    s32 time_code_pictures;
    s32 group_count;
    s32 picture_structure; /* initialised to 3 */
    s32 chroma_format; /* 1 */
    s32 progressive_frame; /* -1 */
    s32 copied_word_40; /* -1 */
    s32 copied_word_44; /* -1 */
    s32 chroma_position_h; /* 1 */
    s32 chroma_position_v; /* 1 */
} MPVPictureAttributes;

/* MPV_SetCond/MPV_GetCond values: [3] motion compensation table, [5] output block count switch, [7] copied to
 * callback_countdown, [8]/[9] the macroblock callback and its argument (stored as integers, as the library does). */
typedef struct MPVConditionState {
    intptr_t conditions[16];
    MPVPictureAttributes picture; /* 0x40 */
} MPVConditionState;

typedef void (*MPVErrorCallback)(void *object, s32 error);

typedef struct MPVErrorInfo {
    MPVErrorCallback callback;
    void *callback_object;
    s32 last_error;
    s32 error_count; /* pending errors met */
    s32 recovered_count; /* of these, the ones decoding went on after */
} MPVErrorInfo;

typedef struct MPVPlaneSet {
    u8 *planes[3];
    s16 chroma_stride;
    s16 luma_stride;
} MPVPlaneSet;

typedef struct MPVFrameBuffers {
    MPVPlaneSet forward;
    MPVPlaneSet backward;
    f64 *output_rfb; /* advanced by one decoded macroblock (48 rows of 8 bytes) at a time */
    MPVPictureAttributes *picture_info;
    s32 error_count;
    s32 recovered_count;
} MPVFrameBuffers;

typedef struct MPVYccPlane {
    u8 *chroma0;
    u8 *chroma1;
    u8 *luma;
    s16 chroma_stride;
    s16 luma_stride;
} MPVYccPlane;

typedef struct MPVMotionInfo {
    s32 full_pel;
    s32 r_size;
    s32 shift;
    s32 limit;
    s32 previous_horizontal;
    s32 previous_vertical;
    s32 horizontal;
    s32 vertical;
    u8 unused_bytes[4];
} MPVMotionInfo;

typedef struct MPVBlockOffsets {
    s32 chroma;
    s32 luma;
} MPVBlockOffsets;

typedef struct MPVMacroblockPosition {
    s8 row;
    s8 column;
} MPVMacroblockPosition;

typedef void (*MPVOffsetFunction)(MPVContext *context, s32 index, MPVBlockOffsets *offsets, MPVPlaneSet *planes);

typedef struct MPVTransformWorkspace {
    DctFsriBlock blocks[6];     /* 0x000 */
    f32 coefficients[6][64];    /* 0x300 */
} MPVTransformWorkspace;

typedef struct MPVUserStream {
    SJ *stream;
    void (*callback)(void *argument, s32 index);
    void *callback_argument;
} MPVUserStream;

/* MPVABDEC_IntraBlock/MPVABDEC_NintraBlock, which read the handle through their decoder view MPVABDECContext. */
typedef s32 (*MPVBlockDecoder)(MPVContext *context, MPVCodingBlock *block);

typedef struct MPVPictureUserBuffer {
    void *buffer;
    s32 capacity;
    s32 size;
} MPVPictureUserBuffer;

struct MPVContext {
    MPVBitReader bit_reader;
    const u32 *run_level_8; /* 0x010 */
    const s16 *run_level_4;
    const s16 *run_level_2;
    const s16 *run_level_1;
    const s16 *run_level_0a;
    const s16 *run_level_0b;
    const s16 *run_level_0c;
    /* MPVIndexWork members */
    const s8 *scan; /* 0x02C */
    const u16 *dc_sign_masks;
    const f32 *coefficient_scale;
    const u8 *group_table;
    const MPVRunLevelEntry *run_levels;
    u8 *clip_base; /* 0x040 */
    MPVCodingWorkspace coding; /* 0x044 */
    DctFsriParams dct_state;   /* 0x078 */
    MPVMCContext mc;           /* 0x0CC */
    MPVMacroblockSources sources; /* 0x110 */
    MPVOutputBlocks output_blocks; /* 0x120 */
    MPVOutputBlocks secondary_output_blocks; /* 0x154 */
    s32 state; /* 0x188: 1 free, 2 in use */
    s32 cleared_word_after_state;
    MPVConditionState condition_state; /* 0x190 */
    MPVErrorInfo error_info;           /* 0x220 */
    MPVFrameBuffers frame_buffers;     /* 0x234 */
    MPVYccPlane output;                /* 0x264 */
    u32 aspect_ratio; /* 0x274 */
    s32 bit_rate;
    s32 vbv_buffer_units;
    u32 constrained_parameters;
    s32 link_flag_0; /* 0x284 */
    s32 link_flag_1;
    s32 vbv_delay;
    MPVOffsetFunction get_offsets; /* 0x290 */
    void (*decode_macroblock)(MPVContext *, SJ *);
    void (*skip_macroblocks)(MPVContext *, s32); /* 0x298 */
    s32 (*decode_intra_blocks)(MPVContext *);
    s32 (*decode_nonintra_blocks)(MPVContext *);
    void (*reconstruct_intra)(MPVContext *);
    void (*reconstruct_skipped)(MPVContext *);
    void (*reconstruct_backward)(MPVContext *);
    void (*reconstruct_forward)(MPVContext *);
    void (*reconstruct_bidirect)(MPVContext *);
    s32 cleared_word_before_quantizer;
    u32 quantizer_scale; /* 0x2BC */
    MPVMotionInfo forward_motion;  /* 0x2C0 */
    MPVMotionInfo backward_motion; /* 0x2E4 */
    s32 macroblock_index; /* 0x308 */
    s32 last_macroblock_index;
    u32 macroblock_type;
    s32 cbp_mask;
    s32 dc_predictor_y; /* 0x318 */
    s32 dc_predictor_cb;
    s32 dc_predictor_cr;
    DctFsriBlock *dct_output_blocks[6]; /* 0x324 */
    s32 unused_before_transform;
    MPVTransformWorkspace transform __attribute__((aligned(32))); /* 0x340 */
    u8 intra_quant_matrix[64];       /* 0xC40 */
    u8 nonintra_quant_matrix[64];    /* 0xC80 */
    u8 prediction[0x600];            /* 0xCC0: motion compensation and IDCT workspace */
    s32 error_pending;
    s32 error_total;
    SJCK chunk;  /* 0x12C8 */
    s32 chunk_bit_offset; /* 0x12D0 */
    s32 stream_type; /* 2: MPEG-2 (M2V) stream */
    s32 stc_code_0;
    s32 stc_code_1;
    s32 stc_code_2;
    s32 intra_dc_precision;
    MPVBlockDecoder decode_intra_block; /* 0x12E8 */
    MPVBlockDecoder decode_nonintra_block;
    u8 unused_before_callback_countdown[4];
    s32 callback_countdown; /* conditions[7] */
    s8 *y_dc_size; /* 0x12F8 */
    s8 *chroma_dc_size;
    void *m2v_handle; /* 0x1300 */
    s32 user_data_index;
    MPVUserStream user_streams[4];      /* 0x1308 */
    MPVPictureUserBuffer picture_user;  /* 0x1338 */
    /* Block position of each macroblock (MPVCDEC_GetMacroblockOffset). The library steps its handle table and invalidates
     * each handle in 0x2000-byte slots, so the table fills the slot. */
    MPVMacroblockPosition macroblock_positions[(0x2000 - 0x1344) / 2]; /* 0x1344 */
};

/* The library's work area: one slot for each handle and one for the library itself, aligned to 32 bytes. */
#define MPV_SLOT_SIZE sizeof(MPVContext)
#define MPV_WORK_SIZE(max_handles) (((max_handles) + 1) * MPV_SLOT_SIZE + 0x20)

s32 MPV_ReportError(MPVContext *handle, s32 error); /* MPVERR_SetCode */
s32 MPV_CheckHandle(MPVContext *handle);            /* MPVLIB_CheckHn: 0 when the handle is in use, else -1 */
void MPV_InitErrInfo(MPVErrorInfo *info);           /* MPVERR_InitErrInf */

#ifdef __MWERKS__
typedef char MPVIndexWorkSizeCheck[sizeof(MPVIndexWork) == 0x1B0 ? 1 : -1];
typedef char MPVCacheWorkSizeCheck[sizeof(MPVCacheWork) == 0xB60 ? 1 : -1];
typedef char MPVPictureAttributesSizeCheck[sizeof(MPVPictureAttributes) == 0x50 ? 1 : -1];
typedef char MPVTransformWorkspaceSizeCheck[sizeof(MPVTransformWorkspace) == 0x900 ? 1 : -1];
typedef char MPVContextOutputCheck[(int)&((MPVContext *)0)->output == 0x264 ? 1 : -1];
typedef char MPVContextPredictionCheck[(int)&((MPVContext *)0)->prediction == 0xCC0 ? 1 : -1];
typedef char MPVContextPictureUserCheck[(int)&((MPVContext *)0)->picture_user == 0x1338 ? 1 : -1];
typedef char MPVContextSizeCheck[sizeof(MPVContext) == 0x2000 ? 1 : -1];
#endif

#endif
