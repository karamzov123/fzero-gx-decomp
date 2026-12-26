/* Link play between consoles, mostly stubs in this version, and the registration of the group bg_lig. */
#include "game/course_data.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXInternal.h"
#include "game/vec3.h"
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_lig.h"
#include "sdk_addresses.h"

#include "game/game_main.h"
#include "dolphin/os/OSInternal.h"
#include "dolphin/GXVert.h"

/* the objects by name: indices into background_lig_entry_rules (background.c) */
enum {
    LIG_ENTRY_PATLAMP_A,
    LIG_ENTRY_PATLAMP_B,
    LIG_ENTRY_PATLAMP_C,
    LIG_ENTRY_PATLAMP_D,
    LIG_ENTRY_BNS_SKY_KUMO,
    LIG_ENTRY_LIG_GROUND_A,
    LIG_ENTRY_C08_RAINROAD,
    LIG_ENTRY_C09_RAINROAD,
    LIG_ENTRY_C23_RAINROAD,
    LIG_ENTRY_C34_RAINROAD,
    LIG_ENTRY_REPAIRPOINT
};

s32 bg_lig_register_entry(s32 rule, CourseObject *object) {
    BgLigWork *work;
    RainRippleWork *ripples;
    CourseObject *scan;

    work = current_background.work;
    ripples = &work->ripples;

    switch (rule) {
    case LIG_ENTRY_PATLAMP_A:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_BLUE;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x577, "SPOT LIGHT OVER!");
        }
        break;
    case LIG_ENTRY_PATLAMP_B:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_RED;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x57e, "SPOT LIGHT OVER!");
        }
        break;
    case LIG_ENTRY_PATLAMP_C:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_BLUE;
        work->spots.lights[work->spots.count].flags |= SPOT_NO_FADE;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x586, "SPOT LIGHT OVER!");
        }
        break;
    case LIG_ENTRY_PATLAMP_D:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_RED;
        work->spots.lights[work->spots.count].flags |= SPOT_NO_FADE;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x58e, "SPOT LIGHT OVER!");
        }
        break;
    case LIG_ENTRY_LIG_GROUND_A:
        object->flags |= OBJECT_ADD_COLOR;
        break;
    case LIG_ENTRY_C08_RAINROAD:
        if ((s32)camera_get_view_count() <= 2) {
            object->flags |= OBJECT_LIGHT(0);
            ripples->scale_s = 0x1b;
            ripples->scale_t = 0x28;
        } else {
            object->flags &= ~OBJECT_LIGHT(0);
        }
        break;
    case LIG_ENTRY_C09_RAINROAD:
    case LIG_ENTRY_C23_RAINROAD:
    case LIG_ENTRY_C34_RAINROAD:
        if ((s32)camera_get_view_count() <= 2) {
            object->flags |= OBJECT_LIGHT(0);
            ripples->scale_s = 0x18;
            ripples->scale_t = 0x18;
        } else {
            object->flags &= ~OBJECT_LIGHT(0);
        }
        break;
    case LIG_ENTRY_REPAIRPOINT:
        scan = stcoli_data->objects;
        work->object_index = 0;
        while (scan != object) {
            scan++;
            work->object_index++;
        }
        object->flags |= OBJECT_HIDDEN;
        break;
    default:
        break;
    }
    return 1;
}

typedef struct HeapBlock {
struct HeapBlock *prev;
struct HeapBlock *next;
u32 size;
} HeapBlock;
static inline void VERT(f32 x, f32 y, f32 z) { GXPosition3f32(x, y, z); }
/* Debug view of a heap: draws a bar of `width` by `height` at `pos` with the free and used blocks in different
 * colours. */
void bg_lig_draw_heap_map(s32 heap, Vec3 *pos, f32 width, f32 height) {
    HeapBlock *head;
    uintptr_t lo;
    uintptr_t hi;
    HeapBlock *block;
    u32 index;
    HeapBlock *scan;
    u32 count;
    f32 depth;
    head = (HeapBlock *)OSGetHeapDesc(heap);
    lo = (uintptr_t)OSGetArenaLo();
    hi = (uintptr_t)OSGetArenaHi();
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
        GXColor color = {0x00, 0x00, 0x00, 0xFF};
        GXSetTevColor(GX_TEVREG0, color);
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    VERT(pos->x, pos->y, pos->z);
    VERT(pos->x + width, pos->y, pos->z);
    VERT(pos->x + width, pos->y + height, pos->z);
    VERT(pos->x, pos->y + height, pos->z);
    width -= 1.0f;
    height -= 1.0f;
    pos->x += 1.0f;
    pos->y += 1.0f;
    {
        GXColor color = {0x7F, 0x7F, 0x7F, 0xFF};
        GXSetTevColor(GX_TEVREG0, color);
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    VERT(pos->x, pos->y, pos->z - 0.001f);
    VERT(pos->x + width, pos->y, pos->z - 0.001f);
    VERT(pos->x + width, pos->y + height, pos->z - 0.001f);
    VERT(pos->x, pos->y + height, pos->z - 0.001f);
    {
        GXColor color = {0x00, 0xFF, 0x00, 0xFF};
        GXSetTevColor(GX_TEVREG0, color);
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    depth = 0.002f;
    VERT(pos->x + ((lo + 0x80000000)) * width / 25165824.0f, pos->y, pos->z - depth);
    VERT(pos->x + ((hi + 0x80000000)) * width / 25165824.0f, pos->y, pos->z - depth);
    VERT(pos->x + ((hi + 0x80000000)) * width / 25165824.0f, pos->y + height, pos->z - depth);
    VERT(pos->x + ((lo + 0x80000000)) * width / 25165824.0f, pos->y + height, pos->z - depth);
    if (head) {
        block = (HeapBlock *)head->size;
        while (block) {
            GXColor color = {0xFF, 0x00, 0x00, 0xFF};
            GXSetTevColor(GX_TEVREG0, color);
            GXBegin(GX_QUADS, GX_VTXFMT7, 4);
            VERT(pos->x + (((uintptr_t)(block) + 0x80000000)) * width / 25165824.0f, pos->y, pos->z - depth);
            VERT(pos->x + width * ((((uintptr_t)block + block->size) + 0x80000000)) / 25165824.0f, pos->y, pos->z - depth);
            VERT(pos->x + width * ((((uintptr_t)block + block->size) + 0x80000000)) / 25165824.0f, pos->y + height, pos->z - depth);
            VERT(pos->x + (((uintptr_t)(block) + 0x80000000)) * width / 25165824.0f, pos->y + height, pos->z - depth);
            block = block->next;
        }
        head = head->next;
        count = 0;
        scan = head;
        while (scan) {
            scan = scan->next;
            if (scan) {
                count++;
            }
        }
        index = 0;
        while (head) {
            GXColor color = {0x00, 0x00, 0xFF, 0xFF};
            GXSetTevColor(GX_TEVREG0, color);
            if (head->next) {
                if (index == (game_total_frame_count >> 7) % count) {
                    GXColor blink = {0xFF, 0xFF, 0x00, 0xFF};
                    GXSetTevColor(GX_TEVREG0, blink);
                }
                index++;
            }
            GXBegin(GX_QUADS, GX_VTXFMT7, 4);
            VERT(pos->x + (((uintptr_t)(head) + 0x80000000)) * width / 25165824.0f, pos->y, pos->z - depth);
            VERT(pos->x + width * ((((uintptr_t)head + head->size) + 0x80000000)) / 25165824.0f, pos->y, pos->z - depth);
            VERT(pos->x + width * ((((uintptr_t)head + head->size) + 0x80000000)) / 25165824.0f, pos->y + height, pos->z - depth);
            VERT(pos->x + (((uintptr_t)(head) + 0x80000000)) * width / 25165824.0f, pos->y + height, pos->z - depth);
            head = head->next;
        }
    }
}

// Stubs of the link functions.
int link_stub_zero_a(void) {
    return 0;
}

u8 link_stub_one(void) {
    return 1;
}

u8 link_stub_zero_b(void) {
    return 0;
}

u8 link_is_off(void) {
    return 0;
}

int link_is_state(void) {
    return 0;
}

u8 link_stub_zero_c(void) {
    return 0;
}

u8 link_get_own_index(void) {
    return 0;
}

/* Gives its argument back (retail: a single blr, and the callers use the result). */
u8 link_get_record_index(u8 value) {
    return value;
}

u8 link_get_player_name(u8 unused, void *name)
{
    /* Shift-JIS: アミューズメント. The caller gets the 16 encoded bytes. */
    static char label[] __attribute__((aligned(8))) =
        "\x83\x41\x83\x7E\x83\x85\x81\x5B\x83\x59\x83\x81\x83\x93\x83\x67";

    mem_util_copy(name, label, sizeof(label) - 1);
    return 1;
}

void link_stub_noop(void) {
}

void link_get_player_car(u8 player, u8 *car, s8 *car_color) {
    u8 table[4] = { 6, 2, 5, 4 };

    *car = table[player];
    *car_color = (game_frame_count / ((player + 1) * 0x1E)) & 3;
}

u8 link_is_player_present(u8 index) {
    return 1;
}
