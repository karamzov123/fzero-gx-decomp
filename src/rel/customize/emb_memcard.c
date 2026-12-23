#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "dolphin/gx/GXStruct.h"

/* the memory card request of the emblem save and load menu, passed to the main_rel card routines */
typedef struct MemcardWork {
    u32 flags;
    u8 mode;
    u8 pad_5[3];
    u8 *buffer;
    u32 size;
    u32 unk_10;
    s8 status;
    u8 pad_15[0x33];
} MemcardWork;

extern u8 **lbl_3_bss_A1784; /* the editor's canvas, or the saved emblems */
extern s32 lbl_3_bss_A1798;
extern s32 lbl_3_bss_A179C;

extern void fn_1_4FD64(void);
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7C5C(void);
extern s32 fn_1_B7CD4(void);
extern void fn_1_B9BE0(void);
extern void fn_1_B9C0C(void);
extern void fn_1_B9DE8(MemcardWork *);
#ifdef __MWERKS__
extern s8 fn_1_BA144(MemcardWork *);
#else
extern s32 fn_1_BA144(MemcardWork *);
#endif
extern void fn_1_BC29C(MemcardWork *);
extern void fn_1_BC310(MemcardWork *);
extern void fn_1_C0510(MemcardWork *);
extern void fn_1_C1394(MemcardWork *);
#ifdef __MWERKS__
extern u32 fn_3_1307C(void);
#else
extern u8 fn_3_1307C(void);
#endif
extern void GXSetTevColor(s32, GXColor);
void emb_memcard_wait_ready(void);
void emb_memcard_prepare_buffer(void);
void emb_memcard_wait_done(void);
void emb_memcard_finish_load(void);
void emb_memcard_finish_save(void);
void emb_memcard_close(void);

MemcardWork lbl_3_bss_7ED58;
u8 **lbl_3_bss_7EDA0;
/* Unknown retail object: .bss 0x7EDA4..0x7EDC0, 0x1C bytes after the card work area that no code in this TU reads. */
u8 lbl_3_bss_7EDA4[0x1C];

void (*lbl_3_data_1958[6])(void) = {
    emb_memcard_wait_ready, emb_memcard_prepare_buffer, emb_memcard_wait_done, emb_memcard_finish_load, emb_memcard_finish_save, emb_memcard_close,
};
char *lbl_3_data_19F8[6] = {
    "EMB_MEMCARD_WAIT",
    "EMB_MEMCARD_ACTION_INIT",
    "EMB_MEMCARD_SAVE_PROC",
    "EMB_MEMCARD_LOAD_PROC",
    "EMB_MEMCARD_DEL_PROC",
    "EMB_MEMCARD_FINISH",
};
s32 lbl_3_data_1A10 = -1;
s32 lbl_3_data_1A14 = -1;
s32 lbl_3_data_1A18 = -1;

void emb_memcard_start_save(void) {
    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_3_bss_7ED58);
    lbl_3_bss_7ED58.flags |= 0x10;
    lbl_3_bss_7ED58.mode = 9;
    lbl_3_data_1A18 = 0;
    lbl_3_data_1A10 = fn_3_1307C() & 0xff;
    lbl_3_bss_7EDA0 = lbl_3_bss_A1784;
}

void emb_memcard_start_load(void) {
    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_3_bss_7ED58);
    lbl_3_bss_7ED58.flags |= 0x10;
#if VERSION == VERSION_JPN
    lbl_3_bss_7ED58.mode = 2;
#else
    lbl_3_bss_7ED58.mode = 10;
#endif
    lbl_3_data_1A18 = 0;
    lbl_3_data_1A10 = fn_3_1307C() & 0xff;
    lbl_3_bss_7EDA0 = lbl_3_bss_A1784;
}

void emb_memcard_update(void) {
    if (fn_1_4C10() == 0) {
        if (lbl_3_data_1A18 >= 0) {
            lbl_3_data_1A14 = lbl_3_data_1A18;
            lbl_3_data_1A18 = -1;
        }
        lbl_3_data_1958[lbl_3_data_1A14]();
    }
}

void emb_memcard_cleanup(void) {
    fn_1_BC29C(&lbl_3_bss_7ED58);
    fn_1_B9C0C();
}

void emb_memcard_draw_preview(void) {
    if (lbl_3_bss_A1798 == 0) {
        return;
    }
    fn_1_4FD64();
    fn_80074918(0, 7, 0);
    fn_80074788(1);
    fn_80074660(0);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 0xFF, 0xFF, 4);
    fn_80072C24(0, 0xF, 0xF, 0xF, 2);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 1);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80072864(2);
    fn_8007245C(0x200);
    {
        GXColor color = {0x00, 0x00, 0x00, 0xA0};

        GXSetTevColor(1, color);
    }
    GXBegin(0x80, 7, 4);
    GXPosition3f32(0.0f, 0.0f, -1.0f);
    GXPosition3f32(640.0f, 0.0f, -1.0f);
    GXPosition3f32(640.0f, 480.0f, -1.0f);
    GXPosition3f32(0.0f, 480.0f, -1.0f);
    if (fn_1_B7C00() != 0) {
        return;
    }
    if (lbl_3_data_1A14 == 5 || lbl_3_data_1A14 == 2 || lbl_3_data_1A14 == 3 || lbl_3_data_1A14 == 4) {
        return;
    }
    fn_1_BC310(&lbl_3_bss_7ED58);
}

void emb_memcard_wait_ready(void) {
    s16 result;

    lbl_3_bss_A179C = 0;
    result = fn_1_BA144(&lbl_3_bss_7ED58);
    if (result == 0) {
        lbl_3_data_1A18 = 1;
    } else if (result == 1) {
        lbl_3_bss_A179C = 1;
    }
}

void emb_memcard_prepare_buffer(void) {
    s8 status;

    status = lbl_3_bss_7ED58.status;
    if (status == 1) {
        lbl_3_bss_7ED58.buffer = lbl_3_bss_7EDA0[lbl_3_data_1A10];
        lbl_3_bss_7ED58.size = 0x2000;
        lbl_3_bss_7ED58.unk_10 = 4;
        lbl_3_data_1A18 = 2;
    } else if (status == 2) {
        lbl_3_data_1A18 = 3;
    } else if (status == 8) {
        lbl_3_data_1A18 = 4;
    }
    fn_1_C0510(&lbl_3_bss_7ED58);
}

void emb_memcard_wait_done(void) {
    if (!fn_1_B7C00()) {
        if (fn_1_B7CD4() == 0) {
            OSReport("result_code: %d\n", fn_1_B7C5C());
        }
        lbl_3_data_1A18 = 5;
    }
}

void emb_memcard_finish_load(void) {
    MemcardWork *work = &lbl_3_bss_7ED58;

    fn_80008BA8(lbl_3_bss_7EDA0[lbl_3_data_1A10], work->buffer, work->size);
    if (work->buffer != 0) {
        fn_1_46B4(__OSCurrHeap, work->buffer, "emb_memcard.c", VERSION_SELECT(316, 316, 317));
        work->buffer = 0;
        work->size = 0;
    }
    lbl_3_data_1A18 = 5;
}

void emb_memcard_finish_save(void) {
    MemcardWork *work;

    if (!fn_1_B7C00()) {
        work = &lbl_3_bss_7ED58;
        fn_1_C1394(work);
        if (work->buffer != 0) {
            fn_1_46B4(__OSCurrHeap, work->buffer, "emb_memcard.c", VERSION_SELECT(340, 340, 341));
            work->buffer = 0;
            work->size = 0;
        }
        lbl_3_data_1A18 = 0;
    }
}

void emb_memcard_close(void) {
    fn_1_BC29C(&lbl_3_bss_7ED58);
    fn_1_B9C0C();
    lbl_3_bss_A179C = 1;
    lbl_3_data_1A14 = -1;
    lbl_3_data_1A18 = -1;
}

