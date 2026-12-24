#include "dolphin/os_address.h"
#include "types.h"
#include "sofdec/mpv_tables.h"
#include "ppc_ops.h"
#include "sofdec/mpvabdec.h"
#include "ppc_lc.h"
#include "rel/movie_module/mpv_state.h"
#include "sofdec/mpv_context.h"

extern u8 *mpv_clip_base;

/* The library work (mpvlib_libwork): default conditions, flags and the handle table. */
typedef struct MovieManager {
    intptr_t conditions[16];
    u32 unused_word;
    s32 use_alias;
    u32 hid2;
    u8 *work;
    u8 *cache;
    s32 count;
    MPVContext *objects;
} MovieManager;

extern void MPV_DefaultCallback(void);
extern void MPVM2V_Destroy(void *context);
extern void UTY_MemcpyD(u32 *dst, u32 *src, u32 count);
extern void MPVCMC_InitSecondaryBlocks(MPVContext *handle);
extern void MPV_SetPicUsrBuf(MPVContext *handle, void *buffer, s32 capacity);
extern void MPV_SetUsrSj(MPVContext *handle, s32 index, SJ *stream, void *callback, void *argument);
#include "sofdec/mpv.h"
extern void DCT_FsriClearParams(DctFsriParams *params);
extern void *MPVM2V_Create(void);
extern void MPVM2V_Finish(void);

typedef struct MovieDefaultConfig {
    uintptr_t conditions[8];
    void (*callback)(void);
    uintptr_t upper_conditions[7];
    uintptr_t magic; /* 0x5A5A5A5A, checked by MPV_Init */
} MovieDefaultConfig;

const char mpv_version_string[] =
    "\nCRI MPV/GC Ver.1.852 Build:May  9 2003 15:17:54\n\0"
    "Append: MW2407 GC05Sep2002Patch3\n";

const MovieDefaultConfig mpv_default_conditions = {
    { 0, 1, 1, 0, 0, 0, 1, 0x7FFFFFFF },
    MPV_DefaultCallback,
    { 0, 0, 0, 0, 0, 0, 0 },
    0x5A5A5A5A,
};

extern s32 MPVVLC_IsVlcSizErr(void);
extern void UTY_MemsetDword(u32 *dst, u32 value, u32 count);
extern void MPV_ResetGlobalErrInfo(void);
extern void MPV_FrmStub(void);
extern void MPVVLC_InitTables(u8 *vlc);
extern void MPV_InitBlockDecode(MPVIndexWork *work);
extern void MPVUMC_InitFuncTables(void);
extern void DCT_FsriInit(void);
extern void DCT_FsriInitScaleTbl(float scale_table[64]);
extern void MPVM2V_Init(void);
MPVContext *MPV_InitHandle(MPVContext *handle);

/* CRI's source order: the functions are in the reverse of their address order, as in the CC0 MK Deception
 * decomp's mpv_lib.c, and the file is built with deferred inlining (`-inline auto,deferred`, the flags MK
 * Deception uses for this file), which emits the functions, and the work area in .bss, in reverse order. */
static const char *mpv_version;
MovieManager mpv_library_work;
MpvLastHandle mpv_last_handle;
u8 *mpv_clip_base;
static u8 mpv_clip[1024];
static s32 mpv_use_locked_cache;

static inline s32 mpv_chk_env(void) {
    u32 block_size = 0x340;
    u32 handle_size = sizeof(MPVContext);
    if ((block_size & 0x1F) != 0) {
        return MPV_ReportError(0, (s32)0xFF03FF01);
    }
    if (MPVVLC_IsVlcSizErr() != 0) {
        return MPV_ReportError(0, (s32)0xFF03FF03);
    }
    if (handle_size > MPV_SLOT_SIZE) {
        return MPV_ReportError(0, (s32)0xFF03FF01);
    }
    if (mpv_default_conditions.magic != 0x5A5A5A5A) {
        return MPV_ReportError(0, (s32)0xFF03FF02);
    }
    return 0;
}

static inline void mpv_init_clip(u8 *lc_clip) {
    s32 i;
    u8 *p = mpv_clip;
    for (i = 0; i < 384; i++) {
        *p++ = 0;
    }
    for (i = 0; i < 256; i++) {
        *p++ = (u8)i;
    }
    for (i = 0; i < 384; i++) {
        *p++ = 0xFF;
    }
    mpv_clip_base = &mpv_clip[384];
    if (lc_clip != 0) {
        UTY_MemcpyD((u32 *)lc_clip, (u32 *)mpv_clip, 0x100);
        mpv_clip_base = lc_clip + 384;
    }
}

s32 MPV_Init(s32 max_handles, void *work_buf) {
    s32 err;
    u32 hid2;
    uintptr_t buf;
    u8 *work_end;
    uintptr_t aligned;
    u8 *lc_buf;
    s32 i;
    MPVContext *obj;
    s32 n;

    mpv_version = mpv_version_string;
    err = mpv_chk_env();
    if (err != 0) {
        if (err == (s32)0xFF03FF05) {
            return err;
        }
        while (1) {
        }
    }

    /* Read Gekko HID2 before testing the locked-cache enable bit. */
#ifdef __MWERKS__
    asm {
        mfspr r0, 920
        stw r0, hid2
    }
#else
    hid2 = 0;
#endif
    if (mpv_use_locked_cache == 0) {
        hid2 &= ~0x10000000;
    }
    mpv_library_work.hid2 = hid2;

    buf = (uintptr_t)work_buf;
    if ((s32)mpv_library_work.use_alias != 0) {
        buf |= 0x02000000;
    }
    aligned = OSRoundUp32B(buf);
    UTY_MemsetDword((u32 *)aligned, 0, (u32)(max_handles * MPV_SLOT_SIZE + MPV_SLOT_SIZE) >> 2);

    work_end = (u8 *)aligned + max_handles * MPV_SLOT_SIZE;
    lc_buf = work_end + MPV_SLOT_SIZE - sizeof(MPVCacheWork);
    if ((mpv_library_work.hid2 & 0x10000000) != 0) {
        s32 off = 0;
        for (i = 91; i != 0; i--) {
            ppc_dcbi(lc_buf, off);
            ppc_dcbz_l(lc_buf, off);
            off += 32;
        }
    }

    UTY_MemcpyD((u32 *)mpv_library_work.conditions, (u32 *)&mpv_default_conditions,
                sizeof(mpv_library_work.conditions) / 4);
    mpv_library_work.work = work_end;
    mpv_library_work.cache = lc_buf;
    mpv_library_work.count = max_handles;
    mpv_library_work.objects = (MPVContext *)aligned;

    MPV_ResetGlobalErrInfo();
    MPV_FrmStub();
    MPVVLC_InitTables(((MPVCacheWork *)lc_buf)->vlc);
    MPV_InitBlockDecode((MPVIndexWork *)lc_buf);
    MPVUMC_InitFuncTables();

    mpv_init_clip(((MPVCacheWork *)lc_buf)->clip);

    n = (s32)mpv_library_work.count;
    obj = mpv_library_work.objects;
    for (i = 0; i < n; i++) {
        obj->state = 1;
        obj++;
    }

    DCT_FsriInit();
    DCT_FsriInitScaleTbl(((MPVIndexWork *)lc_buf)->coefficient_scale);
    MPVM2V_Init();
    return 0;
}

void MPV_Finish(void) {
    u32 i;
    s32 offset;
    void *buffer;

    MPVM2V_Finish();
    buffer = mpv_library_work.cache;
    if ((mpv_library_work.hid2 & 0x10000000) != 0) {
        offset = 0;
        for (i = 91; i != 0; i--) {
            ppc_dcbi(buffer, offset);
            offset += 32;
        }
    }
}

static inline MPVContext *movie_find_slot(void) {
    MPVContext *slot;
    s32 n;

    slot = mpv_library_work.objects;
    for (n = mpv_library_work.count; n > 0; n--) {
        if (slot->state == 1) {
            return slot;
        }
        slot++;
    }
    return NULL;
}

static inline void movie_lc_clear(void *slot) {
    void *p;
    s32 off;
    u32 i;
    p = slot;

    if ((mpv_library_work.hid2 & 0x10000000) != 0) {
        off = 0;
        for (i = 256; i != 0; i--) {
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
        }
    }
}

MPVContext *MPV_Create(void) {
    MPVContext *slot;

    slot = movie_find_slot();
    if (!slot) {
        return NULL;
    }
    movie_lc_clear(slot);
    slot = MPV_InitHandle(slot);
    slot->m2v_handle = MPVM2V_Create();
    return slot;
}

static inline void mpvlib_InitPicAtr(MPVPictureAttributes *picture) {
    picture->width = 0;
    picture->height = 0;
    picture->macroblocks_per_row = 0;
    picture->macroblock_rows = 0;
    picture->frame_rate_code = 0;
    picture->temporal_reference = 0;
    picture->picture_type = 0;
    picture->drop_frame_flag = 0;
    picture->time_code_hours = 0;
    picture->time_code_minutes = 0;
    picture->time_code_seconds = 0;
    picture->time_code_pictures = 0;
    picture->group_count = 0;
    picture->picture_structure = 3;
    picture->chroma_format = 1;
    picture->progressive_frame = -1;
    picture->copied_word_40 = -1;
    picture->copied_word_44 = -1;
    picture->chroma_position_h = 1;
    picture->chroma_position_v = 1;
}

MPVContext *MPV_InitHandle(MPVContext *handle) {
    MPVIndexWork *work = (MPVIndexWork *)mpv_library_work.cache;
    DctFsriParams *dct;
    s32 i;

    handle->run_level_8 = mpvvlc_run_level_8;
    handle->run_level_4 = mpvvlc_run_level_4 - 8;
    handle->run_level_2 = mpvvlc_run_level_2 - 16;
    handle->run_level_1 = mpvvlc_run_level_1 - 16;
    handle->run_level_0a = mpvvlc_run_level_0a;
    handle->run_level_0b = mpvvlc_run_level_0b;
    handle->run_level_0c = mpvvlc_run_level_0c;
    handle->group_table = work->group_table;
    handle->run_levels = work->run_levels;
    handle->scan = work->scan;
    handle->dc_sign_masks = work->dc_sign_masks;
    handle->coefficient_scale = work->coefficient_scale;
    handle->clip_base = mpv_clip_base;
    handle->sources.clip = handle->clip_base;
    handle->sources.residual = handle->transform.blocks[0].samples;
    handle->sources.prediction0 = handle->prediction;
    handle->sources.prediction1 = handle->sources.prediction0 + 0x180;
    handle->dct_output_blocks[0] = &handle->transform.blocks[2];
    handle->dct_output_blocks[1] = &handle->transform.blocks[3];
    handle->dct_output_blocks[2] = &handle->transform.blocks[4];
    handle->dct_output_blocks[3] = &handle->transform.blocks[5];
    handle->dct_output_blocks[4] = &handle->transform.blocks[0];
    handle->dct_output_blocks[5] = &handle->transform.blocks[1];
    handle->cleared_word_before_quantizer = 0;
    handle->cleared_word_after_state = 0;
    UTY_MemcpyD((u32 *)handle->condition_state.conditions, (u32 *)mpv_library_work.conditions,
                sizeof(mpv_library_work.conditions) / 4);
    MPV_InitErrInfo(&handle->error_info);
    MPVCMC_InitSecondaryBlocks(handle);
    dct = &handle->dct_state;
    DCT_FsriClearParams(dct);
    dct->workspace = (f32 *)handle->prediction;
    dct->coefficients = handle->transform.coefficients[0];
    dct->output_blocks = handle->dct_output_blocks;
    mpvlib_InitPicAtr(&handle->condition_state.picture);
    handle->error_pending = 0;
    handle->error_total = 0;
    handle->y_dc_size = mpvvlc_y_dcsiz;
    handle->chroma_dc_size = mpvvlc_c_dcsiz;
    handle->stream_type = 0;
    handle->stc_code_0 = 0;
    handle->stc_code_1 = 0;
    handle->stc_code_2 = 0;
    handle->intra_dc_precision = 0;
    handle->decode_intra_block = MPVABDEC_IntraBlock;
    handle->decode_nonintra_block = MPVABDEC_NintraBlock;
    handle->callback_countdown = handle->condition_state.conditions[7];
    for (i = 0; i < 4; i++) {
        MPV_SetUsrSj(handle, i, 0, 0, 0);
    }
    MPV_SetPicUsrBuf(handle, 0, 0);
    handle->state = 2;
    return handle;
}

void MPV_GetDecodeCounts(MPVContext *movie, s32 *decoded, s32 *skipped) {
    *decoded = movie->dct_state.decoded;
    *skipped = movie->dct_state.skipped;
}

s32 MPV_Destroy(MPVContext *handle) {
    u32 i;
    s32 offset;
    s32 status;
    MPVContext *movie;

    movie = handle;
    mpv_last_handle.handle = movie;
    if (movie == 0) {
        status = -1;
    } else if (movie->state != 2) {
        status = -1;
    } else {
        status = 0;
    }
    if (status != 0) {
        return MPV_ReportError(0, 0xFF030201);
    }
    MPVM2V_Destroy(movie);
    if ((mpv_library_work.hid2 & 0x10000000) != 0) {
        offset = 0;
        for (i = 256; i != 0; i--) {
            ppc_dcbi(movie, offset);
            offset += 32;
        }
    }
    movie->state = 1;
    return 0;
}

// MPV_DefaultCallback: empty in retail (single blr).
void MPV_DefaultCallback(void) {
}

s32 MPV_SetCondition(MPVContext *movie, s32 index, intptr_t value) {
    intptr_t *conditions = 0;
    MovieManager *manager;
    s32 count;
    MPVContext *object;
    s32 i;
    s32 result;

    if (index == 8 && value == 0) {
        value = (intptr_t)MPV_DefaultCallback;
    }
    if (movie == 0) {
        manager = &mpv_library_work;
        count = manager->count;
        object = manager->objects;
        for (i = 0; i < count; i++) {
            if (object->state == 2) {
                object->condition_state.conditions[index] = value;
            }
            object++;
        }
        conditions = mpv_library_work.conditions;
    } else {
        mpv_last_handle.handle = movie;
        if (movie == 0) {
            result = -1;
        } else if (movie->state != 2) {
            result = -1;
        } else {
            result = 0;
        }
        if (result != 0) {
            return MPV_ReportError(0, 0xff030202);
        }
        conditions = movie->condition_state.conditions;
    }
    conditions[index] = value;
    return 0;
}

s32 MPV_CheckHandle(MPVContext *handle) {
    s32 state;

    mpv_last_handle.handle = handle;
    if (handle == 0) {
        return -1;
    }
    state = handle->state;
    return ((state - 2) | (2 - state)) >> 31;
}
