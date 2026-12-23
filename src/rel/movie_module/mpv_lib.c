#include "types.h"
#include "sofdec/mpv_tables.h"
#include "ppc_ops.h"
#include "sofdec/mpvabdec.h"
#include "ppc_lc.h"
#include "rel/movie_module/mpv_state.h"
#include "sofdec/mpv_context.h"

extern u8 *lbl_12_bss_527C;

/* The library work (mpvlib_libwork): default conditions, flags and the handle table. */
typedef struct MovieManager {
    s32 callbacks[16];
    u32 unk_40;
    s32 use_alias;
    u32 hid2;
    u8 *work;
    u8 *cache;
    s32 count;
    MPVContext *objects;
} MovieManager;

extern void MPV_DefaultCallback(void);
extern void MPVM2V_Destroy();
extern void UTY_MemcpyD(u32 *dst, u32 *src, u32 size);
extern void MPV_CMC_InitSecondaryBlocks(MPVContext *handle);
extern void MPV_SetPicUsrBuf(MPVContext *handle, void *buffer, s32 capacity);
extern void MPV_SetUsrSj(MPVContext *handle, s32 index, SJ *stream, void *callback, void *argument);
#include "sofdec/mpv.h"
extern void DCT_FsriClearParams(DctFsriParams *params);
extern int MPVM2V_Create(void);
extern void MPVM2V_Finish(void);

typedef struct MovieDefaultConfig {
    u32 unk_0[8];
    void (*callback)(void);
    u32 unk_24[7];
    u32 magic; /* 0x5A5A5A5A, checked by MPV_Init */
} MovieDefaultConfig;

const char lbl_12_rodata_890[] =
    "\nCRI MPV/GC Ver.1.852 Build:May  9 2003 15:17:54\n\0"
    "Append: MW2407 GC05Sep2002Patch3\n";

const MovieDefaultConfig lbl_12_rodata_8E4 = {
    { 0, 1, 1, 0, 0, 0, 1, 0x7FFFFFFF },
    MPV_DefaultCallback,
    { 0, 0, 0, 0, 0, 0, 0 },
    0x5A5A5A5A,
};

extern s32 MPVVLC_IsVlcSizErr(void);
extern void UTY_MemsetD(u32 *dst, u32 value, u32 count);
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
MovieManager lbl_12_bss_528C;
MovieSelection lbl_12_bss_5280;
u8 *lbl_12_bss_527C;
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
    if (handle_size > 0x2000) {
        return MPV_ReportError(0, (s32)0xFF03FF01);
    }
    if (lbl_12_rodata_8E4.magic != 0x5A5A5A5A) {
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
    lbl_12_bss_527C = &mpv_clip[384];
    if (lc_clip != 0) {
        UTY_MemcpyD((u32 *)lc_clip, (u32 *)mpv_clip, 0x100);
        lbl_12_bss_527C = lc_clip + 384;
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

    mpv_version = lbl_12_rodata_890;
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
    lbl_12_bss_528C.hid2 = hid2;

    buf = (uintptr_t)work_buf;
    if ((s32)lbl_12_bss_528C.use_alias != 0) {
        buf |= 0x02000000;
    }
    aligned = (buf + 0x1F) & ~0x1F;
    UTY_MemsetD((u32 *)aligned, 0, (u32)(max_handles * 0x2000 + 0x2000) >> 2);

    work_end = (u8 *)aligned + max_handles * 0x2000;
    lc_buf = work_end + 0x14A0;
    if ((lbl_12_bss_528C.hid2 & 0x10000000) != 0) {
        s32 off = 0;
        for (i = 91; i != 0; i--) {
            ppc_dcbi(lc_buf, off);
            ppc_dcbz_l(lc_buf, off);
            off += 32;
        }
    }

    UTY_MemcpyD((u32 *)lbl_12_bss_528C.callbacks, (u32 *)&lbl_12_rodata_8E4, 0x10);
    lbl_12_bss_528C.work = work_end;
    lbl_12_bss_528C.cache = lc_buf;
    lbl_12_bss_528C.count = max_handles;
    lbl_12_bss_528C.objects = (MPVContext *)aligned;

    MPV_ResetGlobalErrInfo();
    MPV_FrmStub();
    MPVVLC_InitTables(lc_buf + 0x1B0);
    MPV_InitBlockDecode((MPVIndexWork *)lc_buf);
    MPVUMC_InitFuncTables();

    mpv_init_clip(lc_buf + 0x760);

    n = (s32)lbl_12_bss_528C.count;
    obj = lbl_12_bss_528C.objects;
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
    u32 v0;
    s32 v1;
    void *buffer;

    MPVM2V_Finish();
    buffer = (void *)lbl_12_bss_528C.cache;
    if ((lbl_12_bss_528C.hid2 & 0x10000000) != 0) {
        v1 = 0;
        for (v0 = 91; v0 != 0; v0--) {
            ppc_dcbi(buffer, v1);
            v1 += 32;
        }
    }
}

static inline MPVContext *movie_find_slot(void) {
    MPVContext *slot;
    s32 n;

    slot = lbl_12_bss_528C.objects;
    for (n = lbl_12_bss_528C.count; n > 0; n--) {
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

    if ((lbl_12_bss_528C.hid2 & 0x10000000) != 0) {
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
    slot->m2v_handle = (void *)MPVM2V_Create();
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
    picture->field_34 = 3;
    picture->field_38 = 1;
    picture->field_3C = -1;
    picture->field_40 = -1;
    picture->field_44 = -1;
    picture->field_48 = 1;
    picture->field_4C = 1;
}

MPVContext *MPV_InitHandle(MPVContext *handle) {
    MPVIndexWork *work = (MPVIndexWork *)lbl_12_bss_528C.cache;
    DctFsriParams *dct;
    s32 i;

    handle->run_level_8 = lbl_12_bss_68F0;
    handle->run_level_4 = lbl_12_bss_68F4 - 8;
    handle->run_level_2 = lbl_12_bss_68F8 - 16;
    handle->run_level_1 = lbl_12_bss_68FC - 16;
    handle->run_level_0a = lbl_12_bss_6900;
    handle->run_level_0b = lbl_12_bss_6904;
    handle->run_level_0c = lbl_12_bss_6908;
    handle->group_table = work->group_table;
    handle->run_levels = work->run_levels;
    handle->scan = work->scan;
    handle->dc_sign_masks = work->dc_sign_masks;
    handle->coefficient_scale = work->coefficient_scale;
    handle->clip_base = lbl_12_bss_527C;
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
    handle->field_2B8 = 0;
    handle->field_18C = 0;
    UTY_MemcpyD((u32 *)handle->condition_state.conditions, (u32 *)lbl_12_bss_528C.callbacks, 16);
    MPV_InitErrInfo(&handle->error_info);
    MPV_CMC_InitSecondaryBlocks(handle);
    dct = &handle->dct_state;
    DCT_FsriClearParams(dct);
    dct->workspace = (f32 *)handle->prediction;
    dct->coefficients = handle->transform.coefficients[0];
    dct->output_blocks = handle->dct_output_blocks;
    mpvlib_InitPicAtr(&handle->condition_state.picture);
    handle->field_12C0 = 0;
    handle->field_12C4 = 0;
    handle->y_dc_size = lbl_12_bss_6918;
    handle->chroma_dc_size = lbl_12_bss_6914;
    handle->field_12D4 = 0;
    handle->stc_code_0 = 0;
    handle->stc_code_1 = 0;
    handle->stc_code_2 = 0;
    handle->field_12E4 = 0;
    handle->decode_intra_block = (MPVBlockDecoder)MPVABDEC_IntraBlock;
    handle->decode_nonintra_block = (MPVBlockDecoder)MPVABDEC_NintraBlock;
    handle->field_12F4 = handle->condition_state.conditions[7];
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
    u32 v0;
    s32 v1;
    s32 t0;
    MPVContext *movie;

    movie = handle;
    lbl_12_bss_5280.movie = movie;
    if (movie == 0) {
        t0 = -1;
    } else if (movie->state != 2) {
        t0 = -1;
    } else {
        t0 = 0;
    }
    if (t0 != 0) {
        return MPV_ReportError(0, 0xFF030201);
    }
    MPVM2V_Destroy(movie);
    if ((lbl_12_bss_528C.hid2 & 0x10000000) != 0) {
        v1 = 0;
        for (v0 = 256; v0 != 0; v0--) {
            ppc_dcbi((void *)movie, v1);
            v1 += 32;
        }
    }
    movie->state = 1;
    return 0;
}

// MPV_DefaultCallback: empty in retail (single blr).
void MPV_DefaultCallback(void) {
}

s32 MPV_SetCondition(MPVContext *movie, s32 index, intptr_t value) {
    s32 *conditions = 0;
    MovieManager *manager;
    s32 count;
    MPVContext *object;
    s32 i;
    s32 result;

    if (index == 8 && value == 0) {
        value = (intptr_t)MPV_DefaultCallback;
    }
    if (movie == 0) {
        manager = &lbl_12_bss_528C;
        count = manager->count;
        object = manager->objects;
        for (i = 0; i < count; i++) {
            if (object->state == 2) {
                object->condition_state.conditions[index] = value;
            }
            object++;
        }
        conditions = lbl_12_bss_528C.callbacks;
    } else {
        lbl_12_bss_5280.movie = movie;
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

    lbl_12_bss_5280.movie = handle;
    if (handle == 0) {
        return -1;
    }
    state = handle->state;
    return ((state - 2) | (2 - state)) >> 31;
}
