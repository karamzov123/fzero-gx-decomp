/* Memory card requests of the garage: save, load and list. */
#include "dolphin/os.h"
#include "game/card_file.h"
#include "types.h"
#include "game/memcard_request.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "dolphin/os/OSTime.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/memcard_api.h"

#include "game/main_rel/custom_memcard_types.h"

void CustomMemcardMain(void *context);
void CustomMemcardDisp(void *context);
void custom_memcard_game_init(void);
void custom_memcard_game_process(void);
void custom_memcard_save_init(void);
void custom_memcard_save_process(void);
void custom_memcard_load_init(void);
void custom_memcard_load_process(void);
void custom_memcard_list_load_init(void);
void custom_memcard_list_load_process(void);

/* States, named by custom_memcard_state_names. */
enum {
    CUSTOM_MEMCARD_GAME_INIT,
    CUSTOM_MEMCARD_GAME_PROCESS,
    CUSTOM_MEMCARD_SAVE_INIT,
    CUSTOM_MEMCARD_SAVE_PROCESS,
    CUSTOM_MEMCARD_LOAD_INIT,
    CUSTOM_MEMCARD_LOAD_PROCESS,
    CUSTOM_MEMCARD_LIST_LOAD_INIT,
    CUSTOM_MEMCARD_LIST_LOAD_PROCESS,
};
void (*custom_memcard_state_funcs[8])(void) __attribute__((aligned(8))) = {
    custom_memcard_game_init,
    custom_memcard_game_process,
    custom_memcard_save_init,
    custom_memcard_save_process,
    custom_memcard_load_init,
    custom_memcard_load_process,
    custom_memcard_list_load_init,
    custom_memcard_list_load_process,
};

const char *custom_memcard_state_names[8] = {
    "CUSTOM_MEMCARD_GAME_INIT",
    "CUSTOM_MEMCARD_GAME_PROCESS",
    "CUSTOM_MEMCARD_SAVE_INIT",
    "CUSTOM_MEMCARD_SAVE_PROCESS",
    "CUSTOM_MEMCARD_LOAD_INIT",
    "CUSTOM_MEMCARD_LOAD_PROCESS",
    "CUSTOM_MEMCARD_LIST_LOAD_INIT",
    "CUSTOM_MEMCARD_LIST_LOAD_PROCESS",
};

s32 custom_memcard_state __attribute__((aligned(32)));
s32 custom_memcard_next_state;
s32 custom_memcard_slot;
void *custom_memcard_save_data;
void *custom_memcard_load_data;
void **custom_memcard_list_data;
void *custom_memcard_work_buffer;
TaskManager *custom_memcard_main_event_manager;
TaskManager *custom_memcard_disp_event_manager;
u32 custom_memcard_main_event_id;
u32 custom_memcard_disp_event_id;
u32 custom_memcard_last_slot;
u8 s_cm_flag_30;
char custom_memcard_comment[0x10C];
McFile custom_memcard_entries[128];
u8 custom_memcard_garage_loading;
CustomMemcardAsync custom_memcard_garage_buffer;

void custom_memcard_init(TaskManager *main_manager, TaskManager *disp_manager) {
    custom_memcard_state = -1;
    custom_memcard_next_state = -1;
    custom_memcard_slot = -1;
    custom_memcard_save_data = 0;
    custom_memcard_load_data = 0;
    custom_memcard_list_data = 0;
    custom_memcard_work_buffer = 0;
    custom_memcard_main_event_manager = main_manager;
    custom_memcard_disp_event_manager = disp_manager;
    event_set_manager(main_manager);
    custom_memcard_main_event_id = event_set("CustomMemcardMain", CustomMemcardMain, 0, 8);
    event_set_manager(disp_manager);
    custom_memcard_disp_event_id = event_set("CustomMemcardDisp", CustomMemcardDisp, 0, 8);
}

void CustomMemcardMain(void *context) {
    if (custom_memcard_next_state >= 0) {
        s32 state = custom_memcard_next_state;
        custom_memcard_next_state = -1;
        custom_memcard_state = state;
    }
    {
        s32 state = custom_memcard_state;
        if (state >= 0) {
            custom_memcard_state_funcs[state]();
        }
    }
}

void CustomMemcardDisp(void *context) {
}

void custom_memcard_exit(void) {
    event_set_manager(custom_memcard_main_event_manager);
    event_remove(custom_memcard_main_event_id);
    event_set_manager(custom_memcard_disp_event_manager);
    event_remove(custom_memcard_disp_event_id);
}

void custom_memcard_request_save(void *data, s32 slot) {
    s32 previous;

    if (data == 0) {
        return;
    }

    previous = custom_memcard_state;
    custom_memcard_save_data = data;
    custom_memcard_slot = slot;
    custom_memcard_last_slot = slot;

    if (previous == -1) {
        custom_memcard_next_state = CUSTOM_MEMCARD_SAVE_INIT;
    }
}

void custom_memcard_request_load(void *data, s32 slot) {
    s32 state;
    if (data == 0) {
        return;
    }
    state = custom_memcard_state;
    custom_memcard_load_data = data;
    custom_memcard_slot = slot;
    custom_memcard_last_slot = slot;
    if (state != -1) {
        return;
    }
    custom_memcard_next_state = CUSTOM_MEMCARD_LOAD_INIT;
}

void custom_memcard_request_game_save(void) {
    s32 status = custom_memcard_state;
    if (status != -1) {
        return;
    }
    custom_memcard_next_state = CUSTOM_MEMCARD_GAME_INIT;
    custom_memcard_slot = 0;
    custom_memcard_last_slot = 0;
}

s32 custom_memcard_is_busy(void) {
    return custom_memcard_state != -1;
}

void custom_memcard_game_init(void) {
    if (custom_memcard_slot == -1) {
        custom_memcard_state = -1;
    } else {
        memcard_init_game_save();
        custom_memcard_next_state = CUSTOM_MEMCARD_GAME_PROCESS;
        s_cm_flag_30 = 0;
    }
}

void custom_memcard_game_process(void) {
    if (memcard_update_game_save() == 0 && memcard_get_busy_slots() == 0) {
        custom_memcard_state = -1;
    }
}

void custom_memcard_save_init(void) {
    OSCalendarTime cal;
    MemcardRequest request;
    void *buf;

    if (custom_memcard_save_data == 0) {
        custom_memcard_state = -1;
        custom_memcard_slot = -1;
        custom_memcard_save_data = 0;
        OSPanic("custom_memcard.c", 0xF5, "ERROR: save_data_pointer is NULL\n");
    } else if (custom_memcard_slot == -1) {
        custom_memcard_state = -1;
    } else {
        buf = alloc_zeroed_from_heap(__OSCurrHeap, 0x20700, "custom_memcard.c", 0xFF);
        custom_memcard_work_buffer = buf;
        mem_util_copy(buf, custom_memcard_save_data, 0x20700);
        OSTicksToCalendarTime(OSGetTime(), &cal);
        mem_util_set(&request, 0, sizeof(request));
        request.flags = 0;
        request.file_type = MEMCARD_FILE_GARAGE;
        request.buffer = custom_memcard_work_buffer;
        request.comment = custom_memcard_comment;
        sprintf(custom_memcard_comment, "%02d/%02d/%02d %02d:%02d", cal.year % 100, cal.mon + 1, cal.mday, cal.hour, cal.min);
        memcard_start_request(CARD_MODE_SAVE, custom_memcard_slot, &request);
        custom_memcard_next_state = CUSTOM_MEMCARD_SAVE_PROCESS;
    }
}

void custom_memcard_save_process(void) {
    void *buffer;

    if (memcard_get_busy_slots() == 0) {
        if (memcard_has_succeeded() == 0) {
            OSReport("result_code: %d\n", memcard_get_result());
        }

        buffer = custom_memcard_work_buffer;
        custom_memcard_state = -1;
        custom_memcard_slot = -1;
        custom_memcard_save_data = 0;
        if (buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, buffer, "custom_memcard.c", 0x136);
            custom_memcard_work_buffer = 0;
        }
    }
}

void custom_memcard_load_init(void) {
    OSCalendarTime cal;
    MemcardRequest request;
    u8 *buf;

    if (custom_memcard_load_data == 0) {
        OSPanic("custom_memcard.c", 0x147, "ERROR: load_data_pointer is NULL\n");
        custom_memcard_state = -1;
        custom_memcard_slot = -1;
        custom_memcard_load_data = 0;
    } else if (custom_memcard_slot == -1) {
        custom_memcard_state = -1;
    } else {
        buf = alloc_zeroed_from_heap(__OSCurrHeap, 0x20700, "custom_memcard.c", 0x154);
        custom_memcard_work_buffer = buf;
        mem_util_set(buf, 0, 0x20700);
        OSTicksToCalendarTime(OSGetTime(), &cal);
        mem_util_set(&request, 0, sizeof(request));
        request.flags = CARD_OVERWRITE | CARD_MAY_BE_MISSING;
        request.file_type = MEMCARD_FILE_GARAGE;
        request.buffer = custom_memcard_work_buffer;
        request.comment = 0;
        memcard_start_request(CARD_MODE_LOAD, custom_memcard_slot, &request);
        custom_memcard_next_state = CUSTOM_MEMCARD_LOAD_PROCESS;
    }
}

void custom_memcard_load_process(void) {
    void *buffer;

    if (memcard_get_busy_slots() == 0) {
        if (memcard_has_succeeded() == 0) {
            OSReport("result_code: %d\n", memcard_get_result());
        }

        mem_util_copy(custom_memcard_load_data, custom_memcard_work_buffer, 0x20700);

        buffer = custom_memcard_work_buffer;
        custom_memcard_state = -1;
        custom_memcard_slot = -1;
        custom_memcard_load_data = 0;

        if (buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, buffer, "custom_memcard.c", 0x188);
            custom_memcard_work_buffer = 0;
        }
    }
}

void custom_memcard_list_load_init(void) {
    MemcardRequest request;

    if (custom_memcard_list_data == 0) {
        OSPanic("custom_memcard.c", 0x197, "ERROR: list_data_pointer is NULL\n");
        custom_memcard_state = -1;
        custom_memcard_slot = -1;
    } else if (custom_memcard_slot == -1) {
        custom_memcard_state = -1;
    } else {
        mem_util_set(custom_memcard_entries, 0, sizeof(custom_memcard_entries));
        mem_util_set(&request, 0, sizeof(request));
        request.file_type = MEMCARD_FILE_GARAGE;
        request.buffer = custom_memcard_entries;
        memcard_start_request(CARD_MODE_LIST_AND_LOAD, custom_memcard_slot, &request);
        custom_memcard_next_state = CUSTOM_MEMCARD_LIST_LOAD_PROCESS;
    }
}

void custom_memcard_list_load_process(void) {
    u32 i;
    McFile *card;
    McFile *entry;
    s32 result;

    if (memcard_get_busy_slots() == 0) {
        if (memcard_has_succeeded() == 0) {
            result = memcard_get_result();
            OSReport("result_code: %d\n", result);
            card = custom_memcard_entries;
            for (i = 0; i < 128; i++, card++) {
                if (card->size != 0) {
                    alloc_free_to_heap(__OSCurrHeap, card->info, "custom_memcard.c", 0x1c9);
                }
            }
            custom_memcard_state = -1;
        } else {
            entry = custom_memcard_entries;
            for (i = 0; i < 128; i++, entry++) {
                if (entry->size != 0) {
                    custom_memcard_list_data[i] = entry->info;
                } else {
                    custom_memcard_list_data[i] = 0;
                }
            }
            custom_memcard_state = -1;
            custom_memcard_slot = -1;
        }
    }
}

int custom_memcard_get_last_slot(void) {
    return custom_memcard_last_slot;
}

/* Set while the garage file is being loaded.
 * REVIEW NOTE: inferred helper. Both writes of the flag go through it, it is inlined at both, and its stripped copy
 * (strip_allow.txt) gives the flag its .bss place before the buffer that custom_memcard_start_garage_load touches first. */
static void custom_memcard_set_garage_loading(u8 loading) {
    custom_memcard_garage_loading = loading;
}

void custom_memcard_start_garage_load(void) {
    MemcardRequest request;

    custom_memcard_garage_buffer.buffer = alloc_zeroed_from_heap(__OSCurrHeap, 0x20700, "custom_memcard.c", 0x1f3);

    mem_util_set(&request, 0, sizeof(request));
    request.flags = CARD_OVERWRITE;
    request.flags |= CARD_OVERWRITE_KEPT;
    request.flags |= CARD_QUIET;
    request.file_type = MEMCARD_FILE_GARAGE;
    request.buffer = custom_memcard_garage_buffer.buffer;
    request.comment = 0;

    if (memcard_is_card_inserted(0) != 0) {
        memcard_start_request(CARD_MODE_LOAD, CARD_SLOT_A, &request);
    } else if (memcard_is_card_inserted(1) != 0) {
        memcard_start_request(CARD_MODE_LOAD, CARD_SLOT_B, &request);
    } else {
        memcard_start_request(CARD_MODE_LOAD, CARD_SLOT_A, &request);
    }

    custom_memcard_set_garage_loading(1);
}

s32 custom_memcard_is_garage_loading(void) {
    return custom_memcard_garage_loading != 0;
}

s32 custom_memcard_update_garage_load(void) {
    s32 error;

    if (custom_memcard_garage_loading == 0) {
        return 0;
    }

    if (memcard_get_busy_slots() != 0) {
        return 1;
    }

    if (memcard_has_succeeded() == 0) {
        error = memcard_get_result();
        OSReport("result_code: %d\n", error);
    }

    if (custom_memcard_garage_buffer.buffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, custom_memcard_garage_buffer.buffer, "custom_memcard.c", 0x22b);
        custom_memcard_garage_buffer.buffer = 0;
    }

    custom_memcard_set_garage_loading(0);
    return 1;
}
