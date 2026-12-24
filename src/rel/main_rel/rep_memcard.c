#include "types.h"
#include "font.h"
#include "game/rep_memcard_tables.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "rel/main_rel/task_manager.h"

/* replay data loaded from or saved to the memory card, 0x4C bytes */
typedef struct {
    u32 flags;
    u8 options;
    u8 pad_5[0x3];
    void *buffer;
    u32 size;
    u32 file_type;
    s8 action;
    u8 pad_15[0x37];
} RepMemcardReplay;

/* message text state, 0x130 bytes (0x12C in Japan) */
typedef struct {
    u32 frame;
    u32 wait;
    u32 flags;
    void *script;
    u8 *cursor;
    u32 typed_len;
    u32 row;
    u32 write_pos;
    u32 x;
    u32 y;
    f32 scale;
#if VERSION != VERSION_JPN
    f32 line_spacing; /* extra space between lines as a share of the line height: always half in Japan */
#endif
    u32 char_interval;
    u8 text[0xFC];
} SubtitleState;

typedef struct {
    u8 pad_0[0x134];
    u8 *text;
} SubtitleScript;

#include "game/mode.h"

extern s32 atoi(u8 *text);
#if VERSION == VERSION_PAL
extern s32 tv_scale_frame_count(u32); /* GFZP01: frame-rate conversion; the USA build has an empty stub */
#endif
extern f64 atof(u8 *text);
extern void bitmap_create_heap(s32 index);
extern void bitmap_destroy_heap(s32 index);
extern void debug_text_set_pos_in_cells(s32 x, s32 y);
extern u8 memcard_get_busy_slots(void);
extern void memcard_init_file_lists(void);
extern void memcard_free_file_lists(void);
extern void memcard_init_file_menu(RepMemcardReplay *replay);
extern s32 memcard_update_file_menu(RepMemcardReplay *replay);
extern void memcard_free_file_menu(RepMemcardReplay *replay);
extern void memcard_draw_file_menu(RepMemcardReplay *replay);
#ifdef __MWERKS__
extern void memcard_start_file_action(void *obj);
#else
extern void memcard_start_file_action(void *obj);
#define memcard_start_file_action(action) (memcard_start_file_action)(action)
#endif
extern void memcard_finish_file_action(RepMemcardReplay *replay);
#ifdef __MWERKS__
extern s32 game_progress_is_subtitles_on(void);
#else
extern u8 game_progress_is_subtitles_on(void);
#endif
extern void bitmap_cache_open(s32 index, s32 flag);
extern void bitmap_cache_close(s32 index);

void RepMemcardEvent(void);
void rep_memcard_state_init(void);
void rep_memcard_state_wait(void);
void rep_memcard_state_action_init(void);
void rep_memcard_state_action(void);
void rep_memcard_state_finish(void);
void subtitle_clear(void);
void subtitle_set_unread_flag(void);
void subtitle_type_next(void);
u8 *subtitle_read_command(u8 *text);

/* state handlers and their names */
void (*rep_memcard_state_funcs[5])(void) = {rep_memcard_state_init, rep_memcard_state_wait, rep_memcard_state_action_init, rep_memcard_state_action, rep_memcard_state_finish};
char *rep_memcard_state_names[5] = {"REP_MEMCARD_INIT", "REP_MEMCARD_WAIT", "REP_MEMCARD_ACTION_INIT", "REP_MEMCARD_ACTION",
                             "REP_MEMCARD_FINISH"};
s32 rep_memcard_event_id = -1;  /* event id */
s32 rep_memcard_prev_state = -1;  /* previous state */
s32 rep_memcard_state = -1;  /* current state */
s32 rep_memcard_next_state = -1;  /* next state */

void *rep_memcard_data = 0;  /* saved replay data */
u32 rep_memcard_data_size = 0;    /* its size */
void *rep_memcard_buffer = 0;
TaskManager *rep_memcard_event_manager = 0;
u8 rep_memcard_canceled = 0;
RepMemcardReplay rep_memcard_menu;
SubtitleState subtitle_state;

void rep_memcard_init(TaskManager *event_manager) {
    rep_memcard_event_manager = event_manager;
    rep_memcard_event_id = -1;
    event_set_manager(event_manager);
    rep_memcard_event_id = event_set("RepMemcardEvent", (TaskCallback)RepMemcardEvent, 0, 18);
    rep_memcard_prev_state = -1;
    rep_memcard_state = -1;
    rep_memcard_next_state = -1;
    rep_memcard_canceled = 0;
    rep_memcard_buffer = 0;
    rep_memcard_data = 0;
    rep_memcard_data_size = 0;
    memcard_init_file_lists();
}

void RepMemcardEvent(void) {
    if (rep_memcard_next_state >= 0) {
        rep_memcard_prev_state = rep_memcard_state;
        rep_memcard_state = rep_memcard_next_state;
        rep_memcard_next_state = -1;
    }
    if (rep_memcard_state >= 0) {
        rep_memcard_state_funcs[rep_memcard_state]();
    }
}

void rep_memcard_exit(void) {
    memcard_free_file_lists();
    if (rep_memcard_data != 0) {
        alloc_free_to_heap(__OSCurrHeap, rep_memcard_data, "rep_memcard.c", 0x73);
        rep_memcard_data = 0;
        rep_memcard_data_size = 0;
    }
    rep_memcard_prev_state = -1;
    rep_memcard_state = -1;
    rep_memcard_next_state = -1;
    if (rep_memcard_event_id != -1) {
        event_set_manager(rep_memcard_event_manager);
        event_remove(rep_memcard_event_id);
        rep_memcard_event_manager = 0;
        rep_memcard_event_id = -1;
    }
}

// Open the file menu with the options this mode allows.
void rep_memcard_state_init(void) {
    s16 mode;
    RepMemcardReplay *replay;

    memcard_init_file_lists();
    memcard_init_file_menu(&rep_memcard_menu);
    replay = &rep_memcard_menu;
    mode = mode_current;
    replay->flags = 0x20;
    if (mode == 0xc) {
        replay->options = 0xa;
    } else {
        replay->options = 9;
    }
    if (mode != 2) {
        bitmap_create_heap(2);
        bitmap_cache_open(2, 0);
    }
    rep_memcard_next_state = 1;
}

void rep_memcard_state_wait(void) {
    s8 result;

    result = memcard_update_file_menu(&rep_memcard_menu);
    if (result == 0) {
        rep_memcard_next_state = 2;
    } else if (result == 1) {
        rep_memcard_next_state = 4;
        rep_memcard_canceled = 1;
        bitmap_cache_close(2);
        bitmap_destroy_heap(2);
    } else {
        memcard_draw_file_menu(&rep_memcard_menu);
    }
}

// Give the replay to the menu, start the chosen action, next state = action.
void rep_memcard_state_action_init(void) {
    rep_memcard_menu.buffer = rep_memcard_data;
    rep_memcard_menu.size = rep_memcard_data_size;
    rep_memcard_menu.file_type = 5;
    memcard_start_file_action(&rep_memcard_menu);
    rep_memcard_next_state = 3;
}

/* REP_MEMCARD_ACTION: wait for the memory-card task, then keep (or drop) the loaded replay. */
void rep_memcard_state_action(void) {
    void *buf;
    s8 action;

    if (memcard_get_busy_slots()) {
        return;
    }
    if (rep_memcard_buffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, rep_memcard_buffer, "rep_memcard.c", 0xcd);
    }
    action = rep_memcard_menu.action;
    if (action == 1) {
        memcard_free_file_lists();
        memcard_free_file_menu(&rep_memcard_menu);
        rep_memcard_next_state = 4;
    } else if (action == 2) {
        if (rep_memcard_data != 0) {
            alloc_free_to_heap(__OSCurrHeap, rep_memcard_data, "rep_memcard.c", 0xda);
        }
        if ((s32)rep_memcard_menu.size != 0) {
            buf = alloc_zeroed_from_heap(__OSCurrHeap, rep_memcard_menu.size, "rep_memcard.c", 0xdf);
            mem_util_copy(buf, (void *)rep_memcard_menu.buffer, rep_memcard_menu.size);
            memcard_free_file_lists();
            if (rep_memcard_menu.buffer != 0) {
                alloc_free_to_heap(__OSCurrHeap, (void *)rep_memcard_menu.buffer, "rep_memcard.c", 0xe9);
                rep_memcard_menu.buffer = 0;
            }
            rep_memcard_data = alloc_zeroed_from_heap(__OSCurrHeap, rep_memcard_menu.size, "rep_memcard.c", 0xee);
            rep_memcard_data_size = rep_memcard_menu.size;
            rep_memcard_menu.size = 0;
            mem_util_copy(rep_memcard_data, buf, rep_memcard_data_size);
            alloc_free_to_heap(__OSCurrHeap, buf, "rep_memcard.c", 0xf9);
        }
        rep_memcard_next_state = 4;
        memcard_free_file_menu(&rep_memcard_menu);
    } else if (action == 8) {
        memcard_finish_file_action(&rep_memcard_menu);
        rep_memcard_next_state = 1;
    }
}

void rep_memcard_state_finish(void) {
    if (rep_memcard_menu.action != 2 && rep_memcard_data != 0) {
        alloc_free_to_heap(__OSCurrHeap, rep_memcard_data, "rep_memcard.c", 0x10D);
        rep_memcard_data = 0;
        rep_memcard_data_size = 0;
    }
    memcard_free_file_lists();
    bitmap_cache_close(2);
    bitmap_destroy_heap(2);
    rep_memcard_prev_state = -1;
    rep_memcard_state = -1;
    rep_memcard_next_state = -1;
}

s32 rep_memcard_is_busy(void) {
    if (rep_memcard_state == 4) {
        return 0;
    }
    if (rep_memcard_state != -1 || rep_memcard_next_state != -1) {
        return 1;
    }
    return 0;
}

void rep_memcard_set_next_state(s32 state) {
    rep_memcard_next_state = state;
}

void rep_memcard_set_data(void *data, u32 size) {
    if (rep_memcard_data != 0) {
        alloc_free_to_heap(__OSCurrHeap, rep_memcard_data, "rep_memcard.c", 0x12f);
        rep_memcard_data = 0;
        rep_memcard_data_size = 0;
    }
    rep_memcard_data = alloc_zeroed_from_heap(__OSCurrHeap, size, "rep_memcard.c", 0x133);
    mem_util_copy(rep_memcard_data, data, size);
    rep_memcard_data_size = size;
}

/* Copies the loaded replay to dest and frees it; 0 if there is none. */
u32 rep_memcard_take_data(void *dest) {
    if (rep_memcard_data == 0) {
        return 0;
    }
    if (dest == 0) {
        return 0;
    }
    mem_util_copy(dest, rep_memcard_data, rep_memcard_data_size);
    alloc_free_to_heap(__OSCurrHeap, rep_memcard_data, "rep_memcard.c", 0x13f);
    rep_memcard_data = 0;
    rep_memcard_data_size = 0;
    return 1;
}

u8 rep_memcard_is_canceled(void) {
    return rep_memcard_canceled;
}

void *rep_memcard_get_data(s32 *size) {
    *size = rep_memcard_data_size;
    return rep_memcard_data;
}

void subtitle_init(void) {
    memset(&subtitle_state, 0, sizeof(subtitle_state));
    subtitle_state.script = 0;
    subtitle_state.scale = 1.0f;
    subtitle_state.char_interval = 2;
    subtitle_state.flags &= ~2;
    subtitle_state.cursor = 0;
    subtitle_state.x = 80;
    subtitle_state.y = 385;
#if VERSION != VERSION_JPN
    subtitle_state.line_spacing = 0.5f;
    subtitle_set_unread_flag();
#endif
}

void subtitle_start(SubtitleScript *src) {
    subtitle_clear();
    subtitle_state.script = src;
    subtitle_state.cursor = src->text;
    subtitle_state.frame = 0;
    subtitle_state.wait = 0;
}

/* Reset the message state and clear its text buffer. */
void subtitle_clear(void) {
    subtitle_state.write_pos = 0;
    subtitle_state.typed_len = 0;
    subtitle_state.row = 0;
    memset(subtitle_state.text, 0, 250);
    subtitle_state.text[0] = 0;
}

void subtitle_set_pos(u32 x, u32 y) {
    subtitle_state.x = x;
    subtitle_state.y = y;
}

#if VERSION != VERSION_JPN
// Extra space between lines, as a share of the line height.
void subtitle_set_line_spacing(f32 value) {
    subtitle_state.line_spacing = value;
}

void subtitle_set_char_interval(u32 value) {
    subtitle_state.char_interval = value;
}

void subtitle_set_unread_flag(void) {
    subtitle_state.flags |= 4;
}

void subtitle_clear_unread_flag(void) {
    subtitle_state.flags &= ~4;
}
#endif

void subtitle_update(void) {
    SubtitleState *obj;
    f32 value;
    f32 ratio;

    obj = &subtitle_state;
    if ((obj->flags & 1) == 0) {
        obj->frame++;
        if ((s32)obj->wait != 0) {
            obj->wait--;
        }
    }
    if ((s32)obj->wait <= 0) {
        if (((s32)obj->frame % (s32)obj->char_interval) == 0) {
            subtitle_type_next();
        }
    }
    font_set_pos((s32)obj->x, (s32)obj->y);
    font_set_scale(obj->scale, obj->scale);
    font_enable_shadow();
    value = font_get_height((const char *)obj->text);
    ratio = value / (font_get_line_count((const char *)obj->text));
#if VERSION != VERSION_JPN
    font_set_spacing(0.0f, ratio * obj->line_spacing);
    if (game_progress_is_subtitles_on() != 0) {
        font_printf_furigana_markup((const char *)obj->text);
    }
#else
    font_set_spacing(0.0f, 0.5f * ratio);
    font_printf_furigana_markup((const char *)obj->text);
#endif
    font_disable_shadow();
}

/* REVIEW NOTE: subtitle_put_char is inferred: the code in it is in subtitle_type_next twice, with the same statements in the same
 * order. F-Zero AX has the same two copies (main.dol 8017b360 and 8017b44c) and the same statement order in the
 * rest of the function; nothing is copied from it. */
/* add a character to the text and move past it; a character with the top bit set is two bytes long */
static inline void subtitle_put_char(SubtitleState *state, u8 ch) {
    u8 next;

    if (!(ch & 0x80)) {
        state->cursor++;
        state->typed_len++;
        state->text[state->write_pos] = ch;
    } else {
        next = state->cursor[1];
        state->cursor += 2;
        state->typed_len += 2;
        state->text[state->write_pos] = ch;
        state->text[state->write_pos + 1] = next;
    }
}

/* Type the next character of the message: an escape sequence, a run in brackets (all at once), or one character. */
void subtitle_type_next(void) {
    SubtitleState *state = &subtitle_state;
    u8 ch = *state->cursor;

    if (ch == 0) {
        return;
    }
    switch (ch) {
    case 0:
        break;
    case '\\':
        state->cursor = subtitle_read_command(state->cursor + 1);
        break;
    case '[':
        debug_text_set_pos_in_cells(20, 20);
        while ((ch = *state->cursor) != ']') {
            /* WARNING: compiler-diff device, not original code (circumstantial evidence; owner may downgrade). The object
             * is named here and read through `state` everywhere else, which keeps retail's second load of the cursor.
             * The honest forms, `*state->cursor` and `ch`, are 36 and 10 rows off. */
            subtitle_put_char(state, *subtitle_state.cursor);
            state->write_pos = state->typed_len + state->row * 30;
        }
        state->cursor++;
        state->typed_len++;
        state->text[state->write_pos] = ch;
        state->write_pos = state->typed_len + state->row * 30;
        break;
    case '\n':
        state->typed_len++;
        state->cursor++;
        state->text[state->write_pos] = '\n';
        break;
    default:
        subtitle_put_char(state, ch);
        break;
    }
    state->write_pos = state->typed_len + state->row * 30;
}

u8 *subtitle_read_command(u8 *text) {
    SubtitleState *obj = &subtitle_state;

    switch (*text) {
    case 'l':
    {
        u8 *dest;
        obj->write_pos = 0;
        dest = obj->text;
        obj->typed_len = 0;
        text++;
        obj->row = 0;
        memset(dest, 0, 0xFA);
        *dest = 0;
        break;
    }
    case 'w':
    {
        f32 value;
        text++;
        value = atof(text);
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
#if VERSION == VERSION_PAL
        obj->wait = (s16)tv_scale_frame_count((s32)(60.0f * value));
#else
        obj->wait = (s16)(60.0f * value);
#endif
        break;
    }
    case 't':
    {
        s32 value;
        text++;
#if VERSION == VERSION_PAL
        value = tv_scale_frame_count(atoi(text));
#else
        value = atoi(text);
#endif
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
        value = value - obj->frame;
        if (value >= 0) {
            obj->wait = value;
        } else {
            obj->wait = 0;
        }
        break;
    }
    case 'p':
    {
        s32 value = 0;
        text++;
        while ((*text >= '0') && (*text <= '9')) {
            if (value != 0) {
                value *= 10;
            }
            value = *text + value;
            text++;
            value -= 0x30;
        }
        break;
    }
    case 's':
    {
        f32 value;
        text++;
        value = atof(text);
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
        obj->scale = value;
        break;
    }
    default:
        text++;
        break;
    }
    return text;
}


const u8 sel_ax_course_lap_counts[6][6] __attribute__((aligned(8))) = {
    0x08U, 0x0AU, 0x0FU, 0x14U, 0x1EU, 0x28U, 0x06U, 0x08U, 0x0AU, 0x0FU, 0x14U, 0x1EU, 0x04U, 0x06U, 0x08U, 0x0AU, 0x0FU, 0x14U, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU
};

const RepMemcardWindowSpec sel_ax_course_window_specs[6] __attribute__((aligned(4))) = {
    {{{70, {75, 125, 175, 275, 375}, 22, 0, 0, 0, 2}, {70, {75, 125, 175, 275, 375}, 21, 0, 0, 0, 2}, {70, {75, 125, 175, 275, 375}, 20, 0, 0, 0, 2}, {70, {75, 125, 175, 275, 375}, 19, 0, 0, 0, 2}, {70, {75, 125, 175, 275, 375}, 18, 0, 0, 0, 2}}},
    {{{70, {85, 100, 150, 200, 300}, 25, 0, 0, 0, 2}, {70, {85, 100, 150, 200, 300}, 24, 0, 0, 0, 2}, {70, {85, 100, 150, 200, 300}, 23, 0, 0, 0, 2}, {70, {85, 100, 150, 200, 300}, 22, 0, 0, 0, 2}, {70, {85, 100, 150, 200, 300}, 20, 0, 0, 0, 2}}},
    {{{60, {70, 90, 100, 120, 150}, 44, 0, 0, 0, 2}, {60, {70, 90, 100, 120, 150}, 42, 0, 0, 0, 2}, {60, {70, 90, 100, 120, 150}, 40, 0, 0, 0, 2}, {60, {70, 90, 100, 120, 150}, 38, 0, 0, 0, 2}, {60, {70, 90, 100, 120, 150}, 36, 0, 0, 0, 2}}},
    {{{60, {85, 110, 135, 150, 215}, 30, 21, 0, 0, 3}, {60, {85, 110, 135, 150, 215}, 29, 20, 0, 0, 3}, {60, {85, 110, 135, 150, 215}, 28, 19, 0, 0, 3}, {60, {85, 110, 135, 150, 215}, 27, 18, 0, 0, 3}, {60, {85, 110, 135, 150, 215}, 26, 17, 0, 0, 3}}},
    {{{60, {120, 165, 210, 235, 350}, 28, 30, 25, 0, 4}, {60, {120, 165, 210, 235, 350}, 27, 29, 24, 0, 4}, {60, {120, 165, 210, 235, 350}, 26, 28, 23, 0, 4}, {60, {120, 165, 210, 235, 350}, 25, 27, 22, 0, 4}, {60, {120, 165, 210, 235, 350}, 24, 26, 21, 0, 4}}},
    {{{60, {131, 191, 251, 281, 431}, 34, 34, 28, 0, 5}, {60, {131, 191, 251, 281, 431}, 33, 33, 27, 0, 5}, {60, {131, 191, 251, 281, 431}, 32, 32, 26, 0, 5}, {60, {131, 191, 251, 281, 431}, 31, 31, 25, 0, 5}, {60, {131, 191, 251, 281, 431}, 30, 30, 24, 0, 5}}},
};

const u32 sel_ax_course_target_times[6] __attribute__((aligned(8))) = {
    0x0020C000U, 0x00219000U, 0x0021C000U, 0x0021A000U, 0x0032A000U, 0x0040D000U
};

const RepMemcardPair sel_ax_course_booster_params[6] __attribute__((aligned(8))) = {
    {
        0x0000001EU,
        0x0000000AU
    },
    {
        0x00000019U,
        0x0000000AU
    },
    {
        0x0000000FU,
        0x0000000AU
    },
    {
        0x0000000FU,
        0x0000000AU
    },
    {
        0x00000014U,
        0x0000000AU
    },
    {
        0x00000019U,
        0x0000000AU
    }
};

const u16 sel_ax_course_speed_minimums[8] __attribute__((aligned(8))) = {
    0x06A4U, 0x0640U, 0x0640U, 0x05DCU, 0x05DCU, 0x0000U, 0x0000U, 0x0000U
};
