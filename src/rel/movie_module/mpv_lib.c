#include "types.h"
#include "ppc_ops.h"
#include "sofdec/mpvabdec.h"
#include "ppc_lc.h"
#include "rel/movie_module/mpv_state.h"

extern u8 *lbl_12_bss_527C;

struct fn_12_CCC4_lbl_12_bss_6900 {
    u32 unk_0;
};

struct fn_12_CCC4_lbl_12_bss_6904 {
    u32 unk_0;
};

struct fn_12_CCC4_lbl_12_bss_6908 {
    u32 unk_0;
};

typedef s32 MovieCallback;

typedef struct MovieObject {
    u8 pad_0000[0x188];
    s32 state;
    u8 pad_018c[4];
    MovieCallback callbacks[16];
    u8 pad_01D0[0x2000 - 0x1D0];
} MovieObject;
extern void fn_12_CBC4(void);
extern s32 fn_12_A660(s32, s32);
extern void fn_12_20178();
extern struct fn_12_CCC4_lbl_12_bss_6900 lbl_12_bss_6900;
extern struct fn_12_CCC4_lbl_12_bss_6904 lbl_12_bss_6904;
extern struct fn_12_CCC4_lbl_12_bss_6908 lbl_12_bss_6908;
extern void fn_12_33364(u32 *dst, u32 *src, u32 size);
extern u32 fn_12_8B4C(u32);
extern u32 fn_12_A774(u32);
extern void fn_12_CA84(MovieObject *self, u32 value_1338, u32 value_133c);
extern u32 fn_12_CA98(u32, u32, u32, u32, u32);
extern u32 lbl_12_bss_68F0;
extern u32 lbl_12_bss_68F4;
extern u32 lbl_12_bss_68F8;
extern u32 lbl_12_bss_68FC;
extern u32 lbl_12_bss_6914;
extern u32 lbl_12_bss_6918;
extern void fn_12_5548(void *dst);
extern u32 fn_12_CCC4(u32 arg0);
extern int fn_12_2017C(void);
extern void fn_12_20184(void);

typedef struct MovieDefaultConfig {
    u32 unk_0[8];
    void (*callback)(void);
    u32 unk_24[7];
    u32 magic; /* 0x5A5A5A5A, checked by fn_12_D0B8 */
} MovieDefaultConfig;

const char lbl_12_rodata_890[] =
    "\nCRI MPV/GC Ver.1.852 Build:May  9 2003 15:17:54\n\0"
    "Append: MW2407 GC05Sep2002Patch3\n";

const MovieDefaultConfig lbl_12_rodata_8E4 = {
    { 0, 1, 1, 0, 0, 0, 1, 0x7FFFFFFF },
    fn_12_CBC4,
    { 0, 0, 0, 0, 0, 0, 0 },
    0x5A5A5A5A,
};

/* --- rel/movie_module/fn_12_CAB4.c --- */

s32 fn_12_CAB4(u32 arg0) {
    u32 v0;
    u32 v1;
    lbl_12_bss_5280.movie = arg0;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = -1;
    return v0;
    }
    v1 = *(u32 *)((u8 *)v0 + 392);
    v0 = (v1 - 2);
    v0 = ((s32)(v0 | (2 - v1)) >> 31);
    return v0;
}

/* --- rel/movie_module/fn_12_CAE4.c --- */

typedef struct MovieManager {
    MovieCallback callbacks[16];
    u32 unk_40;
    s32 use_alias;
    u32 hid2;
    u8 *work;
    u8 *cache;
    s32 count;
    MovieObject *objects;
} MovieManager;

extern MovieManager lbl_12_bss_528C;
s32 fn_12_CAE4(MovieObject *movie, s32 index, MovieCallback callback) {
    MovieCallback *callbacks = 0;
    MovieManager *manager;
    s32 count;
    MovieObject *object;
    s32 i;
    s32 result;
    MovieCallback value;

    value = callback;
    if (index == 8 && callback == 0) {
        value = (s32)fn_12_CBC4;
    }
    if (movie == 0) {
        manager = &lbl_12_bss_528C;
        count = manager->count;
        object = manager->objects;
        for (i = 0; i < count; i++) {
            if (object->state == 2) {
                object->callbacks[index] = value;
            }
            object++;
        }
        callbacks = lbl_12_bss_528C.callbacks;
    } else {
        lbl_12_bss_5280.movie = (u32)movie;
        if (movie == 0) {
            result = -1;
        } else if (movie->state != 2) {
            result = -1;
        } else {
            result = 0;
        }
        if (result != 0) {
            return fn_12_A660(0, 0xff030202);
        }
        callbacks = movie->callbacks;
    }
    callbacks[index] = value;
    return 0;
}

/* --- rel/movie_module/fn_12_CBC4.c --- */
// fn_12_CBC4: empty in retail (single blr).
void fn_12_CBC4(void) {
}

/* --- rel/movie_module/fn_12_CBC8.c --- */

s32 fn_12_CBC8(u32 arg0) {
    u32 v0;
    s32 v1;
    s32 t0;
    u32 movie;

    movie = arg0;
    lbl_12_bss_5280.movie = movie;
    if (movie == 0) {
        t0 = -1;
    } else if (*(s32 *)((u8 *)movie + 392) != 2) {
        t0 = -1;
    } else {
        t0 = 0;
    }
    if (t0 != 0) {
        return fn_12_A660(0, 0xFF030201);
    }
    fn_12_20178(movie);
    if ((lbl_12_bss_528C.hid2 & 0x10000000) != 0) {
        v1 = 0;
        for (v0 = 256; v0 != 0; v0--) {
            ppc_dcbi((void *)movie, v1);
            v1 += 32;
        }
    }
    *(u32 *)((u8 *)movie + 392) = 1;
    return 0;
}

/* --- rel/movie_module/fn_12_CCB0.c --- */
typedef struct MovieData {
    u8 unk_90[0x90];
    u32 unk_120;
    u32 unk_124;
} MovieData;

void fn_12_CCB0(const MovieData *movie, u32 *first, u32 *second) {
    *first = movie->unk_120;
    *second = movie->unk_124;
}




u32 fn_12_CCC4(u32 arg0) {
    struct fn_12_CCC4_lbl_12_bss_6900 *p_lbl_12_bss_6900;
    struct fn_12_CCC4_lbl_12_bss_6904 *p_lbl_12_bss_6904;
    struct fn_12_CCC4_lbl_12_bss_6908 *p_lbl_12_bss_6908;
    u32 v3;
    u32 v6;
    u32 v7;
    s32 v8;
    v3 = (u32)lbl_12_bss_528C.cache;
    p_lbl_12_bss_6900 = (struct fn_12_CCC4_lbl_12_bss_6900 *)&lbl_12_bss_6900;
    p_lbl_12_bss_6904 = (struct fn_12_CCC4_lbl_12_bss_6904 *)&lbl_12_bss_6904;
    p_lbl_12_bss_6908 = (struct fn_12_CCC4_lbl_12_bss_6908 *)&lbl_12_bss_6908;
    *(u32 *)((u8 *)arg0 + 16) = lbl_12_bss_68F0;
    *(u32 *)((u8 *)arg0 + 20) = (lbl_12_bss_68F4 - 16);
    *(u32 *)((u8 *)arg0 + 24) = (lbl_12_bss_68F8 - 32);
    *(u32 *)((u8 *)arg0 + 28) = (lbl_12_bss_68FC - 32);
    *(u32 *)((u8 *)arg0 + 32) = p_lbl_12_bss_6900->unk_0;
    *(u32 *)((u8 *)arg0 + 36) = p_lbl_12_bss_6904->unk_0;
    *(u32 *)((u8 *)arg0 + 40) = p_lbl_12_bss_6908->unk_0;
    *(u32 *)((u8 *)arg0 + 56) = (v3 + 352);
    *(u32 *)((u8 *)arg0 + 60) = (v3 + 384);
    *(u32 *)((u8 *)arg0 + 44) = (v3 + 32);
    *(u32 *)((u8 *)arg0 + 48) = v3;
    *(u32 *)((u8 *)arg0 + 52) = (v3 + 96);
    *(u32 *)((u8 *)arg0 + 64) = (u32)lbl_12_bss_527C;
    *(u32 *)((u8 *)arg0 + 272) = *(u32 *)((u8 *)arg0 + 64);
    *(u32 *)((u8 *)arg0 + 276) = (arg0 + 832);
    *(u32 *)((u8 *)arg0 + 280) = (arg0 + 3264);
    v6 = (*(u32 *)((u8 *)arg0 + 280) + 384);
    *(u32 *)((u8 *)arg0 + 284) = v6;
    *(u32 *)((u8 *)arg0 + 804) = (arg0 + 1088);
    *(u32 *)((u8 *)arg0 + 808) = (arg0 + 1216);
    *(u32 *)((u8 *)arg0 + 812) = (arg0 + 1344);
    *(u32 *)((u8 *)arg0 + 816) = (arg0 + 1472);
    *(u32 *)((u8 *)arg0 + 820) = (arg0 + 832);
    *(u32 *)((u8 *)arg0 + 824) = (arg0 + 960);
    *(u32 *)((u8 *)arg0 + 696) = 0;
    *(u32 *)((u8 *)arg0 + 396) = 0;
    fn_12_33364( (u32 *)(u32)((arg0 + 400)), (u32 *)lbl_12_bss_528C.callbacks, 16);
    fn_12_A774((arg0 + 544));
    fn_12_8B4C(arg0);
    v7 = (arg0 + 120);
    fn_12_5548((void *)v7);
    *(u32 *)((u8 *)v7 + 72) = (arg0 + 3264);
    *(u32 *)((u8 *)v7 + 44) = (arg0 + 1600);
    *(u32 *)((u8 *)v7 + 48) = (arg0 + 804);
    *(u32 *)((u8 *)arg0 + 464) = 0;
    *(u32 *)((u8 *)arg0 + 468) = 0;
    *(u32 *)((u8 *)arg0 + 472) = 0;
    *(u32 *)((u8 *)arg0 + 476) = 0;
    *(u32 *)((u8 *)arg0 + 480) = 0;
    *(u32 *)((u8 *)arg0 + 484) = 0;
    *(u32 *)((u8 *)arg0 + 488) = 0;
    *(u32 *)((u8 *)arg0 + 492) = 0;
    *(u32 *)((u8 *)arg0 + 496) = 0;
    *(u32 *)((u8 *)arg0 + 500) = 0;
    *(u32 *)((u8 *)arg0 + 504) = 0;
    *(u32 *)((u8 *)arg0 + 508) = 0;
    *(u32 *)((u8 *)arg0 + 512) = 0;
    *(u32 *)((u8 *)arg0 + 516) = 3;
    *(u32 *)((u8 *)arg0 + 520) = 1;
    *(u32 *)((u8 *)arg0 + 524) = -1;
    *(u32 *)((u8 *)arg0 + 528) = -1;
    *(u32 *)((u8 *)arg0 + 532) = -1;
    *(u32 *)((u8 *)arg0 + 536) = 1;
    *(u32 *)((u8 *)arg0 + 540) = 1;
    *(u32 *)((u8 *)arg0 + 4800) = 0;
    *(u32 *)((u8 *)arg0 + 4804) = 0;
    *(u32 *)((u8 *)arg0 + 4856) = lbl_12_bss_6918;
    *(u32 *)((u8 *)arg0 + 4860) = lbl_12_bss_6914;
    *(u32 *)((u8 *)arg0 + 4820) = 0;
    *(u32 *)((u8 *)arg0 + 4824) = 0;
    *(u32 *)((u8 *)arg0 + 4828) = 0;
    *(u32 *)((u8 *)arg0 + 4832) = 0;
    *(u32 *)((u8 *)arg0 + 4836) = 0;
    *(u32 *)((u8 *)arg0 + 4840) = (u32)MPVABDEC_IntraBlock;
    *(u32 *)((u8 *)arg0 + 4844) = (u32)MPVABDEC_NintraBlock;
    *(u32 *)((u8 *)arg0 + 4852) = *(u32 *)((u8 *)arg0 + 428);
    v8 = 0;
    do {
    fn_12_CA98(arg0, v8, 0, 0, 0);
    v8++;
    } while ((s32)v8 < 4);
    fn_12_CA84( (MovieObject *)(u32)(arg0), 0, 0);
    *(u32 *)((u8 *)arg0 + 392) = 2;
    return arg0;
}

/* --- rel/movie_module/fn_12_CF2C.c --- */
typedef struct MovieSlot {
    u8 pad_0[0x188];
    s32 active;
    u8 pad_18C[0x1300 - 0x18C];
    u32 unk_1300;
} MovieSlot;


static inline MovieSlot *movie_find_slot(void) {
    MovieSlot *slot;
    s32 n;

    slot = (MovieSlot *)lbl_12_bss_528C.objects;
    for (n = lbl_12_bss_528C.count; n > 0; n--) {
        if (slot->active == 1) {
            return slot;
        }
        slot = (MovieSlot *)((u8 *)slot + 0x2000);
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

void *fn_12_CF2C(void) {
    MovieSlot *slot;

    slot = movie_find_slot();
    if (!slot) {
        return NULL;
    }
    movie_lc_clear(slot);
    slot = (MovieSlot *)fn_12_CCC4((u32)slot);
    slot->unk_1300 = ((u32)fn_12_2017C());
    return slot;
}

/* --- rel/movie_module/fn_12_D038.c --- */

void fn_12_D038(void) {
    u32 v0;
    s32 v1;
    void *buffer;

    fn_12_20184();
    buffer = (void *)lbl_12_bss_528C.cache;
    if ((lbl_12_bss_528C.hid2 & 0x10000000) != 0) {
        v1 = 0;
        for (v0 = 91; v0 != 0; v0--) {
            ppc_dcbi(buffer, v1);
            v1 += 32;
        }
    }
}

extern s32 fn_12_11168(void);
extern void fn_12_33428(u32 *dst, u32 value, u32 count);
extern void fn_12_A790(void);
extern void fn_12_A9C0(void);
extern void fn_12_10F3C(u8 *vlc);
extern void fn_12_6FEC(u8 *data);
extern void fn_12_12624(void);
extern void DCT_FsriInit(void);
extern void DCT_FsriInitScaleTbl(float scale_table[64]);
extern void fn_12_20188(void);

/* Emit the work area in reverse declaration order as a single section
 * shared by initialization and the handle management functions above. */
#pragma defer_codegen on
static const char *mpv_version;
MovieManager lbl_12_bss_528C;
MovieSelection lbl_12_bss_5280;
u8 *lbl_12_bss_527C;
static u8 mpv_clip[1024];
static s32 mpv_use_locked_cache;

static inline s32 mpv_chk_env(void) {
    u32 block_size = 0x340;
    u32 handle_size = sizeof(MovieObject);
    if ((block_size & 0x1F) != 0) {
        return fn_12_A660(0, (s32)0xFF03FF01);
    }
    if (fn_12_11168() != 0) {
        return fn_12_A660(0, (s32)0xFF03FF03);
    }
    if (handle_size > 0x2000) {
        return fn_12_A660(0, (s32)0xFF03FF01);
    }
    if (lbl_12_rodata_8E4.magic != 0x5A5A5A5A) {
        return fn_12_A660(0, (s32)0xFF03FF02);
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
        fn_12_33364((u32 *)lc_clip, (u32 *)mpv_clip, 0x100);
        lbl_12_bss_527C = lc_clip + 384;
    }
}

s32 fn_12_D0B8(s32 max_handles, void *work_buf) {
    s32 err;
    u32 hid2;
    u32 buf;
    u8 *work_end;
    u32 aligned;
    u8 *lc_buf;
    s32 i;
    MovieObject *obj;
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
    asm {
        mfspr r0, 920
        stw r0, hid2
    }
    if (mpv_use_locked_cache == 0) {
        hid2 &= ~0x10000000;
    }
    lbl_12_bss_528C.hid2 = hid2;

    buf = (u32)work_buf;
    if ((s32)lbl_12_bss_528C.use_alias != 0) {
        buf |= 0x02000000;
    }
    aligned = (buf + 0x1F) & ~0x1F;
    fn_12_33428((u32 *)aligned, 0, (u32)(max_handles * 0x2000 + 0x2000) >> 2);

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

    fn_12_33364((u32 *)lbl_12_bss_528C.callbacks, (u32 *)&lbl_12_rodata_8E4, 0x10);
    lbl_12_bss_528C.work = work_end;
    lbl_12_bss_528C.cache = lc_buf;
    lbl_12_bss_528C.count = max_handles;
    lbl_12_bss_528C.objects = (MovieObject *)aligned;

    fn_12_A790();
    fn_12_A9C0();
    fn_12_10F3C(lc_buf + 0x1B0);
    fn_12_6FEC(lc_buf);
    fn_12_12624();

    mpv_init_clip(lc_buf + 0x760);

    n = (s32)lbl_12_bss_528C.count;
    obj = lbl_12_bss_528C.objects;
    for (i = 0; i < n; i++) {
        obj->state = 1;
        obj++;
    }

    DCT_FsriInit();
    DCT_FsriInitScaleTbl((float *)(lc_buf + 0x60));
    fn_12_20188();
    return 0;
}
