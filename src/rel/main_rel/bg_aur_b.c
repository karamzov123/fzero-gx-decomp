/* Machine part colours, the grid of machines in the selection menus, and JPEG decoding. */
#include "game/car_id.h"
#include "game/machine_kinds.h"
#include "dol/av.h"
#include "dol/av_material.h"
#include "rel/main_rel/car_api.h"
#include "dol/thp.h"
#include "game/car_map.h"
#include "game/machine_record.h"
#include "types.h"
#include "game/race_select.h"
#include "dol/mem_util.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/part_display.h"
#include "rel/main_rel/spline_api.h"
#include "thp_decoder.h"

void parts_color_callback(AvMaterialCall *call);

int jpeg_decode(void *jpeg, int mode, void *image, void *u_or_width, void *v_or_height, THPDecoder *work) {
    u8 status[4];
    JpegCtx ctx;
    JpegInfo jpeg_info;

    if (JpegDecReadInfo(jpeg, &jpeg_info) == 0) {
        return 0;
    }
    if (JpegDecReadHeader(&ctx, status, work, jpeg, &jpeg_info) == 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        JpegDecDecodeRGBA8(&ctx, image, 0xff);
        break;
    case 1:
        JpegDecDecodeYUVPlanes(&ctx, image, u_or_width, v_or_height);
        break;
    case 2:
        JpegDecDecodeYUY2(&ctx, image, (u32)(uintptr_t)u_or_width, (u32)(uintptr_t)v_or_height);
        break;
    }
    return 1;
}

MachineRecord *parts_color_record;
s16 parts_color_kind;
s16 parts_color_part_id;

void parts_set_color_record(MachineRecord *machine) {
    parts_color_record = machine;
}

u32 parts_get_default_color(s16 part, s16 column) {
    u32 colors[75][4] = {
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFADC6401, 0xFA323201, 0x008C2801, 0x328CFA01 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFADC6401, 0xFA323201, 0x008C2801, 0x328CFA01 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFADC6401, 0xFA323201, 0x008C2801, 0x328CFA01 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFADC6401, 0xFA323201, 0x008C2801, 0x328CFA01 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0xFA323201, 0x008C2801, 0x328CFA01, 0xFADC6401 },
        { 0xFADC6401, 0xFA323201, 0x008C2801, 0x328CFA01 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0x008C2801, 0x328CFA01, 0xFADC6401, 0xFA323201 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFA78C801, 0x005A2801, 0x8C64DC01, 0xFABA6401 },
        { 0xFABA6401, 0xFA78C801, 0x005A2801, 0x8C64DC01 },
        { 0x005A2801, 0x8C64DC01, 0xFABA6401, 0xFA78C801 },
    };

    return colors[part][column];
}

void parts_set_color_callback(s16 kind, s16 part_id) {
    parts_color_kind = kind;
    parts_color_part_id = part_id;
    av_material_set_callback(parts_color_callback);
}

void parts_clear_color_callback(void) {
    av_material_set_callback(NULL);
}

static inline void color_scale(GXColor *c, f32 k) {
    c->r *= k;
    c->g *= k;
    c->b *= k;
}

void parts_color_callback(AvMaterialCall *call) {
    MachineRecord *machine;
    s16 idx;
    s16 i;
    u32 color;
    AvMaterial *mat;
    GXColor c;

    machine = parts_color_record;
    idx = parts_color_kind;
    for (i = 0; i < 1; i++) {
        if (machine == NULL || (machine->flags & MACHINE_IN_USE) == 0 || (machine->flags & MACHINE_FROM_PARTS) == 0) {
            color = parts_get_default_color(parts_color_part_id, i);
        } else {
            color = machine->parts[idx].colors[i];
        }
        mat = call->material;
        if (mat->id == (u8)color) {
            c.r = color >> 24;
            c.g = color >> 16;
            c.b = color >> 8;
            c.a = 0xFF;
            mem_util_copy(&mat->ambient, &c, 4);
            color_scale(&c, 1.0f);
            mem_util_copy(&call->material->material, &c, 4);
        }
    }
}

u32 parts_get_color_byte(u32 value, s16 index) {
    u32 result = -1;

    switch (index) {
    case 0:
        result = value >> 24;
        break;
    case 1:
        result = (value >> 16) & 0xFF;
        break;
    case 2:
        result = (value >> 8) & 0xFF;
        break;
    case 3:
        result = value & 0xFF;
        break;
    }
    return result;
}

void parts_set_color_byte(u32 *value, s16 index, int byte) {
    switch (index) {
    case 0:
        *value = (*value & 0x00FFFFFF) | (byte << 24);
        break;
    case 1:
        *value = (*value & 0xFF00FFFF) | (byte << 16);
        break;
    case 2:
        *value = (*value & 0xFFFF00FF) | (byte << 8);
        break;
    case 3:
        *value = (*value & 0xFFFFFF00) | byte;
        break;
    }
}

void car_map_init_sel(s16 *ids, s16 id_count, CarMapCell *table, s16 rows, s16 cols) {
    s16 i;
    s16 j;
    s16 row;
    s16 col;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            table[i * cols + j].flags |= CELL_LOCKED;
            table[i * cols + j].id = -1;
        }
    }
    for (i = 0; i < id_count; i++) {
        if (ids[i] == -1) {
            continue;
        }
        row = i / cols;
        col = i % cols;
        table[row * cols + col].id = ids[i];
        table[row * cols + col].flags = 0;
        if (table[row * cols + col].id >= CAR_GARAGE) {
            table[row * cols + col].flags |= CELL_CUSTOM;
            table[row * cols + col].flags |= CELL_LOCKED;
            continue;
        }
#ifndef __MWERKS__
        /* From TheMrIron2/fzgx-ps3: F-Zero AX has its 14 arcade machines available from the start regardless of GX unlocks. */
        if (race_select.flags & SELECT_AX) {
            continue;
        }
#endif
        if (!car_is_owned(table[row * cols + col].id)) {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        }
        if (!car_is_available_as_rival(table[row * cols + col].id)) {
            table[row * cols + col].flags |= CELL_LOCKED;
        }
        if ((race_select.flags & SELECT_AX) != 0 && !car_is_owned(table[row * cols + col].id)) {
            table[row * cols + col].flags |= CELL_LOCKED;
        }
        if ((race_select.flags & SELECT_FOR_STORY) != 0 && table[row * cols + col].id != 6 &&
            (table[row * cols + col].flags & CELL_UNAVAILABLE) == 0) {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        }
    }
}

static inline void car_map_set_cell(CarMapCell *table, s16 row, s16 cols, s16 col, s16 *ids, s16 n, s32 found) {
    table[row * cols + col].id = ids[n];
    table[row * cols + col].flags = 0;
    if (found == 1) {
        table[row * cols + col].flags |= CELL_UNAVAILABLE;
    } else if ((car_get_kind_flags(table[row * cols + col].id) & CAR_KIND_AX) != 0) {
        table[row * cols + col].flags |= CELL_LOCKED;
    } else {
        table[row * cols + col].flags |= CELL_UNAVAILABLE;
    }
}

void car_map_init_fzcar_sel(s16 *ids, s16 id_count, CarMapCell *table, s16 rows, s16 cols) {
    s16 i;
    s16 k;
    s16 n;
    s16 row;
    s16 col;
    s32 found;

    found = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & CAR_KIND_AX) && game_progress_is_car_owned(i) != 0) {
            found = 1;
            break;
        }
    }
    for (i = 0; i < rows; i++) {
        for (k = 0; k < cols; k++) {
            table[i * cols + k].flags |= CELL_LOCKED;
            table[i * cols + k].id = -1;
        }
    }
    for (n = 0; n < id_count; n++) {
        if (ids[n] == -1) {
            continue;
        }
        row = n / cols;
        col = n % cols;
        car_map_set_cell(table, row, cols, col, ids, n, found);
        if (game_progress_is_car_owned(table[row * cols + col].id) != 0) {
            table[row * cols + col].flags &= ~(CELL_LOCKED | CELL_UNAVAILABLE);
        }
    }
}

void car_map_init_car_shop(s16 *ids, s16 id_count, CarMapCell *table, s16 rows, s16 cols) {
    s16 i;
    s16 k;
    s16 n;
    s16 row;
    s16 col;
    s32 found;

    found = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & CAR_KIND_AX) && game_progress_is_car_owned_or_in_shop(i) != 0) {
            found = 1;
            break;
        }
    }
    for (i = 0; i < rows; i++) {
        for (k = 0; k < cols; k++) {
            table[i * cols + k].flags |= CELL_LOCKED;
            table[i * cols + k].id = -1;
        }
    }
    for (n = 0; n < id_count; n++) {
        if (ids[n] == -1) {
            continue;
        }
        row = n / cols;
        col = n % cols;
        car_map_set_cell(table, row, cols, col, ids, n, found);
        if (game_progress_is_car_owned_or_in_shop(table[row * cols + col].id) != 0) {
            table[row * cols + col].flags &= ~(CELL_LOCKED | CELL_UNAVAILABLE);
        }
        if (game_progress_is_car_owned(table[row * cols + col].id) != 0) {
            table[row * cols + col].flags &= ~(CELL_LOCKED | CELL_UNAVAILABLE);
            table[row * cols + col].flags |= CELL_OWNED;
        }
    }
}

int car_map_is_car_available(s16 id, CarMapCell *table, s16 rows, s16 cols) {
    s16 count;
    s16 i;
    s16 j;

    if (id == -1) {
        return 0;
    }
    count = cols;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < count; j++) {
            if ((table[i * count + j].flags & (CELL_UNAVAILABLE | CELL_LOCKED)) == 0 && id == table[i * count + j].id) {
                return 1;
            }
        }
    }
    return 0;
}

s32 car_map_get_reachable_car(s16 row, s16 col, CarMapCell *table, s16 rows, s16 cols) {
    if (race_select.flags & SELECT_ONLY_AVAILABLE) {
        if (table[row * cols + col].flags & (CELL_UNAVAILABLE | CELL_LOCKED)) {
            return -1;
        }
    } else {
        if (table[row * cols + col].flags & CELL_LOCKED) {
            return -1;
        }
    }
    if (table[row * cols + col].id == -1) {
        return -1;
    }
    return table[row * cols + col].id;
}

s32 car_map_find_car(s16 *grp, s16 *ent, s16 id, u32 mask, CarMapCell *table, s16 rows, s16 cols) {
    s16 count;
    s16 i;
    s16 j;

    if (id == -1) {
        return 0;
    }
    count = cols;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < count; j++) {
            if ((table[i * count + j].flags & mask) == 0 && id == table[i * count + j].id) {
                *grp = i;
                *ent = j;
                return 1;
            }
        }
    }
    return 0;
}

s32 car_map_move_cursor(s16 id, s16 y, s16 x, CarMapCell *table, s16 rows, s16 cols) {
    s16 ent;
    s16 grp;
    s32 res;
    s16 total = rows * cols;

    if (race_select.flags & SELECT_ONLY_AVAILABLE) {
        car_map_find_car(&grp, &ent, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&grp, &ent, id, CELL_LOCKED, table, rows, cols);
    }
    if (x != 0) {
        do {
            ent = (ent + x + total) % cols;
            res = car_map_get_reachable_car(grp, ent, table, rows, cols);
        } while ((s16)res < 0);
    }
    if (y != 0) {
        do {
            grp = (grp + y + total) % rows;
            res = car_map_get_reachable_car(grp, ent, table, rows, cols);
        } while ((s16)res < 0);
    }
    return res;
}

s32 car_map_move_cursor_no_wrap(s32 id, s16 y, s16 x, CarMapCell *table, s16 rows, s16 cols) {
    s16 ent;
    s16 grp;
    s16 prev;
    s32 res;
    s16 total = rows * cols;
    s16 saved;

    if (race_select.flags & SELECT_ONLY_AVAILABLE) {
        car_map_find_car(&grp, &ent, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&grp, &ent, id, CELL_LOCKED, table, rows, cols);
    }
    saved = ent;
    if (x != 0) {
        do {
            prev = ent;
            ent = (ent + x + total) % cols;
            if (x > 0 && prev > ent) {
                break;
            }
            if (x < 0 && prev < ent) {
                break;
            }
            res = car_map_get_reachable_car(grp, ent, table, rows, cols);
            if ((s16)res >= 0) {
                id = res;
                saved = ent;
            }
        } while ((s16)res < 0);
        ent = saved;
    }
    if (y != 0) {
        do {
            prev = grp;
            grp = (grp + y + total) % rows;
            if (y > 0 && prev > grp) {
                break;
            }
            if (y < 0 && prev < grp) {
                break;
            }
            res = car_map_get_reachable_car(grp, ent, table, rows, cols);
            if ((s16)res >= 0) {
                id = res;
            }
        } while ((s16)res < 0);
    }
    return id;
}

static inline s16 car_map_scan_rows(s16 grp, s16 ent, s16 step, CarMapCell *table, s16 rows, s16 cols, s16 *found) {
    s16 cnt = 0;

    do {
        cnt++;
        grp += step;
        if (grp < 0 || rows - 1 < grp) {
            return 100;
        }
    } while ((s16)car_map_get_reachable_car(grp, ent, table, rows, cols) < 0);
    *found = grp;
    return cnt;
}

static inline s16 car_map_scan_cols(s16 grp, s16 ent, s16 step, CarMapCell *table, s16 rows, s16 cols, s16 *found) {
    s16 cnt = 0;

    do {
        cnt++;
        ent += step;
        if (ent < 0 || cols - 1 < ent) {
            return 100;
        }
    } while ((s16)car_map_get_reachable_car(grp, ent, table, rows, cols) < 0);
    *found = ent;
    return cnt;
}

s32 car_map_move_cursor_nearest(s16 player, s32 id, s16 y, s16 x, CarMapCell *table, s16 rows, s16 cols) {
    s16 total = rows * cols;
    s16 row;
    s16 col;
    s16 lo;
    s16 hi;
    s16 lo_cnt;
    s16 hi_cnt;

    if (race_select.flags & SELECT_ONLY_AVAILABLE) {
        car_map_find_car(&row, &col, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&row, &col, id, CELL_LOCKED, table, rows, cols);
    }
    if (x != 0) {
        do {
            col = (col + x + total) % cols;
            id = car_map_get_reachable_car(race_select.anchor[player].row, col, table, rows, cols);
            if ((s16)id < 0) {
                lo_cnt = car_map_scan_rows(race_select.anchor[player].row, col, -1, table, rows, cols, &lo);
                hi_cnt = car_map_scan_rows(race_select.anchor[player].row, col, 1, table, rows, cols, &hi);
                if (lo_cnt != 100 || hi_cnt != 100) {
                    if (lo_cnt < hi_cnt) {
                        id = car_map_get_reachable_car(lo, col, table, rows, cols);
                    } else {
                        id = car_map_get_reachable_car(hi, col, table, rows, cols);
                    }
                }
            } else {
                race_select.repeat[player].row = 0;
            }
        } while ((s16)id < 0);
        race_select.anchor[player].col = col;
        race_select.repeat[player].col = 0;
    }
    if (y != 0) {
        do {
            row = (row + y + total) % rows;
            id = car_map_get_reachable_car(row, race_select.anchor[player].col, table, rows, cols);
            if ((s16)id < 0) {
                lo_cnt = car_map_scan_cols(row, race_select.anchor[player].col, -1, table, rows, cols, &lo);
                hi_cnt = car_map_scan_cols(row, race_select.anchor[player].col, 1, table, rows, cols, &hi);
                if (lo_cnt != 100 || hi_cnt != 100) {
                    if (lo_cnt < hi_cnt) {
                        id = car_map_get_reachable_car(row, lo, table, rows, cols);
                    } else {
                        id = car_map_get_reachable_car(row, hi, table, rows, cols);
                    }
                }
            } else {
                race_select.repeat[player].col = 0;
            }
        } while ((s16)id < 0);
        race_select.anchor[player].row = row;
        race_select.repeat[player].row = 0;
    }
    if (race_select.flags & 0x8000) {
        if (y != 0) {
            if (race_select.cursor[player].col == col) {
                race_select.repeat[player].col++;
            } else {
                race_select.repeat[player].col = 0;
            }
            if (race_select.repeat[player].col > 2) {
                race_select.repeat[player].col = 0;
                race_select.anchor[player].col = race_select.cursor[player].col;
            }
        }
        if (x != 0) {
            if (race_select.cursor[player].row == row) {
                race_select.repeat[player].row++;
            } else {
                race_select.repeat[player].row = 0;
            }
            if (race_select.repeat[player].row > 2) {
                race_select.repeat[player].row = 0;
                race_select.anchor[player].row = race_select.cursor[player].row;
            }
        }
    }
    if (race_select.flags & SELECT_ONLY_AVAILABLE) {
        car_map_find_car(&row, &col, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&row, &col, id, CELL_LOCKED, table, rows, cols);
    }
    race_select.cursor[player].col = col;
    race_select.cursor[player].row = row;
    return id;
}
