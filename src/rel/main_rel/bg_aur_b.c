#include "game/machine_record.h"
#include "types.h"
#include "game/race_select.h"
#include "dol/mem_util.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/part_display.h"

extern int JpegDecReadInfo(void *data, void *info);
extern int JpegDecReadHeader(void *ctx, void *status, void *work, void *data, void *info);
extern void JpegDecDecodeRGBA8(void *handle, u8 *dst, u8 alpha);
extern void JpegDecDecodeYUVPlanes(void *handle, void *tileY, void *tileU, void *tileV);
extern void JpegDecDecodeYUY2(void *handle, void *dst, u32 width, u32 height);

/* A cell of a selection grid. */
typedef struct {
    s16 id;
    u8 pad[2];
    u32 flags;
} GridCell;

#define CELL_UNAVAILABLE 0x80000000
#define CELL_LOCKED 0x40000000

typedef struct {
    u8 pad_0[4];
    GXColor color4; /* 0x4 */
    GXColor color8; /* 0x8 */
    u8 pad_C[9];
    u8 id; /* 0x15 */
} MenuMaterial;

typedef struct {
    u8 pad_0[4];
    MenuMaterial *mat; /* 0x4 */
} MenuModel;

extern void av_material_set_callback(void (*func)(MenuModel *));
extern u32 car_get_kind_flags(s16 id);
extern s32 car_is_owned(s16 id);
extern s32 car_is_available_as_rival(s16 id);
extern s32 game_progress_is_car_owned(s16 id);
extern s32 game_progress_is_car_owned_or_in_shop(s16 id);

void parts_color_callback(MenuModel *model);

int jpeg_decode(void *jpeg, int mode, void *image, void *u_or_width, void *v_or_height, void *work) {
    u8 status[4];
    u8 jpeg_info[8];
    u8 ctx[12];

    if (JpegDecReadInfo(jpeg, jpeg_info) == 0) {
        return 0;
    }
    if (JpegDecReadHeader(ctx, status, work, jpeg, jpeg_info) == 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        JpegDecDecodeRGBA8(ctx, image, 0xff);
        break;
    case 1:
        JpegDecDecodeYUVPlanes(ctx, image, u_or_width, v_or_height);
        break;
    case 2:
        JpegDecDecodeYUY2(ctx, image, (u32)(uintptr_t)u_or_width, (u32)(uintptr_t)v_or_height);
        break;
    }
    return 1;
}

MachineRecord *parts_color_record;
s16 parts_color_kind;
s16 parts_color_part_id;

void parts_set_color_record(MachineRecord *data) {
    parts_color_record = data;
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
    c->r = c->r * k;
    c->g = c->g * k;
    c->b = c->b * k;
}

void parts_color_callback(MenuModel *model) {
    MachineRecord *data;
    s16 idx;
    s16 i;
    u32 color;
    MenuMaterial *mat;
    GXColor c;

    data = parts_color_record;
    idx = parts_color_kind;
    for (i = 0; i < 1; i++) {
        if (data == NULL || (data->flags & 0x80000000) == 0 || (data->flags & 0x40000000) == 0) {
            color = parts_get_default_color(parts_color_part_id, i);
        } else {
            color = data->parts[idx].colors[i];
        }
        mat = model->mat;
        if (mat->id == (u8)color) {
            c.r = color >> 24;
            c.g = color >> 16;
            c.b = color >> 8;
            c.a = 0xFF;
            mem_util_copy(&mat->color8, &c, 4);
            color_scale(&c, 1.0f);
            mem_util_copy(&model->mat->color4, &c, 4);
        }
    }
}

u32 parts_get_color_byte(u32 value, s16 index) {
    u32 result = (u32)-1;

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
        *value = (*value & 0x00FFFFFF) | ((u32)byte << 24);
        break;
    case 1:
        *value = (*value & 0xFF00FFFF) | ((u32)byte << 16);
        break;
    case 2:
        *value = (*value & 0xFFFF00FF) | ((u32)byte << 8);
        break;
    case 3:
        *value = (*value & 0xFFFFFF00) | byte;
        break;
    }
}

void car_map_init_sel(s16 *ids, s16 id_count, GridCell *table, s16 rows, s16 cols) {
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
        if (table[row * cols + col].id >= 0x29) {
            table[row * cols + col].flags |= 0x20000000;
            table[row * cols + col].flags |= CELL_LOCKED;
            continue;
        }
        if (!car_is_owned(table[row * cols + col].id)) {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        }
        if (!car_is_available_as_rival(table[row * cols + col].id)) {
            table[row * cols + col].flags |= CELL_LOCKED;
        }
        if ((race_select.flags & 0x40000000) != 0 && !car_is_owned(table[row * cols + col].id)) {
            table[row * cols + col].flags |= CELL_LOCKED;
        }
        if ((race_select.flags & 0x02000000) != 0 && table[row * cols + col].id != 6 &&
            (table[row * cols + col].flags & CELL_UNAVAILABLE) == 0) {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        }
    }
}

void car_map_init_fzcar_sel(s16 *ids, s16 id_count, GridCell *table, s16 rows, s16 cols) {
    s16 i;
    s16 k;
    s16 n;
    s16 row;
    s16 col;
    s32 found;

    found = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & 0x10000000) && game_progress_is_car_owned(i) != 0) {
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
        table[row * cols + col].id = ids[n];
        table[row * cols + col].flags = 0;
        if (found == 1) {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        } else if ((car_get_kind_flags(table[row * cols + col].id) & 0x10000000) != 0) {
            table[row * cols + col].flags |= CELL_LOCKED;
        } else {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        }
        if (game_progress_is_car_owned(table[row * cols + col].id) != 0) {
            table[row * cols + col].flags &= 0x3FFFFFFF;
        }
    }
}

void car_map_init_car_shop(s16 *ids, s16 id_count, GridCell *table, s16 rows, s16 cols) {
    s16 i;
    s16 k;
    s16 n;
    s16 row;
    s16 col;
    s32 found;

    found = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & 0x10000000) && game_progress_is_car_owned_or_in_shop(i) != 0) {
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
        table[row * cols + col].id = ids[n];
        table[row * cols + col].flags = 0;
        if (found == 1) {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        } else if ((car_get_kind_flags(table[row * cols + col].id) & 0x10000000) != 0) {
            table[row * cols + col].flags |= CELL_LOCKED;
        } else {
            table[row * cols + col].flags |= CELL_UNAVAILABLE;
        }
        if (game_progress_is_car_owned_or_in_shop(table[row * cols + col].id) != 0) {
            table[row * cols + col].flags &= 0x3FFFFFFF;
        }
        if (game_progress_is_car_owned(table[row * cols + col].id) != 0) {
            table[row * cols + col].flags &= 0x3FFFFFFF;
            table[row * cols + col].flags |= 0x08000000;
        }
    }
}

int car_map_is_car_available(s16 id, GridCell *table, s16 rows, s16 cols) {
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

s32 car_map_get_reachable_car(s16 row, s16 col, GridCell *table, s16 rows, s16 cols) {
    if (race_select.flags & 0x20000) {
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

s32 car_map_find_car(s16 *grp, s16 *ent, s16 id, u32 mask, GridCell *table, s16 rows, s16 cols) {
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

s32 car_map_move_cursor(s16 id, s16 y, s16 x, GridCell *table, s16 rows, s16 cols) {
    s16 ent;
    s16 grp;
    s32 res;
    s16 total = (rows * cols);

    if (race_select.flags & 0x20000) {
        car_map_find_car(&grp, &ent, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&grp, &ent, id, CELL_LOCKED, table, rows, cols);
    }
    if (x != 0) {
        do {
            ent = ((ent + x + total) % cols);
            res = car_map_get_reachable_car(grp, ent, table, rows, cols);
        } while ((s16)res < 0);
    }
    if (y != 0) {
        do {
            grp = ((grp + y + total) % rows);
            res = car_map_get_reachable_car(grp, ent, table, rows, cols);
        } while ((s16)res < 0);
    }
    return res;
}

s32 car_map_move_cursor_no_wrap(s32 id, s16 y, s16 x, GridCell *table, s16 rows, s16 cols) {
    s16 ent;
    s16 grp;
    s16 prev;
    s32 res;
    s16 total = (rows * cols);
    s16 saved;

    if (race_select.flags & 0x20000) {
        car_map_find_car(&grp, &ent, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&grp, &ent, id, CELL_LOCKED, table, rows, cols);
    }
    saved = ent;
    if (x != 0) {
        do {
            prev = ent;
            ent = ((ent + x + total) % cols);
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
            grp = ((grp + y + total) % rows);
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

static inline s16 car_map_scan_rows(s16 grp, s16 ent, s16 step, GridCell *table, s16 rows, s16 cols, s16 *found) {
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

static inline s16 car_map_scan_cols(s16 grp, s16 ent, s16 step, GridCell *table, s16 rows, s16 cols, s16 *found) {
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

s32 car_map_move_cursor_nearest(s16 player, s32 id, s16 y, s16 x, GridCell *table, s16 rows, s16 cols) {
    s16 total = (rows * cols);
    s16 row;
    s16 col;
    s16 lo;
    s16 hi;
    s16 lo_cnt;
    s16 hi_cnt;

    if (race_select.flags & 0x20000) {
        car_map_find_car(&row, &col, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&row, &col, id, CELL_LOCKED, table, rows, cols);
    }
    if (x != 0) {
        do {
            col = ((col + x + total) % cols);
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
            row = ((row + y + total) % rows);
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
    if (race_select.flags & 0x20000) {
        car_map_find_car(&row, &col, id, CELL_UNAVAILABLE | CELL_LOCKED, table, rows, cols);
    } else {
        car_map_find_car(&row, &col, id, CELL_LOCKED, table, rows, cols);
    }
    race_select.cursor[player].col = col;
    race_select.cursor[player].row = row;
    return id;
}
