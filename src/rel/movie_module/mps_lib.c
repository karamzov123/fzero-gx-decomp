#include "types.h"

typedef void (*fn_12_6D5C_MovieCallback)(u32);

typedef struct fn_12_6D5C_MovieObject {
    fn_12_6D5C_MovieCallback callback0;
    union {
        u32 callback_arg0;
        fn_12_6D5C_MovieCallback callback1;
    };
    u32 callback_arg1;
    s32 state;
} fn_12_6D5C_MovieObject;

typedef void (*fn_12_6DE8_MovieCallback)(u32);

typedef struct MovieItem {
    s32 state;
    u8 pad_04[0xBC];
} MovieItem;

typedef struct fn_12_6DE8_MovieObject {
    fn_12_6DE8_MovieCallback callback0;
    union {
        u32 callback_arg0;
        fn_12_6DE8_MovieCallback callback1;
    };
    u32 callback_arg1;
    s32 count;
    MovieItem items[];
} fn_12_6DE8_MovieObject;
extern void UTY_MemsetD(u32 *dst, u32 value, u32 count);
extern void mps_dec_noop_6704(void);
extern void MPS_Noop6A88(void);




uintptr_t lbl_12_bss_4DB0 = 0;
const char *lbl_12_bss_4DB4 = 0;
u32 lbl_12_bss_4DB8[2];

/* --- rel/movie_module/mps_free_handle.c --- */
typedef struct fn_12_6A90_MovieModule_u1 {
    s32 state;
} fn_12_6A90_MovieModule_u1;

typedef struct fn_12_6A90_MovieError {
    void (*callback)(void *, s32);
    void *argument;
    s32 error;
} fn_12_6A90_MovieError;


static inline s32 fn_12_6A90_report_error(s32 unused, s32 error) {
    fn_12_6A90_MovieError *handler = (fn_12_6A90_MovieError *)lbl_12_bss_4DB8[0];
    handler->error = error;
    if (handler->callback != 0) {
        handler->callback(handler->argument, error);
    }
    return error;
}

s32 mps_free_handle(fn_12_6A90_MovieModule_u1 *module) {
    s32 invalid;
    lbl_12_bss_4DB0 = (uintptr_t)module;
    if (module == 0) {
        invalid = -1;
    } else if (module->state == 1) {
        invalid = -1;
    } else {
        invalid = 0;
    }
    if (invalid != 0) {
        return fn_12_6A90_report_error(0, 0xff020103);
    }
    module->state = 1;
    return 0;
}

/* --- rel/movie_module/mps_alloc_handle.c --- */
/* --- rel/movie_module/mps_alloc_handle.c --- */
typedef struct MovieEntry {
    s32 state;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    s32 unkbc;
} MovieEntry;

typedef struct MovieModule {
    u32 callback_words[3];
    s32 count;
    MovieEntry entries[];
} MovieModule;

static inline MovieEntry *fn_12_6B28_find(MovieModule *module) {
    MovieEntry *entry;
    s32 i;

    entry = module->entries;
    for (i = 0; i < module->count; i++) {
        if (entry->state == 1) {
            return entry;
        }
        entry++;
    }
    return NULL;
}


MovieEntry *mps_alloc_handle(void) {
    s32 i;
    MovieModule *module;
    MovieEntry *entry;

    module = (MovieModule *)((lbl_12_bss_4DB8)[0]);
    entry = fn_12_6B28_find(module);
    if (NULL == entry) {
        return NULL;
    }
    UTY_MemsetD( (u32 *)(void *)(entry), 0, 0x30);
    entry->state = 2;
    entry->unk04 = 0;
    entry->unk08 = 0;
    entry->unk0c = 0;
    entry->unk10 = 2;
    entry->unk14 = -1;
    entry->unk18 = -1;
    entry->unk1c = -1;
    entry->unk20 = -1;
    entry->unk24 = -1;
    entry->unk28 = -1;
    entry->unk2c = -1;
    entry->unk30 = -1;
    entry->unk34 = -1;
    entry->unk38 = -1;
    entry->unk3c = -1;
    entry->unk40 = -1;
    entry->unk44 = -1;
    entry->unk48 = -1;
    entry->unk4c = -1;
    entry->unk50 = -1;
    entry->unk54 = -1;
    entry->unk58 = -1;
    entry->unk5c = -1;
    entry->unk60 = -1;
    entry->unk64 = -1;
    entry->unk68 = -1;
    entry->unk6c = -1;
    entry->unk70 = -1;
    entry->unk74 = -1;
    entry->unk78 = -1;
    entry->unk7c = -1;
    entry->unk80 = -1;
    entry->unk84 = -1;
    entry->unk88 = -1;
    entry->unk8c = -1;
    entry->unk90 = -1;
    entry->unk94 = -1;
    entry->unk98 = -1;
    entry->unk9c = -1;
    entry->unka0 = -1;
    entry->unka4 = -1;
    entry->unka8 = -1;
    entry->unkac = -1;
    entry->unkb0 = -1;
    entry->unkb4 = -1;
    entry->unkb8 = -1;
    entry->unkbc = -1;
    return entry;
}

/* --- rel/movie_module/mps_check_handle_invalid.c --- */

intptr_t mps_check_handle_invalid(uintptr_t arg0) {
    uintptr_t v0;
    u32 v1;
    lbl_12_bss_4DB0 = arg0;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = -1;
    return v0;
    }
    v1 = *(u32 *)v0;
    v0 = (v1 - 1);
    v0 = ((s32)(~(v0 | (1 - v1))) >> 31);
    return v0;
}

/* --- rel/movie_module/mps_set_error_callback.c --- */
typedef void (*fn_12_6CA8_MovieCallback)(void *, s32);

typedef struct fn_12_6CA8_MovieModule_u1 {
    s32 state;
    fn_12_6CA8_MovieCallback callback;
    void *argument;
} fn_12_6CA8_MovieModule_u1;

typedef struct fn_12_6CA8_MovieError {
    fn_12_6CA8_MovieCallback callback;
    void *argument;
    s32 error;
} fn_12_6CA8_MovieError;


static inline s32 check_module(fn_12_6CA8_MovieModule_u1 *module) {
    s32 invalid;
    invalid = -1;
    if (module == NULL) {
        invalid = -1;
    } else if (module->state == 1) {
        invalid = -1;
    } else {
        invalid = 0;
    }
    return invalid;
}

static inline s32 fn_12_6CA8_report_error(s32 unused, s32 error) {
    fn_12_6CA8_MovieError *handler = (fn_12_6CA8_MovieError *)lbl_12_bss_4DB8[0];
    handler->error = error;
    if (handler->callback != 0) {
        handler->callback(handler->argument, error);
    }
    return error;
}

s32 mps_set_error_callback(fn_12_6CA8_MovieModule_u1 *module, fn_12_6CA8_MovieCallback callback, void *argument) {
    s32 invalid;

    if (module == 0) {
        fn_12_6CA8_MovieError *handler = (fn_12_6CA8_MovieError *)lbl_12_bss_4DB8[0];
        handler->callback = callback;
        handler->argument = argument;
    } else {
        lbl_12_bss_4DB0 = (uintptr_t)module;

        invalid = check_module(module);
        if (invalid != 0) {
            return fn_12_6CA8_report_error(0, 0xFF020101);
        }

        module->callback = callback;
        module->argument = argument;
    }
    return 0;
}

s32 mps_set_error(fn_12_6D5C_MovieObject *movie, s32 value) {
    if (movie == 0) {
        movie = (*((fn_12_6D5C_MovieObject * *)&lbl_12_bss_4DB8));
        movie->callback_arg1 = value;
        if (value != 0) {
            if (movie->callback0 != 0) {
                movie->callback0(movie->callback_arg0);
            }
        }
    } else {
        movie->state = value;
        if (value != 0) {
            if (movie->callback1 != 0) {
                movie->callback1(movie->callback_arg1);
            }
        }
    }
    return value;
}

typedef struct fn_12_6DE8_MovieError {
    void (*callback)(void *, s32);
    void *argument;
    s32 error;
} fn_12_6DE8_MovieError;


static inline s32 fn_12_6DE8_check_item(MovieItem *item) {
    lbl_12_bss_4DB0 = (uintptr_t)item;
    if (item == NULL) {
        return -1;
    }
    if (item->state == 1) {
        return -1;
    }
    return 0;
}

static inline void fn_12_6DE8_report_error(s32 unused, s32 error) {
    fn_12_6DE8_MovieError *handler = (fn_12_6DE8_MovieError *)(*((fn_12_6DE8_MovieObject * *)&lbl_12_bss_4DB8));
    handler->error = error;
    if (handler->callback != 0) {
        handler->callback(handler->argument, error);
    }
}

void mps_shutdown(void) {
    MovieItem *item;
    s32 i;
    s32 count;
    count = (*((fn_12_6DE8_MovieObject * *)&lbl_12_bss_4DB8))->count;
    item = (*((fn_12_6DE8_MovieObject * *)&lbl_12_bss_4DB8))->items;
    for (i = 0; i < count; item++, i++) {
        if (item->state != 1) {
            if (fn_12_6DE8_check_item(item) != 0) {
                fn_12_6DE8_report_error(0, 0xFF020103);
            } else {
                item->state = 1;
            }
        }
    }
    mps_dec_noop_6704();
    MPS_Noop6A88();
}

extern const char lbl_12_rodata_668[];
extern void mps_dec_noop_6708(void);
extern void MPS_Noop6A8C(void);

static inline void initialize_entry_range(MovieEntry *entries, s32 count, s32 first) {
    for (; first < count; first++) {
        entries[first].state = 1;
    }
}

static inline s32 initialize_entries(s32 count, void *memory) {
    MovieModule *workspace;
    u32 word_count;

    lbl_12_bss_4DB4 = lbl_12_rodata_668;
    lbl_12_bss_4DB8[0] = (u32)memory;
    word_count = (u32)((count - 1) * 0xc0 + 0xd0) >> 2;
    UTY_MemsetD((u32 *)memory, 0, word_count);
    workspace = (MovieModule *)lbl_12_bss_4DB8[0];
    workspace->callback_words[0] = 0;
    workspace->callback_words[1] = 0;
    workspace->callback_words[2] = 0;
    ((MovieModule *)lbl_12_bss_4DB8[0])->count = count;
    initialize_entry_range(((MovieModule *)lbl_12_bss_4DB8[0])->entries, count, 0);
    return 0;
}

s32 mps_init(s32 count, void *memory) {
    s32 result = initialize_entries(count, memory);
    if (result != 0) {
        return result;
    }
    mps_dec_noop_6708();
    MPS_Noop6A8C();
    return 0;
}

#ifdef __MWERKS__
__declspec(section ".rodata")
#endif
const char lbl_12_rodata_668[] __attribute__((aligned(8))) =
    "\nCRI MPS/GC Ver.1.669 Build:May  9 2003 15:17:49\n";
