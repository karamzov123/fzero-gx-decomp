#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "font.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"

typedef struct {
    u8 kind;
    u8 color_code;
    u8 flags;
    u8 pad_3;
    s16 x;
    s16 y;
    s16 cursor_x;
    u8 pad_A[2];
    char *name;
} PrintEntry;

#include "game/font_info.h"
extern void font_set_color(GXColor value);
extern void sprite_clear_wide_anchor(void);
extern void sprite_save_wide_anchor(void);
extern void sprite_restore_wide_anchor(void);
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern void debug_print_set_font_color(u32 color_code);

/* .data 0x35990..0x359D8 (string literals from debug_print_puts follow at 0x359A0..0x359D8) */
u32 debug_print_font_types[3] = { 3, 3, 0 };
s32 debug_print_enabled = 1;

/* .bss 0x6F648..0x71670 (emitted in natural first-access order) */
PrintEntry debug_print_entry;
char print_str_buf[0x1000];
PrintEntry debug_print_entries[0x100];
s32 debug_print_entry_count;
s32 print_all_str_warned;
s32 print_ps_comm_warned;
s32 print_bss_pad[3];

void debug_print_flush_buffer(void) {
    s32 dup[0x100];
    s32 i;
    s32 n;
    size_t len;
    char *name;
    s32 j;

    debug_print_entry.name = print_str_buf;
    n = 0;
    for (i = 0; i < debug_print_entry_count; i++) {
        if (debug_print_entries[i].flags & 1) {
            name = debug_print_entries[i].name;
            len = strlen(name);
            if (i != 0) {
                debug_print_entries[n] = debug_print_entries[i];
                strcpy(debug_print_entry.name, name);
            }
            debug_print_entries[n].name = debug_print_entry.name;
            n++;
            debug_print_entry.name += len + 1;
        }
    }
    debug_print_entry_count = n;

    for (i = n - 1; i >= 0; i--) {
        dup[i] = 0;
    }

    for (i = n - 1; i >= 1; i--) {
        if (dup[i] == 0) {
            for (j = i - 1; j >= 0; j--) {
                if (debug_print_entries[i].x == debug_print_entries[j].x &&
                    debug_print_entries[i].y == debug_print_entries[j].y &&
                    debug_print_entries[i].flags == debug_print_entries[j].flags &&
                    debug_print_entries[i].kind == debug_print_entries[j].kind) {
                    dup[j] = 1;
                }
            }
        }
    }

    debug_print_entry.name = print_str_buf;
    n = 0;
    for (i = 0; i < debug_print_entry_count; i++) {
        if (dup[i] == 0) {
            len = strlen(debug_print_entries[i].name);
            name = debug_print_entries[i].name;
            if (i != 0) {
                debug_print_entries[n] = debug_print_entries[i];
                strcpy(debug_print_entry.name, name);
            }
            debug_print_entries[n].name = debug_print_entry.name;
            n++;
            debug_print_entry.name += len + 1;
        }
    }
    debug_print_entry_count = n;
}

void debug_print_draw_kind(int kind) {
    int i;

    font_reset();
    font_set_type((((u32 *)&debug_print_font_types))[(u8)kind]);
    sprite_save_wide_anchor();
    sprite_clear_wide_anchor();

    for (i = 0; i < (int)debug_print_entry_count; i++) {
        if ((u8)kind == debug_print_entries[i].kind) {
            if (((debug_print_entries[i].flags >> 1) & 1) != 0) {
                font_set_pos_and_home_x(
                    (debug_print_entries[i].x + debug_print_entries[i].cursor_x),
                    debug_print_entries[i].y,
                    debug_print_entries[i].x);
            } else {
                font_set_pos_in_cells(
                    (debug_print_entries[i].x + debug_print_entries[i].cursor_x),
                    debug_print_entries[i].y);
            }
            debug_print_set_font_color(debug_print_entries[i].color_code);
            font_print( (const char *)(const u8 *)((debug_print_entries[i].name)));
        }
    }

    font_reset();
    sprite_restore_wide_anchor();
}

void debug_print_set_font_color(u32 color_code) {
    u32 r;
    u32 g;
    u32 b;
    GXColor color;
    r = ((color_code & 0xC0) | 63);
    g = (((color_code << 2) & 0xC0) | 63);
    b = (((color_code << 4) & 0xC0) | 63);
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = (((color_code & 0x3) << 6) | 63);
    font_set_color(color);
}

// Stores the current value in the driver's status byte.
void debug_print_set_kind(u8 value) {
    debug_print_entry.kind = value;
}

// Stores the value in the driver's secondary byte-sized state field.
void debug_print_set_color_code(u8 value) {
    debug_print_entry.color_code = value;
}

struct PrintEntryPos {
    u8 pad_0[0x2];
    u8 flags;
    u8 pad_3[0x1];
    u16 x;
    u16 y;
    u16 cursor_x;
};

void debug_print_set_pos_in_cells(u32 col, u32 row) {
    u8 flags;
    flags = (*((struct PrintEntryPos *)&debug_print_entry)).flags;
    (*((struct PrintEntryPos *)&debug_print_entry)).x = col;
    (*((struct PrintEntryPos *)&debug_print_entry)).y = row;
    (*((struct PrintEntryPos *)&debug_print_entry)).cursor_x = 0;
    (*((struct PrintEntryPos *)&debug_print_entry)).flags = (flags & 0xFFFFFFFD);
}

// Set the two values and mark the shared state as ready.
void debug_print_set_pos(u16 x, u16 y) {
    u8 flags;

    flags = debug_print_entry.flags;
    debug_print_entry.x = x;
    debug_print_entry.y = y;
    debug_print_entry.cursor_x = 0;
    debug_print_entry.flags = flags | 2;
}


int debug_print_puts(const char *str) {
    size_t len = strlen(str);
    char *dst = debug_print_entry.name;
    char *end = dst + len + 1;
    s32 scale_x;
    s32 scale_y;
    s32 lines;
    PrintEntry *p;

    if (debug_print_enabled == 0) {
        return 0;
    }
    if (end >= print_str_buf + sizeof(print_str_buf)) {
        if (print_all_str_warned == 0) {
            OSReport("[ERROR] print.c : all_str\n");
            print_all_str_warned = 1;
        }
        return 0;
    }
    if (debug_print_entry_count + 1 >= 0x100) {
        if (print_ps_comm_warned == 0) {
            OSReport("[ERROR] print.c : ps_comm\n");
            print_ps_comm_warned = 1;
        }
        return 0;
    }
    debug_print_entries[debug_print_entry_count] = debug_print_entry;
    strcpy(dst, str);
    p = &debug_print_entry;
    debug_print_entry_count++;
    debug_print_entry.name = end;
    if ((p->flags >> 1) & 1) {
        scale_x = font_table[debug_print_font_types[debug_print_entry.kind]].width;
    } else {
        scale_x = 1;
    }
    if ((p->flags >> 1) & 1) {
        scale_y = font_table[debug_print_font_types[debug_print_entry.kind]].height;
    } else {
        scale_y = 1;
    }
    if (strrchr(str, '\n') != NULL) {
        debug_print_entry.cursor_x = scale_x * (strlen(strrchr(str, '\n')) - 1);
    } else {
        debug_print_entry.cursor_x += scale_x * strlen(str);
    }
    for (lines = 0; strchr(str, '\n') != NULL; lines++) {
        str = strchr(str, '\n') + 1;
    }
    debug_print_entry.y += lines * scale_y;
    return 1;
}


void debug_print_init(void) {
    debug_print_entry_count = 0;
    debug_print_entry.name = print_str_buf;
}

void debug_print_enable(void) {
    debug_print_enabled = 1;
}

// Clear the driver's first state field.
void debug_print_disable(void) {
    debug_print_enabled = 0;
}

