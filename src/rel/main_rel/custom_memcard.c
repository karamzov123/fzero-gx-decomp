#include "types.h"
#include "dolphin/os/OSAlloc.h"
#include "dolphin/os/OSTime.h"
#include "rel/main_rel/globals.h"

extern s32 fn_1_3F8C(const char *, void *, u32, u32);
extern void fn_1_426C(u32);
extern u32 fn_1_435C(u32);
extern u32 fn_1_4630(u32, u32, const char *, u32);
extern void fn_1_46B4(u32, void *, const char *, s32);
extern void fn_80008BA8(void *, void *, s32);
extern void fn_80008BEC(void *, s32, u32);
extern void OSReport(const char *, ...);
extern void OSPanic(const char *, s32, const char *, ...);
extern int sprintf(char *, const char *, ...);
extern void fn_1_AA6D8(s32, u8, void *);
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7C5C(void);
extern s32 fn_1_B7CD4(void);
extern s32 fn_1_B7E98(s32);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);

typedef struct {
    u8 pad_00[0x24];
    u32 unk_24;
    u32 unk_28;
    void *unk_2C;
} MemcardEntry;

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    u32 unk_4;
    void *unk_8;
    u32 unk_C;
    u8 pad_10[0x14];
} MemcardRequest;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x40];
} CustomMemcardAsync;

void CustomMemcardMain(void);
void CustomMemcardDisp(void);
void fn_1_1310FC(void);
void fn_1_131154(void);
void fn_1_131194(void);
void fn_1_1312F0(void);
void fn_1_131390(void);
void fn_1_1314A4(void);
void fn_1_131558(void);
void fn_1_131620(void);

void (*lbl_1_data_40D50[8])(void) __attribute__((aligned(8))) = {
    fn_1_1310FC,
    fn_1_131154,
    fn_1_131194,
    fn_1_1312F0,
    fn_1_131390,
    fn_1_1314A4,
    fn_1_131558,
    fn_1_131620,
};

const char *lbl_1_data_40E5C[8] = {
    "CUSTOM_MEMCARD_GAME_INIT",
    "CUSTOM_MEMCARD_GAME_PROCESS",
    "CUSTOM_MEMCARD_SAVE_INIT",
    "CUSTOM_MEMCARD_SAVE_PROCESS",
    "CUSTOM_MEMCARD_LOAD_INIT",
    "CUSTOM_MEMCARD_LOAD_PROCESS",
    "CUSTOM_MEMCARD_LIST_LOAD_INIT",
    "CUSTOM_MEMCARD_LIST_LOAD_PROCESS",
};

s32 lbl_1_bss_8CA40 __attribute__((aligned(32)));
s32 lbl_1_bss_8CA44;
s32 s_cm_slot;
void *s_cm_save_ptr;
void *s_cm_load_ptr;
void **s_cm_list_ptr;
void *s_cm_work_buf;
u32 s_cm_main_group;
u32 s_cm_disp_group;
u32 s_cm_main_task;
u32 s_cm_disp_task;
u32 lbl_1_bss_8CA6C;
u8 s_cm_flag_30;
char s_cm_date_str[0x10C];
MemcardEntry s_cm_entries[128];
u8 lbl_1_bss_8E380;
CustomMemcardAsync lbl_1_bss_8E384;

void fn_1_130EE8(u32 arg0, u32 arg1) {
    lbl_1_bss_8CA40 = -1;
    lbl_1_bss_8CA44 = -1;
    s_cm_slot = -1;
    s_cm_save_ptr = 0;
    s_cm_load_ptr = 0;
    s_cm_list_ptr = 0;
    s_cm_work_buf = 0;
    s_cm_main_group = arg0;
    s_cm_disp_group = arg1;
    fn_1_435C(arg0);
    s_cm_main_task = fn_1_3F8C("CustomMemcardMain", (void *)CustomMemcardMain, 0, 8);
    fn_1_435C(arg1);
    s_cm_disp_task = fn_1_3F8C("CustomMemcardDisp", (void *)CustomMemcardDisp, 0, 8);
}

void CustomMemcardMain(void) {
    if (lbl_1_bss_8CA44 >= 0) {
        s32 pending_operation = lbl_1_bss_8CA44;
        lbl_1_bss_8CA44 = -1;
        lbl_1_bss_8CA40 = pending_operation;
    }
    {
        s32 operation = lbl_1_bss_8CA40;
        if (operation >= 0) {
            lbl_1_data_40D50[operation]();
        }
    }
}

void CustomMemcardDisp(void) {
}

void fn_1_131004(void) {
    fn_1_435C(s_cm_main_group);
    fn_1_426C(s_cm_main_task);
    fn_1_435C(s_cm_disp_group);
    fn_1_426C(s_cm_disp_task);
}

void fn_1_131050(void *value, s32 state) {
    s32 previous;

    if (value == 0) {
        return;
    }

    previous = lbl_1_bss_8CA40;
    s_cm_save_ptr = value;
    s_cm_slot = state;
    lbl_1_bss_8CA6C = state;

    if (previous == -1) {
        lbl_1_bss_8CA44 = 2;
    }
}

void fn_1_131084(void *arg0, s32 arg1) {
    s32 v0;
    if (arg0 == 0) {
        return;
    }
    v0 = lbl_1_bss_8CA40;
    s_cm_load_ptr = arg0;
    s_cm_slot = arg1;
    lbl_1_bss_8CA6C = arg1;
    if (v0 != -1) {
        return;
    }
    lbl_1_bss_8CA44 = 4;
}

void fn_1_1310B8(void) {
    s32 status = lbl_1_bss_8CA40;
    if (status != -1) {
        return;
    }
    lbl_1_bss_8CA44 = 0;
    s_cm_slot = 0;
    lbl_1_bss_8CA6C = 0;
}

s32 fn_1_1310E0(void) {
    return lbl_1_bss_8CA40 != -1;
}

void fn_1_1310FC(void) {
    if (s_cm_slot == -1) {
        lbl_1_bss_8CA40 = -1;
    } else {
        fn_1_C2454();
        lbl_1_bss_8CA44 = 1;
        s_cm_flag_30 = 0;
    }
}

void fn_1_131154(void) {
    if (fn_1_C24A4() == 0 && fn_1_B7C00() == 0) {
        lbl_1_bss_8CA40 = -1;
    }
}

void fn_1_131194(void) {
    OSCalendarTime cal;
    MemcardRequest request;
    void *buf;

    if (s_cm_save_ptr == 0) {
        lbl_1_bss_8CA40 = -1;
        s_cm_slot = -1;
        s_cm_save_ptr = 0;
        OSPanic("custom_memcard.c", 0xF5, "ERROR: save_data_pointer is NULL\n");
    } else if (s_cm_slot == -1) {
        lbl_1_bss_8CA40 = -1;
    } else {
        buf = (void *)fn_1_4630(__OSCurrHeap, 0x20700, "custom_memcard.c", 0xFF);
        s_cm_work_buf = buf;
        fn_80008BA8(buf, s_cm_save_ptr, 0x20700);
        OSTicksToCalendarTime(OSGetTime(), &cal);
        fn_80008BEC(&request, 0, 0x24);
        request.unk_4 = 0;
        request.unk_0 = 3;
        request.unk_C = (u32)s_cm_work_buf;
        request.unk_8 = s_cm_date_str;
        sprintf(s_cm_date_str, "%02d/%02d/%02d %02d:%02d", cal.year % 100, cal.mon + 1, cal.mday, cal.hour, cal.min);
        fn_1_AA6D8(0, s_cm_slot, &request);
        lbl_1_bss_8CA44 = 3;
    }
}

void fn_1_1312F0(void) {
    void *memcard;

    if (fn_1_B7C00() == 0) {
        if (fn_1_B7CD4() == 0) {
            OSReport("result_code: %d\n", fn_1_B7C5C());
        }

        memcard = s_cm_work_buf;
        lbl_1_bss_8CA40 = -1;
        s_cm_slot = -1;
        s_cm_save_ptr = 0;
        if (memcard != 0) {
            fn_1_46B4(__OSCurrHeap, memcard, "custom_memcard.c", 0x136);
            s_cm_work_buf = 0;
        }
    }
}

void fn_1_131390(void) {
    OSCalendarTime cal;
    MemcardRequest request;
    u8 *buf;

    if (s_cm_load_ptr == 0) {
        OSPanic("custom_memcard.c", 0x147, "ERROR: load_data_pointer is NULL\n");
        lbl_1_bss_8CA40 = -1;
        s_cm_slot = -1;
        s_cm_load_ptr = 0;
    } else if (s_cm_slot == -1) {
        lbl_1_bss_8CA40 = -1;
    } else {
        buf = (u8 *)fn_1_4630(__OSCurrHeap, 0x20700, "custom_memcard.c", 0x154);
        s_cm_work_buf = buf;
        fn_80008BEC(buf, 0, 0x20700);
        OSTicksToCalendarTime(OSGetTime(), &cal);
        fn_80008BEC(&request, 0, 0x24);
        request.unk_4 = 0x104;
        request.unk_0 = 3;
        request.unk_C = (u32)s_cm_work_buf;
        request.unk_8 = 0;
        fn_1_AA6D8(2, s_cm_slot, &request);
        lbl_1_bss_8CA44 = 5;
    }
}

void fn_1_1314A4(void) {
    void *card;

    if (fn_1_B7C00() == 0) {
        if (fn_1_B7CD4() == 0) {
            OSReport("result_code: %d\n", fn_1_B7C5C());
        }

        fn_80008BA8(s_cm_load_ptr, s_cm_work_buf, 0x20700);

        card = s_cm_work_buf;
        lbl_1_bss_8CA40 = -1;
        s_cm_slot = -1;
        s_cm_load_ptr = 0;

        if (card != 0) {
            fn_1_46B4(__OSCurrHeap, card, "custom_memcard.c", 0x188);
            s_cm_work_buf = 0;
        }
    }
}

void fn_1_131558(void) {
    u8 request[0x24];

    if (s_cm_list_ptr == 0) {
        OSPanic("custom_memcard.c", 0x197, "ERROR: list_data_pointer is NULL\n");
        lbl_1_bss_8CA40 = -1;
        s_cm_slot = -1;
    } else if (s_cm_slot == -1) {
        lbl_1_bss_8CA40 = -1;
    } else {
        fn_80008BEC(s_cm_entries, 0, 0x1800);
        fn_80008BEC(request, 0, 0x24);
        request[0] = 3;
        *(void **)(request + 0x0C) = s_cm_entries;
        fn_1_AA6D8(4, s_cm_slot, request);
        lbl_1_bss_8CA44 = 7;
    }
}

void fn_1_131620(void) {
    u32 i;
    MemcardEntry *card;
    MemcardEntry *entry;
    s32 result;

    if (fn_1_B7C00() == 0) {
        if (fn_1_B7CD4() == 0) {
            result = fn_1_B7C5C();
            OSReport("result_code: %d\n", result);
            card = s_cm_entries;
            for (i = 0; i < 128; i++, card++) {
                if (card->unk_24 != 0) {
                    fn_1_46B4(__OSCurrHeap, card->unk_2C, "custom_memcard.c", 0x1c9);
                }
            }
            lbl_1_bss_8CA40 = -1;
        } else {
            entry = s_cm_entries;
            for (i = 0; i < 128; i++, entry++) {
                if (entry->unk_24 != 0) {
                    s_cm_list_ptr[i] = entry->unk_2C;
                } else {
                    s_cm_list_ptr[i] = 0;
                }
            }
            lbl_1_bss_8CA40 = -1;
            s_cm_slot = -1;
        }
    }
}

u32 fn_1_1317B4(void) {
    return lbl_1_bss_8CA6C;
}

/* Marks whether the custom-machine list has been loaded.
 * REVIEW NOTE: inferred helper. Both writes of the flag go through it, it is inlined at both, and its stripped copy
 * (strip_allow.txt) gives the flag its .bss place before the buffer that fn_1_1317C4 touches first. */
static void custom_memcard_set_loaded(u8 loaded) {
    lbl_1_bss_8E380 = loaded;
}

void fn_1_1317C4(void) {
    MemcardRequest request;

    lbl_1_bss_8E384.unk_0 = fn_1_4630(__OSCurrHeap, 0x20700, "custom_memcard.c", 0x1f3);

    fn_80008BEC(&request, 0, 0x24);
    request.unk_4 = 4;
    request.unk_4 |= 0x4000;
    request.unk_4 |= 0x2000;
    request.unk_0 = 3;
    request.unk_C = lbl_1_bss_8E384.unk_0;
    request.unk_8 = 0;

    if (fn_1_B7E98(0) != 0) {
        fn_1_AA6D8(2, 0, &request);
    } else if (fn_1_B7E98(1) != 0) {
        fn_1_AA6D8(2, 1, &request);
    } else {
        fn_1_AA6D8(2, 0, &request);
    }

    custom_memcard_set_loaded(1);
}

u8 fn_1_1318B8(void) {
    return lbl_1_bss_8E380 != 0;
}

s32 fn_1_1318D4(void) {
    s32 error;

    if (lbl_1_bss_8E380 == 0) {
        return 0;
    }

    if (fn_1_B7C00() != 0) {
        return 1;
    }

    if (fn_1_B7CD4() == 0) {
        error = fn_1_B7C5C();
        OSReport("result_code: %d\n", error);
    }

    if (lbl_1_bss_8E384.unk_0 != 0) {
        fn_1_46B4(__OSCurrHeap, (void *)lbl_1_bss_8E384.unk_0, "custom_memcard.c", 0x22b);
        lbl_1_bss_8E384.unk_0 = 0;
    }

    custom_memcard_set_loaded(0);
    return 1;
}
