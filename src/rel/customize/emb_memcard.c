/* Loading and saving emblems on the memory card. */
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXInternal.h"
#include "rel/customize/emblem_api.h"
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
#include "game/memcard_menu.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/sprite_api.h"

extern u8 **emblem_maker_canvases; /* the editor's canvas, or the saved emblems */

void emb_memcard_state_wait(void);
void emb_memcard_state_action_init(void);
void emb_memcard_state_save_proc(void);
void emb_memcard_state_load_proc(void);
void emb_memcard_state_del_proc(void);
void emb_memcard_state_finish(void);

MemcardFileMenu emb_memcard_menu;
u8 **emb_memcard_canvases;
/* Unknown retail object: .bss 0x7EDA4..0x7EDC0, 0x1C bytes after the card work area that no code in this TU reads. */
u8 emb_memcard_unused_28_bytes[0x1C];

/* States, named by emb_memcard_state_names. */
enum {
    EMB_MEMCARD_WAIT,
    EMB_MEMCARD_ACTION_INIT,
    EMB_MEMCARD_SAVE_PROC,
    EMB_MEMCARD_LOAD_PROC,
    EMB_MEMCARD_DEL_PROC,
    EMB_MEMCARD_FINISH,
};
void (*emb_memcard_state_funcs[6])(void) = {
    emb_memcard_state_wait, emb_memcard_state_action_init, emb_memcard_state_save_proc, emb_memcard_state_load_proc,
    emb_memcard_state_del_proc, emb_memcard_state_finish,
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
    emb_memcard_menu.flags |= MEMCARD_LIST_EMBLEMS;
    emb_memcard_menu.options = (MEMCARD_ACTION_SAVE | MEMCARD_ACTION_DELETE);
    emb_memcard_next_state = EMB_MEMCARD_WAIT;
    emb_memcard_canvas_index = emblem_maker_get_canvas_index() & 0xff;
    emb_memcard_canvases = emblem_maker_canvases;
}

void emb_memcard_init_load(void) {
    memcard_init_file_lists();
    memcard_init_file_menu(&emb_memcard_menu);
    emb_memcard_menu.flags |= MEMCARD_LIST_EMBLEMS;
#if VERSION == VERSION_JPN
    emb_memcard_menu.options = MEMCARD_ACTION_LOAD;
#else
    emb_memcard_menu.options = (MEMCARD_ACTION_LOAD | MEMCARD_ACTION_DELETE);
#endif
    emb_memcard_next_state = EMB_MEMCARD_WAIT;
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
    gx_cache_set_z_mode(0, GX_ALWAYS, 0);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    gx_cache_set_cull_mode(GX_CULL_BACK);
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS));
    {
        GXColor color = {0x00, 0x00, 0x00, 0xA0};

        GXSetTevColor(GX_TEVREG0, color);
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    GXPosition3f32(0.0f, 0.0f, -1.0f);
    GXPosition3f32(640.0f, 0.0f, -1.0f);
    GXPosition3f32(640.0f, 480.0f, -1.0f);
    GXPosition3f32(0.0f, 480.0f, -1.0f);
    if (memcard_get_busy_slots() != 0) {
        return;
    }
    if (emb_memcard_state == EMB_MEMCARD_FINISH || emb_memcard_state == EMB_MEMCARD_SAVE_PROC ||
        emb_memcard_state == EMB_MEMCARD_LOAD_PROC || emb_memcard_state == EMB_MEMCARD_DEL_PROC) {
        return;
    }
    memcard_draw_file_menu(&emb_memcard_menu);
}

void emb_memcard_state_wait(void) {
    s16 result;

    emb_memcard_done = 0;
    result = (s8)memcard_update_file_menu(&emb_memcard_menu);
    if (result == 0) {
        emb_memcard_next_state = EMB_MEMCARD_ACTION_INIT;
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
        emb_memcard_menu.file_type = MEMCARD_FILE_EMBLEM;
        emb_memcard_next_state = EMB_MEMCARD_SAVE_PROC;
    } else if (action == 2) {
        emb_memcard_next_state = EMB_MEMCARD_LOAD_PROC;
    } else if (action == 8) {
        emb_memcard_next_state = EMB_MEMCARD_DEL_PROC;
    }
    memcard_start_file_action(&emb_memcard_menu);
}

void emb_memcard_state_save_proc(void) {
    if (!memcard_get_busy_slots()) {
        if (memcard_has_succeeded() == 0) {
            OSReport("result_code: %d\n", memcard_get_result());
        }
        emb_memcard_next_state = EMB_MEMCARD_FINISH;
    }
}

void emb_memcard_state_load_proc(void) {
    MemcardFileMenu *work = &emb_memcard_menu;

    mem_util_copy(emb_memcard_canvases[emb_memcard_canvas_index], work->buffer, work->size);
    if (work->buffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, work->buffer, "emb_memcard.c", VERSION_SELECT(316, 316, 317));
        work->buffer = 0;
        work->size = 0;
    }
    emb_memcard_next_state = EMB_MEMCARD_FINISH;
}

void emb_memcard_state_del_proc(void) {
    MemcardFileMenu *work;

    if (!memcard_get_busy_slots()) {
        work = &emb_memcard_menu;
        memcard_finish_file_action(work);
        if (work->buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, work->buffer, "emb_memcard.c", VERSION_SELECT(340, 340, 341));
            work->buffer = 0;
            work->size = 0;
        }
        emb_memcard_next_state = EMB_MEMCARD_WAIT;
    }
}

void emb_memcard_state_finish(void) {
    memcard_free_file_menu(&emb_memcard_menu);
    memcard_free_file_lists();
    emb_memcard_done = 1;
    emb_memcard_state = -1;
    emb_memcard_next_state = -1;
}
