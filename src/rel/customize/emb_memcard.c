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

/* the file menu of memcard.c, as the emblem editor uses it */
typedef struct MemcardWork {
    u32 flags;
    u8 options;
    u8 pad_5[3];
    u8 *buffer;
    u32 size;
    u32 file_type;
    s8 action;
    u8 pad_15[0x33];
} MemcardWork;

extern u8 **emblem_maker_canvases; /* the editor's canvas, or the saved emblems */
extern s32 emblem_maker_memcard_visible;
extern s32 emb_memcard_done;

extern void sprite_draw_buffer(void);
extern u8 memcard_get_busy_slots(void);
extern s32 memcard_get_result(void);
extern s32 memcard_has_succeeded(void);
extern void memcard_init_file_lists(void);
extern void memcard_free_file_lists(void);
extern void memcard_init_file_menu(MemcardWork *);
extern s32 memcard_update_file_menu(MemcardWork *);
extern void memcard_free_file_menu(MemcardWork *);
extern void memcard_draw_file_menu(MemcardWork *);
extern void memcard_start_file_action(MemcardWork *);
extern void memcard_finish_file_action(MemcardWork *);
extern u8 emblem_maker_get_canvas_index(void);
extern void GXSetTevColor(s32, GXColor);
void emb_memcard_state_wait(void);
void emb_memcard_state_action_init(void);
void emb_memcard_state_save_proc(void);
void emb_memcard_state_load_proc(void);
void emb_memcard_state_del_proc(void);
void emb_memcard_state_finish(void);

MemcardWork emb_memcard_menu;
u8 **emb_memcard_canvases;
/* Unknown retail object: .bss 0x7EDA4..0x7EDC0, 0x1C bytes after the card work area that no code in this TU reads. */
u8 emb_memcard_unused_28_bytes[0x1C];

void (*emb_memcard_state_funcs[6])(void) = {
    emb_memcard_state_wait, emb_memcard_state_action_init, emb_memcard_state_save_proc, emb_memcard_state_load_proc, emb_memcard_state_del_proc, emb_memcard_state_finish,
};
char *emb_memcard_state_names[6] = {
    "EMB_MEMCARD_WAIT",
    "EMB_MEMCARD_ACTION_INIT",
    "EMB_MEMCARD_SAVE_PROC",
    "EMB_MEMCARD_LOAD_PROC",
    "EMB_MEMCARD_DEL_PROC",
    "EMB_MEMCARD_FINISH",
};
s32 emb_memcard_canvas_index = -1;
s32 emb_memcard_state = -1;
s32 emb_memcard_next_state = -1;

void emb_memcard_init_save(void) {
    memcard_init_file_lists();
    memcard_init_file_menu(&emb_memcard_menu);
    emb_memcard_menu.flags |= 0x10;
    emb_memcard_menu.options = 9;
    emb_memcard_next_state = 0;
    emb_memcard_canvas_index = emblem_maker_get_canvas_index() & 0xff;
    emb_memcard_canvases = emblem_maker_canvases;
}

void emb_memcard_init_load(void) {
    memcard_init_file_lists();
    memcard_init_file_menu(&emb_memcard_menu);
    emb_memcard_menu.flags |= 0x10;
#if VERSION == VERSION_JPN
    emb_memcard_menu.options = 2;
#else
    emb_memcard_menu.options = 10;
#endif
    emb_memcard_next_state = 0;
    emb_memcard_canvas_index = emblem_maker_get_canvas_index() & 0xff;
    emb_memcard_canvases = emblem_maker_canvases;
}

void emb_memcard_update(void) {
    if (fade_is_active() == 0) {
        if (emb_memcard_next_state >= 0) {
            emb_memcard_state = emb_memcard_next_state;
            emb_memcard_next_state = -1;
        }
        emb_memcard_state_funcs[emb_memcard_state]();
    }
}

void emb_memcard_cleanup(void) {
    memcard_free_file_menu(&emb_memcard_menu);
    memcard_free_file_lists();
}

void emb_memcard_draw(void) {
    if (emblem_maker_memcard_visible == 0) {
        return;
    }
    sprite_draw_buffer();
    gx_cache_set_z_mode(0, 7, 0);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(0);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_order(0, 0xFF, 0xFF, 4);
    gx_cache_set_tev_color_in(0, 0xF, 0xF, 0xF, 2);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 1);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    gx_cache_set_cull_mode(2);
    gxutil_set_vtx_desc_direct(0x200);
    {
        GXColor color = {0x00, 0x00, 0x00, 0xA0};

        GXSetTevColor(1, color);
    }
    GXBegin(0x80, 7, 4);
    GXPosition3f32(0.0f, 0.0f, -1.0f);
    GXPosition3f32(640.0f, 0.0f, -1.0f);
    GXPosition3f32(640.0f, 480.0f, -1.0f);
    GXPosition3f32(0.0f, 480.0f, -1.0f);
    if (memcard_get_busy_slots() != 0) {
        return;
    }
    if (emb_memcard_state == 5 || emb_memcard_state == 2 || emb_memcard_state == 3 || emb_memcard_state == 4) {
        return;
    }
    memcard_draw_file_menu(&emb_memcard_menu);
}

void emb_memcard_state_wait(void) {
    s16 result;

    emb_memcard_done = 0;
    result = (s8)memcard_update_file_menu(&emb_memcard_menu);
    if (result == 0) {
        emb_memcard_next_state = 1;
    } else if (result == 1) {
        emb_memcard_done = 1;
    }
}

void emb_memcard_state_action_init(void) {
    s8 action;

    action = emb_memcard_menu.action;
    if (action == 1) {
        emb_memcard_menu.buffer = emb_memcard_canvases[emb_memcard_canvas_index];
        emb_memcard_menu.size = 0x2000;
        emb_memcard_menu.file_type = 4;
        emb_memcard_next_state = 2;
    } else if (action == 2) {
        emb_memcard_next_state = 3;
    } else if (action == 8) {
        emb_memcard_next_state = 4;
    }
    memcard_start_file_action(&emb_memcard_menu);
}

void emb_memcard_state_save_proc(void) {
    if (!memcard_get_busy_slots()) {
        if (memcard_has_succeeded() == 0) {
            OSReport("result_code: %d\n", memcard_get_result());
        }
        emb_memcard_next_state = 5;
    }
}

void emb_memcard_state_load_proc(void) {
    MemcardWork *work = &emb_memcard_menu;

    mem_util_copy(emb_memcard_canvases[emb_memcard_canvas_index], work->buffer, work->size);
    if (work->buffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, work->buffer, "emb_memcard.c", VERSION_SELECT(316, 316, 317));
        work->buffer = 0;
        work->size = 0;
    }
    emb_memcard_next_state = 5;
}

void emb_memcard_state_del_proc(void) {
    MemcardWork *work;

    if (!memcard_get_busy_slots()) {
        work = &emb_memcard_menu;
        memcard_finish_file_action(work);
        if (work->buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, work->buffer, "emb_memcard.c", VERSION_SELECT(340, 340, 341));
            work->buffer = 0;
            work->size = 0;
        }
        emb_memcard_next_state = 0;
    }
}

void emb_memcard_state_finish(void) {
    memcard_free_file_menu(&emb_memcard_menu);
    memcard_free_file_lists();
    emb_memcard_done = 1;
    emb_memcard_state = -1;
    emb_memcard_next_state = -1;
}

