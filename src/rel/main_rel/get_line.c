/* get_line.c: the course "line" debug probe. get_line_update prints the player's lateral position on its
 * line entry and records it, once per position step, in a 512-sample buffer per lap (`il`);
 * get_line_sample_point rebuilds a point, its half-width and normal from a recorded sample. */
#include "game/main_rel/car_flags.h"
#include "game/main_rel/car_types.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "types.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "ppc_intrinsics.h"
#include "fpscr.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "game/scene_work.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_mtxA_translate_y.h"
#include "mathutil_mtxA_y_axis_scaled.h"
#include "psvec.h"
#include "rel/main_rel/coli_api.h"
#include "rel/main_rel/driver_api.h"
#include "rel/main_rel/enemy_ctrl_api.h"

s16 get_line_unread_minus_one = -1;

/* `il`, the sample buffer: 512 signed samples per lap row. Initialising the pointer emits it first;
 * the other objects follow in first-access order, as in retail .bss. */
u8 *get_line_samples = NULL;
u8 get_line_active;
u8 get_line_cleared_on_init_a;
u8 get_line_cleared_on_init_b;
u8 get_line_current_line;
f32 get_line_last_pos;
u16 get_line_sample_index;
s8 get_line_last_value;

/* MWCC auto-inlines this helper at both uses and also emits its own copy first, which creates the
 * int-to-double constant ahead of get_line_update's literals (retail .rodata 0x7A48); the link strips
 * the unreferenced copy (strip_allow.txt). */
static f32 get_line_pos(CarProgress *line) {
    return fpscr_floor(line->lap_distance * enemy_ctrl_line_scale);
}

static inline void get_line_init(CarBody *body) {
    CarProgress *first;

    first = body->progress;
    if (get_line_samples != NULL) {
        OSPanic("get_line.c", 0x3b, "get_line.c: il is already used.");
    }
    get_line_samples = enemy_ctrl_get_line_data();
    get_line_cleared_on_init_a = 0;
    get_line_cleared_on_init_b = 0;
    get_line_current_line = 0;
    get_line_last_pos = get_line_pos(first);
    get_line_sample_index = 0;
    get_line_unread_minus_one = -1;
    get_line_active = 1;
}

void get_line_update(CarBody *body) {
    f32 pos;
    f32 scale;
    s8 val;
    CarProgress *line;
    f32 width;

    if (!get_line_active) {
        get_line_init(body);
    }
    if (body->flags & BODY_CPU_CONTROL) {
        return;
    }
    line = body->progress;
    width = coli_get_road_width(&line->road, &scale);
    val = (f32)fpscr_floor(256.0 * (line->rel_xpos / width));
    debug_text_set_pos_in_cells(1, 0x1e);
    debug_text_printf("rel_xpos: %6.2f\n", line->rel_xpos);
    debug_text_printf("   scale: %6.2f\n", scale);
    debug_text_printf("   width: %6.2f\n", width);
    debug_text_printf("    OUT?: %s\n", (line->road.m_search & 1) ? "TRUE " : "FALSE");
    if ((line->road.m_search & 0x02200000) || 0.0f == scale) {
        debug_text_puts("\n\n");
    } else if (line->road.m_search & 0x01800000) {
        debug_text_printf("  hcylin: %6.2f\n\n", line->road.hcylin);
    } else if (line->road.m_search & 0x00400000) {
        debug_text_printf("   scl_x: %6.2f\n", line->road.capsule_flat_width);
        debug_text_printf("   scl_y: %6.2f\n", line->road.capsule_diameter);
    } else {
        OSPanic("get_line.c", 0x6f, "???\n");
    }
    debug_text_printf("     val: %4d\n", val);
    pos = get_line_pos(line);
    if (pos != get_line_last_pos) {
        get_line_last_pos = pos;
        get_line_sample_index = pos;
        get_line_samples[get_line_sample_index + (get_line_current_line << 9)] = val;
        get_line_last_value = val;
    }
}

void get_line_clear(void) {
    if (get_line_active != 0) {
        get_line_active = 0;
        get_line_samples = 0;
    }
}

u32 get_line_sample_point(ColiState *state, u32 sample_index, Vec3 *out_pos, Vec3 *out_up, f32 *out_half_height) {
    f32 ratio, sect_ratio;
    s32 record_count, probe_index;
    ColiProbe *probe;
    f32 road_width;
    f32 pos, sign, width, half;
    f32(*m)[4] = (void *)LC_BASE;
    u32 sect;
    sect = coli_find_sect_at_distance(&sect_ratio, sample_index * enemy_ctrl_line_step, 0);
    coli_calc_road_frames(sect_ratio, sect, 0);
    record_count = state->branch_record_count;
    if (record_count == 1)
        probe_index = 0;
    else
        probe_index = get_line_current_line % (record_count - 1) + 1;
    probe = &state->probes[probe_index];
    road_width = coli_get_road_width(probe, &ratio);
    if ((*(s8 *)(get_line_samples + (sample_index + (get_line_current_line << 9)))) == -128) {
        while (sample_index != 0 && (*(s8 *)(get_line_samples + (sample_index + (get_line_current_line << 9)))) == -128)
            --sample_index;
    }
    if (0.0 == ratio) {
        mathutil_mtxA_set_3x3(probe->mtx);
        mathutil_mtxA_set_translate(&probe->floor_pos);
    } else
        mathutil_mtxA_from_mtx(probe->mtx);
    if (probe->m_search & 1)
        ratio = -ratio;
    if (probe->m_search & 0x02200000) {
        mathutil_mtxA_translate_x(road_width * (((s8)get_line_samples[sample_index + (get_line_current_line << 9)]) / 256.0));
        half = 0.0f;
    } else if (probe->m_search & 0x01800000) {
        if (1.0 != ratio)
            mathutil_mtxA_scale_xyz(1.0f, ratio, 1.0f);
        mathutil_mtxA_rotate_z(32768.0 * (probe->hcylin * (((s8)get_line_samples[sample_index + (get_line_current_line << 9)]) / 128.0)));
        mathutil_mtxA_translate_y(0.5 * -probe->road_flat_width);
        half = 0.5 * probe->road_flat_width;
    } else {
        width = 0.5 * (probe->capsule_flat_width / road_width);
        pos = ((s8)get_line_samples[sample_index + (get_line_current_line << 9)]) / 256.0;
        sign = pos > 0.0f ? 1.0 : -1.0;
        if (1.0 != ratio)
            mathutil_mtxA_scale_xyz(1.0f, ratio, 1.0f);
        if (PPC_FABS(pos) < width) {
            mathutil_mtxA_translate_xyz(pos * road_width, (0.5 * -probe->capsule_diameter), 0.0f);
        } else if (PPC_FABS(pos) > 0.5 - width) {
            mathutil_mtxA_translate_xyz((road_width * (0.5 * sign - pos)), (0.5 * probe->capsule_diameter), 0.0f);
        } else {
            pos = (pos - sign * width) / (0.5 - 2.0 * width);
            mathutil_mtxA_translate_x(0.5 * (sign * probe->capsule_flat_width));
            mathutil_mtxA_rotate_z(32768.0f * pos);
            mathutil_mtxA_translate_y(0.5 * -probe->capsule_diameter);
        }
        half = 0.5 * probe->capsule_diameter;
    }
    if (out_half_height)
        *out_half_height = half;
    if (out_up) {
        if ((probe->m_search & 0x01400000) || ((probe->m_search & 0x00800001) == 0x00800001 && PPC_FABS(ratio) > 0.5)) {
            if (probe->m_search & 1)
                mathutil_mtxA_y_axis_scaled(out_up, -1.0f);
            else
                mathutil_mtxA_y_axis_scaled(out_up, 1.0f);
        } else
            *out_up = probe->up;
    }
    psvec_set(out_pos, m[2][3], m[1][3], m[0][3]);
    return probe->m_search;
}

u32 get_line_get_cur_frame(Vec3 *out_pos, Vec3 *out_up, Vec3 *out_forward, f32 *out_half_height) {
    ColiState *coli_state;
    Vec3 prev_pos;
    Vec3 next_pos;
    s32 next_index;
    s32 prev_index;
    coli_state = coli_get_state();
    prev_index = get_line_sample_index - 1;
    prev_index = prev_index < 0 ? 511 : prev_index;
    get_line_sample_point(coli_state, prev_index, &prev_pos, 0, 0);
    next_index = get_line_sample_index + 1;
    get_line_sample_point(coli_state, next_index < 512 ? next_index : 0, &next_pos, 0, 0);
    psvec_sub(&next_pos, &prev_pos, out_forward);
    mathutil_vec_normalize_len(out_forward);
    return get_line_sample_point(coli_state, get_line_sample_index, out_pos, out_up, out_half_height);
}
