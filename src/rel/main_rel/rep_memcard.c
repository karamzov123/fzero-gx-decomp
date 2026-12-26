/* Replays on the memory card, and subtitles. */
#include "game/image_id.h"
#include "game/interview_script.h"
#include "rel/main_rel/spline_api.h"
#include "dol/render.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/ranking_d_api.h"
#include "types.h"
#include "font.h"
#include "game/rep_memcard_tables.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "rel/main_rel/task_manager.h"
#include "game/memcard_menu.h"

/* message text state, 0x130 bytes (0x12C in Japan) */
typedef struct {
    u32 frame;
    u32 wait;
    u32 flags;
    InterviewScript *script;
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

#include "game/mode.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/driver_api.h"

extern s32 atoi(u8 *text);
#if VERSION == VERSION_PAL
#endif
extern f64 atof(u8 *text);
#ifdef __MWERKS__
#else
#endif

void RepMemcardEvent(void *context);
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
void (*rep_memcard_state_funcs[5])(void) = {
    rep_memcard_state_init, rep_memcard_state_wait, rep_memcard_state_action_init, rep_memcard_state_action, rep_memcard_state_finish
};
/* States, named by rep_memcard_state_names. */
enum {
    REP_MEMCARD_INIT,
    REP_MEMCARD_WAIT,
    REP_MEMCARD_ACTION_INIT,
    REP_MEMCARD_ACTION,
    REP_MEMCARD_FINISH,
};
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
MemcardFileMenu rep_memcard_menu;
SubtitleState subtitle_state __attribute__((aligned(8)));

void rep_memcard_init(TaskManager *event_manager) {
    rep_memcard_event_manager = event_manager;
    rep_memcard_event_id = -1;
    event_set_manager(event_manager);
    rep_memcard_event_id = event_set("RepMemcardEvent", RepMemcardEvent, 0, 18);
    rep_memcard_prev_state = -1;
    rep_memcard_state = -1;
    rep_memcard_next_state = -1;
    rep_memcard_canceled = 0;
    rep_memcard_buffer = 0;
    rep_memcard_data = 0;
    rep_memcard_data_size = 0;
    memcard_init_file_lists();
}

void RepMemcardEvent(void *context) {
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
    MemcardFileMenu *replay;

    memcard_init_file_lists();
    memcard_init_file_menu(&rep_memcard_menu);
    replay = &rep_memcard_menu;
    mode = mode_current;
    replay->flags = MEMCARD_LIST_REPLAYS;
    if (mode == MD_REPLAY) {
        replay->options = (MEMCARD_ACTION_LOAD | MEMCARD_ACTION_DELETE);
    } else {
        replay->options = (MEMCARD_ACTION_SAVE | MEMCARD_ACTION_DELETE);
    }
    if (mode != MD_GAME) {
        bitmap_create_heap(IMAGE_GROUP_ADVAC);
        bitmap_cache_open(IMAGE_GROUP_ADVAC, 0);
    }
    rep_memcard_next_state = REP_MEMCARD_WAIT;
}

void rep_memcard_state_wait(void) {
    s8 result;

    result = memcard_update_file_menu(&rep_memcard_menu);
    if (result == 0) {
        rep_memcard_next_state = REP_MEMCARD_ACTION_INIT;
    } else if (result == 1) {
        rep_memcard_next_state = REP_MEMCARD_FINISH;
        rep_memcard_canceled = 1;
        bitmap_cache_close(IMAGE_GROUP_ADVAC);
        bitmap_destroy_heap(IMAGE_GROUP_ADVAC);
    } else {
        memcard_draw_file_menu(&rep_memcard_menu);
    }
}

// Give the replay to the menu, start the chosen action, next state = action.
void rep_memcard_state_action_init(void) {
    rep_memcard_menu.buffer = rep_memcard_data;
    rep_memcard_menu.size = rep_memcard_data_size;
    rep_memcard_menu.file_type = MEMCARD_FILE_REPLAY;
    memcard_start_file_action(&rep_memcard_menu);
    rep_memcard_next_state = REP_MEMCARD_ACTION;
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
        rep_memcard_next_state = REP_MEMCARD_FINISH;
    } else if (action == 2) {
        if (rep_memcard_data != 0) {
            alloc_free_to_heap(__OSCurrHeap, rep_memcard_data, "rep_memcard.c", 0xda);
        }
        if ((s32)rep_memcard_menu.size != 0) {
            buf = alloc_zeroed_from_heap(__OSCurrHeap, rep_memcard_menu.size, "rep_memcard.c", 0xdf);
            mem_util_copy(buf, rep_memcard_menu.buffer, rep_memcard_menu.size);
            memcard_free_file_lists();
            if (rep_memcard_menu.buffer != 0) {
                alloc_free_to_heap(__OSCurrHeap, rep_memcard_menu.buffer, "rep_memcard.c", 0xe9);
                rep_memcard_menu.buffer = 0;
            }
            rep_memcard_data = alloc_zeroed_from_heap(__OSCurrHeap, rep_memcard_menu.size, "rep_memcard.c", 0xee);
            rep_memcard_data_size = rep_memcard_menu.size;
            rep_memcard_menu.size = 0;
            mem_util_copy(rep_memcard_data, buf, rep_memcard_data_size);
            alloc_free_to_heap(__OSCurrHeap, buf, "rep_memcard.c", 0xf9);
        }
        rep_memcard_next_state = REP_MEMCARD_FINISH;
        memcard_free_file_menu(&rep_memcard_menu);
    } else if (action == 8) {
        memcard_finish_file_action(&rep_memcard_menu);
        rep_memcard_next_state = REP_MEMCARD_WAIT;
    }
}

void rep_memcard_state_finish(void) {
    if (rep_memcard_menu.action != MEMCARD_ACTION_LOAD && rep_memcard_data != 0) {
        alloc_free_to_heap(__OSCurrHeap, rep_memcard_data, "rep_memcard.c", 0x10D);
        rep_memcard_data = 0;
        rep_memcard_data_size = 0;
    }
    memcard_free_file_lists();
    bitmap_cache_close(IMAGE_GROUP_ADVAC);
    bitmap_destroy_heap(IMAGE_GROUP_ADVAC);
    rep_memcard_prev_state = -1;
    rep_memcard_state = -1;
    rep_memcard_next_state = -1;
}

s32 rep_memcard_is_busy(void) {
    if (rep_memcard_state == REP_MEMCARD_FINISH) {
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

void subtitle_start(InterviewScript *src) {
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
    SubtitleState *subtitle;
    f32 value;
    f32 ratio;

    subtitle = &subtitle_state;
    if ((subtitle->flags & 1) == 0) {
        subtitle->frame++;
        if ((s32)subtitle->wait != 0) {
            subtitle->wait--;
        }
    }
    if ((s32)subtitle->wait <= 0) {
        if (((s32)subtitle->frame % (s32)subtitle->char_interval) == 0) {
            subtitle_type_next();
        }
    }
    font_set_pos((s32)subtitle->x, (s32)subtitle->y);
    font_set_scale(subtitle->scale, subtitle->scale);
    font_enable_shadow();
    value = font_get_height((const char *)subtitle->text);
    ratio = value / (font_get_line_count((const char *)subtitle->text));
#if VERSION != VERSION_JPN
    font_set_spacing(0.0f, ratio * subtitle->line_spacing);
    if (game_progress_is_subtitles_on() != 0) {
        font_printf_furigana_markup((const char *)subtitle->text);
    }
#else
    font_set_spacing(0.0f, 0.5f * ratio);
    font_printf_furigana_markup((const char *)subtitle->text);
#endif
    font_disable_shadow();
}

/* REVIEW NOTE: the two helpers are inferred. Retail has the code of subtitle_type_char in subtitle_type_next twice, with the
 * same statements in the same order (F-Zero AX too: main.dol 8017b360 and 8017b44c; nothing is copied from it). In the loop
 * it loads the cursor again for the character although the loop test has just loaded it, so the character is read
 * from the object by name, as this file's other accessors do, and the rest through the pointer. */
static inline u8 subtitle_get_char(void) {
    return *subtitle_state.cursor;
}

/* add the current character to the text and move past it; a character with the top bit set is two bytes long */
static inline void subtitle_type_char(SubtitleState *state) {
    u8 ch = subtitle_get_char();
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
    u8 ch = subtitle_get_char();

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
            subtitle_type_char(state);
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
        subtitle_type_char(state);
        break;
    }
    state->write_pos = state->typed_len + state->row * 30;
}

u8 *subtitle_read_command(u8 *text) {
    SubtitleState *subtitle = &subtitle_state;

    switch (*text) {
    case 'l': {
        u8 *dest;
        subtitle->write_pos = 0;
        dest = subtitle->text;
        subtitle->typed_len = 0;
        text++;
        subtitle->row = 0;
        memset(dest, 0, 0xFA);
        *dest = 0;
        break;
    }
    case 'w': {
        f32 value;
        text++;
        value = atof(text);
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
#if VERSION == VERSION_PAL
        subtitle->wait = (s16)tv_scale_frame_count((60.0f * value));
#else
        subtitle->wait = (s16)(60.0f * value);
#endif
        break;
    }
    case 't': {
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
        value -= subtitle->frame;
        if (value >= 0) {
            subtitle->wait = value;
        } else {
            subtitle->wait = 0;
        }
        break;
    }
    case 'p': {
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
    case 's': {
        f32 value;
        text++;
        value = atof(text);
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
        subtitle->scale = value;
        break;
    }
    default:
        text++;
        break;
    }
    return text;
}

const u8 sel_ax_course_lap_counts[6][6] __attribute__((aligned(8))) = {
    0x08U, 0x0AU, 0x0FU, 0x14U, 0x1EU, 0x28U, 0x06U, 0x08U, 0x0AU, 0x0FU, 0x14U, 0x1EU, 0x04U, 0x06U, 0x08U, 0x0AU,
    0x0FU, 0x14U, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU, 0x03U, 0x05U,
    0x07U, 0x09U, 0x0AU, 0x0FU
};

const RepMemcardWindowSpec sel_ax_course_window_specs[6] __attribute__((aligned(4))) = {
    {{{70, {75, 125, 175, 275, 375}, 22, 0, 0, 0, 2}, {70, {75, 125, 175, 275, 375}, 21, 0, 0, 0, 2},
            {70, {75, 125, 175, 275, 375}, 20, 0, 0, 0, 2}, {70, {75, 125, 175, 275, 375}, 19, 0, 0, 0, 2},
            {70, {75, 125, 175, 275, 375}, 18, 0, 0, 0, 2}}},
    {{{70, {85, 100, 150, 200, 300}, 25, 0, 0, 0, 2}, {70, {85, 100, 150, 200, 300}, 24, 0, 0, 0, 2},
            {70, {85, 100, 150, 200, 300}, 23, 0, 0, 0, 2}, {70, {85, 100, 150, 200, 300}, 22, 0, 0, 0, 2},
            {70, {85, 100, 150, 200, 300}, 20, 0, 0, 0, 2}}},
    {{{60, {70, 90, 100, 120, 150}, 44, 0, 0, 0, 2}, {60, {70, 90, 100, 120, 150}, 42, 0, 0, 0, 2},
            {60, {70, 90, 100, 120, 150}, 40, 0, 0, 0, 2}, {60, {70, 90, 100, 120, 150}, 38, 0, 0, 0, 2},
            {60, {70, 90, 100, 120, 150}, 36, 0, 0, 0, 2}}},
    {{{60, {85, 110, 135, 150, 215}, 30, 21, 0, 0, 3}, {60, {85, 110, 135, 150, 215}, 29, 20, 0, 0, 3},
            {60, {85, 110, 135, 150, 215}, 28, 19, 0, 0, 3}, {60, {85, 110, 135, 150, 215}, 27, 18, 0, 0, 3},
            {60, {85, 110, 135, 150, 215}, 26, 17, 0, 0, 3}}},
    {{{60, {120, 165, 210, 235, 350}, 28, 30, 25, 0, 4}, {60, {120, 165, 210, 235, 350}, 27, 29, 24, 0, 4},
            {60, {120, 165, 210, 235, 350}, 26, 28, 23, 0, 4}, {60, {120, 165, 210, 235, 350}, 25, 27, 22, 0, 4},
            {60, {120, 165, 210, 235, 350}, 24, 26, 21, 0, 4}}},
    {{{60, {131, 191, 251, 281, 431}, 34, 34, 28, 0, 5}, {60, {131, 191, 251, 281, 431}, 33, 33, 27, 0, 5},
            {60, {131, 191, 251, 281, 431}, 32, 32, 26, 0, 5}, {60, {131, 191, 251, 281, 431}, 31, 31, 25, 0, 5},
            {60, {131, 191, 251, 281, 431}, 30, 30, 24, 0, 5}}},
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
