#include "types.h"
#include "dolphin/os/OSArena.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "dolphin/os/OSAlloc.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/alloc.h"
#define LiveCamera _cam_LiveCamera
#define live_camera _cam_live_camera
#include "rel/main_rel/camera.h"
#include "rel/main_rel/task_manager.h"
#undef LiveCamera
#undef live_camera

extern void OSFreeToHeapFileLine(int heap, void *ptr, const char *file, int line);
u32 alloc_pause_wait_frames[2];
extern void *av_copy_memset_lc(void *dst, u32 value, u32 size);
s32 game_is_replay_enabled(void);
void game_get_race_state(RaceState *);
extern void screen_fade_set_alpha(f32);
extern void fade_stop(void);
extern f32 fade_calc_alpha(FadeWork *);
extern void fade_set_transparent(void);
extern void fade_ctrl(FadeWork *);
extern void fade_ctrl_free_func(FadeWork *, u32);
extern void event_set_free_func(s32, void (*)(FadeWork *, u32));
extern void screen_fade_set_color(GXColor color);
extern void event_finish_current(void);


extern long OSGetHeapSize(int heap);
extern void *OSAllocFromHeapFileLine(int heap, s32 size, const char *file, int line);
extern void bitmap_free_and_reset_sprites(int index);
extern u32 objput_get_mtx_buffer_count(void);
extern void av_disp_clear_mtx_buffers(void);
extern void **av_disp_alloc_mtx_buffers(u32 count, s32 useArena);
extern uintptr_t av_system_extra_mem_top;
extern uintptr_t av_system_extra_mem_bottom;

typedef struct {
    int heap;
    u32 frames;
    void *ptr;
} DelayFreeEntry;

u32 alloc_pad_0 = 0;
u32 alloc_pad_1 = 0;
u32 alloc_prev_heap = -1;
char alloc_str_size_is_0[] = "Alloc: warning : allocate size is 0.\n";
char alloc_str_cannot_free[] = "Cannot free memory.";
char alloc_str_not_enough_delay_elem[] = "Not enought [free delay elem].";
static char alloc_str_alloc_c[] = "alloc.c";

s32 alloc_main_heap;
int alloc_system_heap;
uintptr_t alloc_arena_lo;
DelayFreeEntry alloc_delayed_frees[33];

s32 alloc_switch_to_main_heap(void) {
    return alloc_prev_heap = OSSetCurrentHeap(alloc_main_heap);
}

void alloc_switch_to_system_heap(void) {
    alloc_prev_heap = OSSetCurrentHeap(alloc_system_heap);
}

void alloc_restore_heap(void) {
    OSSetCurrentHeap(alloc_prev_heap);
    alloc_prev_heap = -1;
}

int alloc_get_system_heap(void) {
    return alloc_system_heap;
}

void alloc_init(void) {
    void *hi = OSGetArenaHi();
    void *lo = OSGetArenaLo();
    alloc_arena_lo = (uintptr_t)OSInitAlloc(lo, hi, 8);
    alloc_system_heap = OSCreateHeap((void *)alloc_arena_lo, (void *)(alloc_arena_lo + 0xE0000 - 2848));
    alloc_main_heap = -1;
}

s32 alloc_recreate_main_heap(void) {
    void *hi = OSGetArenaHi();
    int heap;
    OSGetArenaLo();
    bitmap_free_and_reset_sprites(188);
    for (heap = alloc_system_heap + 1; heap < 8; heap++) {
        if ((u32)OSGetHeapSize(heap) != 0xFFFFFFFF) {
            OSDestroyHeap(heap);
        }
    }
    alloc_main_heap = OSCreateHeap((void *)(alloc_arena_lo + 0xE0000 - 2848), hi);
    OSSetCurrentHeap(alloc_main_heap);
    av_disp_clear_mtx_buffers();
    av_disp_alloc_mtx_buffers(objput_get_mtx_buffer_count(), 0);
    return alloc_main_heap;
}

/* The callers' prototypes (rel/main_rel/heap.h) give the size as u32, the type OSAllocFromHeap takes, and their
   argument code needs it; this file does not include that header and defines it signed, which its `size == 0`
   test needs (cmpwi, not cmplwi). */
void *alloc_from_heap(int heap, s32 size, const char *file, int line) {
    void *allocation;

    if (size == 0) {
        OSReport(alloc_str_size_is_0);
        return NULL;
    }
    allocation = OSAllocFromHeapFileLine(heap, size, file, line);
    if (allocation == NULL) {
        OSCheckHeap(heap);
        return NULL;
    }
    return allocation;
}



void *alloc_zeroed_from_heap(int heap, s32 size, const char *file, int line) {
    void *allocation = alloc_from_heap(heap, size, file, line);
    av_copy_memset_lc(allocation, 0, size);
    return allocation;
}


void alloc_free_to_heap(int heap, void *allocation, const char *file, int line) {
    if (allocation == NULL) {
        OSPanic(file, line, alloc_str_cannot_free);
    }
    OSFreeToHeapFileLine(heap, allocation, file, line);
}



void alloc_free_delayed(int heap, void *allocation, u32 frames, const char *file, int line) {
    s32 remaining;
    DelayFreeEntry *entry;

    if (allocation == NULL) {
        OSPanic(file, line, alloc_str_cannot_free);
    }
    if (frames == 0) {
        if (allocation == NULL) {
            OSPanic(file, line, alloc_str_cannot_free);
        }
        OSFreeToHeapFileLine(heap, allocation, file, line);
    }

    entry = (((DelayFreeEntry *)&alloc_delayed_frees));
    remaining = 0x20;
    while (remaining > 0) {
        if (entry->ptr == NULL) {
            break;
        }
        remaining--;
        entry++;
    }
    if (remaining == 0) {
        OSPanic(file, line, alloc_str_not_enough_delay_elem);
    }
    entry->heap = heap;
    entry->frames = frames;
    entry->ptr = allocation;
}


void *alloc_from_extra_mem_top(uintptr_t size, u32 align) {
    uintptr_t start;
    start = (align * ((av_system_extra_mem_top - size) / align));
    if ((align * ((av_system_extra_mem_top - size) / align)) < av_system_extra_mem_bottom) {
    start = 0;
    return (void *)start;
    }
    av_system_extra_mem_top = start;
    return (void *)start;
}




void *alloc_from_extra_mem_bottom(u32 size, u32 align) {
    intptr_t start = av_system_extra_mem_bottom;
    uintptr_t end;

    start = align * ((start - 1) / align + 1);
    end = start + size;
    if (end > av_system_extra_mem_top) {
        return 0;
    }
    av_system_extra_mem_bottom = end;
    return (void *)start;
}

u32 debug_save_word;
u32 pause_flags;

void alloc_update_delayed_frees(void) {
    int heap;
    void *ptr;
    s32 remaining;
    DelayFreeEntry *entry;

    entry = alloc_delayed_frees;
    remaining = 0x20;
    while (remaining > 0) {
        if (entry->ptr != NULL) {
            entry->frames--;
            if (entry->frames == 0) {
                ptr = entry->ptr;
                heap = entry->heap;
                if (ptr == NULL) {
                    OSPanic(alloc_str_alloc_c, 0x15b, alloc_str_cannot_free);
                }
                OSFreeToHeapFileLine(heap, ptr, alloc_str_alloc_c, 0x15b);
                entry->ptr = NULL;
            }
        }
        remaining--;
        entry++;
    }
}

void fade_set_color(GXColor value) {
    fade_color = value;
}

void fade_begin(s32 fade_in, u8 duration, TaskManager *value) {
    FadeWork *data = &fade_work;
    TaskManager *prev_manager;

    if (data->event_id != -1) {
        fade_stop();
        fade_work.start_alpha = (65535.0f * fade_calc_alpha(&fade_work));
    } else if (fade_in != 0) {
        data->start_alpha = -1;
    } else {
        data->start_alpha = 0;
    }
    fade_work.flags = 0;
    if (duration == 0) {
        if (fade_in != 0) fade_set_transparent();
        else screen_fade_set_alpha(1.0f);
        return;
    }
    if (fade_in != 0) {
        fade_work.flags |= 2;
        if (fade_work.start_alpha < 0x100) {
            fade_set_transparent();
            fade_work.start_alpha = 0;
            return;
        }
    } else {
        fade_work.flags |= 4;
        if (fade_work.start_alpha > 0xff00) {
            screen_fade_set_alpha(1.0f);
            fade_work.start_alpha = -1;
            return;
        }
    }
    fade_work.flags |= 1;
    fade_work.timer = 0;
    fade_work.step = 1;
    fade_work.duration = duration;
    fade_work.event_manager = value;
    prev_manager = event_set_manager(value);
    data->event_id = event_set((const char *)fade_str_fade_ctrl, (TaskCallback)fade_ctrl, &fade_work, 0);
    event_set_free_func(data->event_id, fade_ctrl_free_func);
    event_set_manager(prev_manager);
}

void fade_stop(void) {
    if (fade_work.flags & 1) {
        TaskManager *value = event_set_manager(fade_work.event_manager);
        event_remove(fade_work.event_id);
        event_set_manager(value);
    }
}

int fade_is_active(void) {
    u8 value = fade_work.flags;
    return value & 1;
}

f32 fade_get_progress(void) {
    f32 ratio;

    if ((fade_work.flags & 1) == 0) {
        return (-1.0f);
    }

    ratio = (f32)fade_work.timer / fade_work.duration;
    if (ratio < (0.0f)) {
        return (0.0f);
    }
    if (ratio > (1.0f)) {
        return (1.0f);
    }
    return ratio;
}

u32 fade_is_fade_in(void) {
    return (fade_work.flags >> 1) & 1;
}

void fade_clear_active(void) {
    fade_work.flags &= 0xfe;
}

void fade_set_transparent(void) {
    screen_fade_set_alpha(0.0f);
    fade_work.color = fade_color;
}

f32 fade_calc_alpha(FadeWork *obj) {
    f32 start_ratio;
    u8 value;
    f32 alpha;
    f32 alpha_span;

    start_ratio = obj->start_alpha / 65535.0f;
    value = 0x0f;
    if (obj->duration != 0x3c) {
        value = obj->duration;
    }
    if (obj->timer > value) {
        alpha = 1.0f;
    } else {
        alpha = ((f32)obj->timer) / value;
    }

    if (obj->flags & 2) {
        alpha = start_ratio * (1.0f - alpha);
    } else {
        alpha_span = 1.0f - start_ratio;
        alpha_span = alpha_span * alpha;
        alpha = start_ratio + alpha_span;
    }
    return alpha;
}

void fade_ctrl_free_func(FadeWork *obj, u32 reason) {
    if (reason == 1) {
        obj->flags &= 0xFE;
        if (obj->flags & 2) {
            fade_set_transparent();
        } else {
            screen_fade_set_alpha(1.0f);
        }
        obj->event_id = -1;
    }
}

void fade_ctrl(FadeWork *obj) {
    f32 base;
    u8 max;
    u8 elapsed;
    f32 ratio;
    f32 value;
    GXColor fade_color;

    base = obj->start_alpha / 65535.0f;
    max = (obj->duration == 0x3c) ? 0xf : obj->duration;
    elapsed = obj->timer;
    if (elapsed > max) {
        ratio = 1.0f;
    } else {
        ratio = (f32)elapsed / max;
    }
    if (obj->flags & 2) {
        value = base * (1.0f - ratio);
    } else {
{
    f32 delta;
        delta = 1.0f - base;
        delta = delta * ratio;
        value = base + delta;
}
    }
    if (0.0f == value) {
        fade_set_transparent();
    } else {
        fade_color = obj->color;
        screen_fade_set_color(fade_color);
        screen_fade_set_alpha(value);
    }
    obj->timer = obj->timer + obj->step;
    if (obj->timer > obj->duration) {
        obj->flags &= 0xfe;
    }
    if ((obj->flags & 1) == 0) {
        obj->event_id = -1;
        obj->start_alpha = (65535.0f * value);
        event_finish_current();
    }
}

void debug_save_reset(void) {
    debug_save_word = 0;
}

void pause_update_flags(void) {
    RaceState race;
    u32 result;

    pause_flags &= ~0x20000000;
    pause_flags &= ~0x08000000;
    pause_flags &= 0x3fffffff;

    if (alloc_pause_wait_frames[0] != 0) {
        alloc_pause_wait_frames[0]--;
    }

    if (game_is_replay_enabled() != 0) {
        game_get_race_state(&race);
        result = race.flags;
        if ((result & 0x2) != 0) {
            replay_state.was_paused = 1;
        } else {
            replay_state.was_paused = 0;
        }
    }
}

// Copies the debug save word to the save buffer; returns 1 when it changed.
s32 debug_save_update_buffer(void) {
    debug_save_buffer = debug_save_word;
    if (memcmp(debug_save_last, &debug_save_buffer, 4) == 0) {
        return 0;
    }

    debug_save_last[0] = debug_save_buffer;
    return 1;
}

void debug_save_apply_loaded(void) {
    debug_save_word = debug_save_buffer;
    debug_save_last[0] = debug_save_buffer;
}

GXColor fade_color = { 0x00U, 0x00U, 0x00U, 0xFFU };
FadeWork fade_work = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x0000U, -1,
    { 0x00U, 0x00U, 0x00U, 0xFFU }, 0x00000000U
};
u8 fade_str_fade_ctrl[0xA] = "fade_ctrl";

typedef struct {
    u32 head[5];
    u8 *desc[32];
    u32 tail;
} DipSwitchDescTable;

extern DipSwitchDescTable dip_descriptions;


u8 *dip_names[32] __attribute__((aligned(4))) = {
    (u8 *)"DIP_DEBUG",
    (u8 *)"DIP_DISP",
    (u8 *)"DIP_PERF",
    (u8 *)"DIP_NO_PERF",
    (u8 *)"DIP_DISP_COLI",
    (u8 *)"DIP_DISP_LAP",
    (u8 *)"DIP_CARID_DISP",
    (u8 *)"DIP_EN_LINE",
    (u8 *)"DIP_LINE_DISP",
    (u8 *)"DIP_NO_RACE_SEQ",
    (u8 *)"DIP_NO_DEAD",
    (u8 *)"DIP_NO_DAMAGE",
    (u8 *)"DIP_AUTODRIVE",
    (u8 *)"DIP_NO_BG",
    (u8 *)"DIP_NO_SCREFC",
    (u8 *)"DIP_EFFECT_MAX",
    (u8 *)"DIP_CPU_MAX",
    (u8 *)"DIP_EMBLEM_USE",
    (u8 *)"DIP_NO_DISP_IMM",
    (u8 *)"DIP_NO_EFFECT",
    (u8 *)"DIP_FONT_OFF",
    (u8 *)"DIP_SPR_OFF",
    (u8 *)"DIP_CAR_LOD",
    (u8 *)"DIP_CAR_NODISP",
    (u8 *)"DIP_CAR_MAXSIZE",
    (u8 *)"DIP_MIPMAP_DISP",
    (u8 *)"DIP_MASK_MIPMAP",
    (u8 *)"DIP_PHYS_DEBUG",
    (u8 *)"DIP_PHYS_NODISP",
    (u8 *)"DIP_SEL_DEVELOP",
    (u8 *)"DIP_CAM_CTRL",
    (u8 *)"DIP_FOR_PUB"
};

DipSwitchDescTable dip_descriptions __attribute__((aligned(4))) = {
    {
    0x83708375U,
    0x97704449U,
    0x50816994U,
    0xC4977081U,
    0x6A000000U,
    },
    {
    (u8 *)"\203f\203o\203b\203O\202\360\227L\214\370\202\311\202\267\202\351\000\000\000",
    (u8 *)"\203f\203o\203b\203O\225\\\216\246\202\360\215s\202\244\000",
    (u8 *)"\203p\203t\203H\201[\203}\203\223\203X\203\202\203j\203^\217\355\202\311\225\\\216\246\000\000" "\000",
    (u8 *)"\203p\203t\203H\201[\203}\203\223\203X\203\202\203j\203^\224\361\225\\\216\246\000",
    (u8 *)"\203R\203\212\203W\203\207\203\223\202\360\225\\\216\246\202\267\202\351\000\000\000",
    (u8 *)"\217\207\210\312\202\306\203^\203C\203\200\225\\\216\246\000\000\000",
    (u8 *)"\216\324\224\324\215\206\225\\\216\246\000",
    (u8 *)"\223G\216\324\221\226\215s\203\211\203C\203\223\202\360\216\346\223\276\000\000\000",
    (u8 *)"\223G\216\324\221\226\215s\203\211\203C\203\223\202\360\225\\\216\246\000\000\000",
    (u8 *)"\203\214\201[\203X\202\314\203V\201[\203P\203\223\203X\202\360\215s\202\355\202\310\202\242\000" "\000\000",
    (u8 *)"\203\212\203^\203C\203A\202\265\202\310\202\242\000",
    (u8 *)"\216\324\221\314\202\315\203_\203\201\201[\203W\202\360\216\363\202\257\202\310\202\242\000\000" "\000",
    (u8 *)"1P\210\310\212O\202\314\216\324\202\360\216\251\223\256\221\200\217c\000\000\000",
    (u8 *)"\203o\203b\203N\203O\203\211\203E\203\223\203h\224\361\225\\\216\246\000",
    (u8 *)"\203X\203N\203\212\201[\203\223\203G\203t\203F\203N\203g\202n\202e\202e\000",
    (u8 *)"\203G\203t\203F\203N\203g\202l\202`\202w\000\000\000",
    (u8 *)"\202b\202o\202t \202l\202`\202w\000\000",
    (u8 *)"\217\355\202\311\203G\203\223\203u\203\214\203\200\202\314\225\211\211\327\202\360\202\251\202" "\257\202\351\000\000\000",
    (u8 *)"\224\274\202\306\202\244\226\276\202\314\202\335\225\\\216\246(Debug\202\314\202\335)",
    (u8 *)"\203G\203t\203F\203N\203g\202n\202e\202e\000\000\000",
    (u8 *)"ARAM\203t\203H\203\223\203g\224\361\225\\\216\246\000",
    (u8 *)"\203X\203v\203\211\203C\203g\224\361\225\\\216\246\000\000\000",
    (u8 *)"\202\255\202\351\202\334LOD\000\000",
    (u8 *)"\202\255\202\351\202\334\224\361\225\\\216\246\000\000\000",
    (u8 *)"\202\255\202\351\202\334\215\305\210\253\202\314\221g\215\207\202\271\202\305Load\000\000\000",
    (u8 *)"MIPMAP\202\360\225\\\216\246\000\000\000",
    (u8 *)"MIPMAP\215\305\217\343\210\312\202\360\203}\203X\203N\202\267\202\351\000\000\000",
    (u8 *)"\225\250\227\235\203f\203o\203b\203O\000\000\000",
    (u8 *)"\225\250\227\235\203I\203u\203W\203F\224\361\225\\\216\246\000",
    (u8 *)"\212J\224\255\222\206\202\314\203Z\203\214\203N\203^\202\311\215s\202\253\202\334\202\267\000",
    (u8 *)"CAM\203R\203\223\203g\203\215\201[\203\213 from 2P Pad",
    (u8 *)&dip_descriptions,
    },
    0x00000000U
};
