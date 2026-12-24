/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail has no fused multiply-add anywhere in this file, though it computes a + b * c throughout. */
/* the TU defines these objects; header declarations are renamed out of the way */
#define memcard_buffers_swapped memcard_buffers_swapped_header_decl
#define memcard_slots memcard_slots_header_decl
#define memcard_draw_count memcard_draw_count_header_decl
#define memcard_last_slot memcard_last_slot_header_decl
#define memcard_last_result memcard_last_result_header_decl
#define memcard_game_slot memcard_game_slot_header_decl
#define memcard_menu_buffer memcard_menu_buffer_header_decl
#define memcard_unused_u32_04040400 memcard_unused_u32_header_decl
#define memcard_captions memcard_captions_header_decl
#define memcard_message_slide_timer memcard_message_slide_timer_header_decl
#define memcard_default_car_ids memcard_default_car_ids_header_decl
#include "dolphin/gx/GXStruct.h"
#include "game/mode.h"
#include "rel/main_rel/course_background.h"
#include "game/save_data.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/machine_display.h"
#include "types.h"
#include "game/memcard_request.h"
#include "game/memcard_menu.h"
#include "game/card_file.h"
#include "version.h"
/* __LINE__ arguments of OSPanic/OSAlloc calls: the PAL release has extra source lines ahead of each call. */
#define MC_LINE_PAL(n) ((n) < 1100 ? (n) : (n) < 2000 ? (n) + 73 : (n) < 10000 ? (n) + 76 : (n) < 10500 ? (n) + 79 : (n) < 12000 ? (n) + 123 : (n) + 158)
#define MC_ROW_JPN(n) ((n) < 34 ? (n) : (n) < 57 ? (n) - 1 : (n) < 99 ? (n) - 4 : (n) - 6)
#define MC_ID(usa) VERSION_SELECT(usa, (usa) + 5, MC_ROW_JPN(usa))
/* caption table rows: PAL has extra rows after 80; Japan has no row 34 and none of rows 99..112 */
#define MC_ROW(n) VERSION_SELECT(n, ((n) >= 86 ? (n) + 5 : (n) >= 81 ? (n) + 3 : (n)), MC_ROW_JPN(n))
#define MC_RAW(n) VERSION_SELECT(n, n, MC_ROW_JPN(n))
#define MC_LINE_JPN(n) ((n) >= 13618 ? (n) - 587 : ((n) >= 12655 ? (n) - 572 : ((n) >= 10964 ? (n) - 335 : ((n) >= 10052 ? (n) - 248 : ((n) >= 9581 ? (n) - 234 : ((n) >= 7643 ? (n) - 176 : ((n) >= 7102 ? (n) - 173 : ((n) >= 6570 ? (n) - 169 : ((n) >= 6451 ? (n) - 153 : ((n) >= 5876 ? (n) - 145 : ((n) >= 5404 ? (n) - 142 : ((n) >= 4689 ? (n) - 132 : ((n) >= 4594 ? (n) - 92 : ((n) >= 4203 ? (n) - 88 : ((n) >= 4000 ? (n) - 86 : ((n) >= 3575 ? (n) - 82 : ((n) >= 2653 ? (n) - 59 : ((n) >= 968 ? (n) + 3 : ((n) >= 499 ? (n) + 6 : (n))))))))))))))))))))
#define MC_LINE(usa) VERSION_SELECT(usa, MC_LINE_PAL(usa), MC_LINE_JPN(usa))
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/memcard.h"
#include "rel/main_rel/driver.h"
#include "rel/main_rel/prog.h"
#include "rel/main_rel/car.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/card.h"
#include "dolphin/card/CARDPriv.h"
#include "dolphin/dvd.h"
#include "dolphin/os/OSTime.h"
#include "game/vec3.h"
#include "psvec.h"
#include "font.h"
#include "rel/main_rel/sound_api.h"
#include "game/language.h"
#undef memcard_buffers_swapped
#undef memcard_slots
#undef memcard_draw_count
#undef memcard_last_slot
#undef memcard_last_result
#undef memcard_game_slot
#undef memcard_menu_buffer
#undef memcard_unused_u32_04040400
#undef memcard_captions
#undef memcard_message_slide_timer
#undef memcard_default_car_ids

/* One kind of file the game keeps on a card. */
typedef struct MemcardFileType {
    char name[31];
    u8 index;
    char file[28];
    u8 unused_byte;
    u8 unused_byte_before_version;
    u8 version;
    u8 caption; /* row of the caption table memcard_captions */
    u32 data_size;
    s32 transfer_offset;
    u32 transfer_size;
} MemcardFileType;

/* A file as it is on the card. */
typedef struct MemcardFile {
    u16 checksum;             /* 0x0000: of everything after it */
    u8 type;                  /* 0x0002 */
    u8 version;               /* 0x0003: must equal MemcardFileType.unk_3E */
    char title[0x20];         /* 0x0004: what the console shows, and the comment under it */
    char comment[0x3C];       /* 0x0024 */
    u8 banner[0x1800];        /* 0x0060 */
    u8 icon[0x800];           /* 0x1860 */
    u8 data[1];               /* 0x2060 */
} MemcardFile;

/* A file's data on its way to or from a card, and the state of the request that moves it. */
typedef struct CardWork {
    u8 file_type;
    u8 selection;             /* 0x01: highlighted answer while the task asks a question */
    u16 timeout;              /* 0x02: frames left for the operation, 0 when it is done */
    s32 result;               /* 0x04: CARD result code, or the answer to a question */
    u32 flags;                /* 0x08 */
    u32 size;                 /* 0x0C: bytes of the file */
    s32 freeBytes;            /* 0x10 */
    s32 freeFiles;            /* 0x14 */
    union {
        u64 serial;           /* 0x18: serial number of the card */
        struct {
            u32 serialHi;
            u32 serialLo;
        };
    };
    CARDStat stat;            /* 0x20 */
    const MemcardFileType *kind;  /* 0x8C */
    u8 *dest;                 /* 0x90: where a load puts the data */
    MemcardFile *buffer;      /* 0x94: the file as it is on the card */
    char fileName[0x20];      /* 0x98: without its extension */
    u32 dataSize;             /* 0xB8 */
    char newName[0x20];       /* 0xBC: likewise, for a rename */
    MemcardFile *fileBuffer; /* 0xDC: what was read back to check a write */
    u32 transfer_offset;
    u32 transfer_size;
    u32 file_types;
} CardWork;

CHECK_SIZE(CardWork, 0xF0);

/* The state machine of one card slot. */
typedef struct CardTask {
    u8 chan;                  /* 0x00 */
    s8 probe_result;
    u8 mode;
    u8 submode_request;
    u8 submode;
    u8 prev_submode;
    u8 retry_submode;
    u8 detached;               /* 0x07 */
    s16 message_row;
    s16 sub_message_row;
    void *workArea;           /* 0x0C: the CARD library's, while the card is detached */
    CARDFileInfo fileInfo;    /* 0x10 */
    CardWork *work;           /* 0x24 */
    s8 delay_timer;
    u8 unused_byte;
    u8 flags;                 /* 0x2A */
    s8 prev_probe_result;
    u8 file_no;
    u8 entry_count;
    u8 pad_2E[2];
    u32 startBytes;           /* 0x30: CARDGetXferredBytes when the operation began */
    f32 prev_progress;
    f32 progress;             /* 0x38: 0 to 1 */
    s32 freeBlocks;           /* 0x3C */
    s32 freeFiles;            /* 0x40 */
    u8 pad_44[4];
    s64 game_card_serial;                 /* 0x48 */
    s32 has_game_card_serial;
    char game_comment[0x20];
    u8 pad_74[0x24];
#if VERSION != VERSION_JPN
    u64 serial;               /* 0x98: serial number of the detached card: absent in the Japanese release */
#endif
} CardTask;

CHECK_SIZE(CardTask, VERSION_SELECT(0xA0, 0xA0, 0x98));

typedef void (*CARDCallback)(s32 chan, s32 result);


/* memcard_start_request */
/* One file of a list to delete. */
typedef struct MemcardCheckEntry {
    s32 used;                /* 0x00: zero for an empty row */
    u8 file;                  /* 0x04: index into memcard_file_types */
    u8 pad_5[3];
    const MemcardFileType *kind;  /* 0x08 */
    u8 name[0x20];            /* 0x0C: end of the file name, empty for any */
    s32 found;
} MemcardCheckEntry;

/* memcard_start_request */
typedef void (*MemcardStartFunc)(MemcardRequest *, CardTask *);


/* memcard_update_overwrite_query */
typedef struct {
u16 held_buttons; /* 22 loads, 0 stores */
u16 held_analog; /* 35 loads, 0 stores */
u8 pad_4[0x4];
u16 pressed_buttons; /* 108 loads, 0 stores */
u16 pressed_analog; /* 22 loads, 0 stores */
u8 pad_C[0x4];
u16 repeat_buttons; /* 56 loads, 0 stores */
u16 repeat_analog; /* 53 loads, 0 stores */
u8 pad_14[0x3C];
} GamePadOverwriteQuery;

/* memcard_update_save_sector_mode */
typedef struct MemcardPathBuf {
    u32 w[0x13];
} MemcardPathBuf;

/* a ghost file on the card: the header, then the ghost's record */
typedef struct MemcardGhostFile {
    u8 pad_0[0x2060];
    u8 car;
    u8 course;
    u8 pad_2062[2];
    u8 has_parts;
    u8 body_part;
    u8 cockpit_part;
    u8 booster_part;
    u8 pad_2068[0x1C];
    u8 minutes;
    u8 seconds;
    u16 milliseconds;
} MemcardGhostFile;

typedef struct MemcardSerialBuf {
    u8 pad_0[0x2060];
    u16 serial_32;
    u8 pad_2062[0x4];
    u16 serial_48;
    u8 pad_2068[0x198];
    u16 serial_0;
    u8 pad_2202[0x537E];
    u16 serial_16;
} MemcardSerialBuf;

/* memcard_update_list_mode */
typedef struct McReplayInfo {
    u8 course_id;
    u8 race_mode;
    u8 class_id;
    u8 car;
    u8 has_records;
    u8 body_part;
    u8 cockpit_part;
    u8 booster_part;
} McReplayInfo;

/* memcard_update_list_mode */
typedef struct McGhostInfo {
    u8 car;
    u8 course;
    u8 time_min;
    u8 time_sec;
    u16 time_ms;
    u8 has_parts;
    u8 body_part;
    u8 cockpit_part;
    u8 booster_part;
    u8 pad[2];
} McGhostInfo;

/* memcard_update_list_mode */
typedef struct McReplayHeaderFields {
    u8 course_id;
    u8 racer_count;
    u8 human_count;
    u8 race_mode;
    u8 class_id;
    u8 car;
    u8 pad6[3];
    u8 has_records;
    u8 pad10[3];
    u8 body_part;
    u8 cockpit_part;
    u8 booster_part;
} McReplayHeaderFields;

/* memcard_update_delete_mode */
/* memcard_draw_slot_select */


/* memcard_draw */
typedef struct {
    char *pad[0x25 * 6];
    char *slot_a;
    char *pad_a[5];
    char *slot_b;
    char *pad_b[5];
} MemcardSlotCaptions;

/* memcard_has_succeeded */
typedef struct {
    u8 pad_0[0xc];
    u32 mday;
    u32 mon;
    s32 year;
    u8 pad_18[0x10];
} CalDateView;


/* memcard_update_file_menu */
typedef unsigned long long u64_L;

/* memcard_sort_files_by_type */
#if VERSION == VERSION_JPN
#define MC_CORRUPT(f) ((f).type)
#else
#define MC_CORRUPT(f) ((f).corrupt)
#endif

/* memcard_sort_files_by_type */
typedef struct {
    u8 course, race_mode, difficulty, car_type, is_custom, body_id, cockpit_id, booster_id;
} McFileKey;


/* memcard_free_file_menu */
typedef struct {
    u8 car_type, course, min, sec;
    u16 ms;
    u8 is_custom, body_id, cockpit_id, booster_id;
} McGhostA;

/* memcard_free_file_menu */
typedef struct {
    u8 car_type, course;
    u8 pad_2[2];
    u8 is_custom, body_id, cockpit_id, booster_id;
    u8 pad_8[0x1C];
    u8 min, sec;
    u16 ms;
} McGhostB;

/* memcard_draw_frame_left */
typedef struct TimeParts {
    u32 unused;
    u32 min;
    u32 hour;
    u32 mday;
    u32 mon;
    u32 year;
    u32 wday;
    u32 yday;
} TimeParts;


/* memcard_draw_list_car_name */
typedef struct {
    u32 w[16];
} MemcardCarNameBuf;

/* memcard_start_file_save */
typedef struct {
    s32 sec;
    s32 min;
    s32 hour;
    s32 mday;
    s32 mon;
    s32 year;
    s32 wday;
    s32 yday;
    s32 msec;
    s32 usec;
} CalTime;

/* memcard_start_file_save */
typedef struct {
    u8 pad_0[0x5C];
} FileInfo;

/* memcard_finish_file_action */
typedef struct McFileKeyWords {
    u32 course_mode_car_word;
    u32 custom_parts_word;
} McFileKeyWords;

/* memcard_reset_game_data */
typedef struct CARDFileInfo_L_C3378 {
    s32 chan;
    s32 fileNo;
    s32 offset;
    s32 length;
    u16 iBlock;
    u16 padding;
} CARDFileInfo_L_C3378;

extern void sprite_draw_nine_slice(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
extern void font_set_color(); /* font.c: callers pass a GXColor by value or a u32 pointer */
extern s32 CARDFormatAsync(s32 chan, CARDCallback callback);
extern s32 DVDClose(void *);
extern BOOL DVDOpen(const char *, DVDFileInfo *);
extern void OSTicksToCalendarTime(OSTime, OSCalendarTime *);
#ifdef __MWERKS__
extern void parts_get_car_name(u8, u8, u8, u32 *, s16);
#else
extern char *parts_get_car_name(s16, s16, s16, char *, s16);
#define parts_get_car_name(b, c, bo, out, l) (parts_get_car_name)((s16)(b), (s16)(c), (s16)(bo), (char *)(out), (l))
#endif
extern void *rep_memcard_get_data(s32 *);
extern u16 memcard_calc_crc16(const u8 *, u32);
extern void bitmap_cache_close(u32);
extern void pad_reset_configs(void);


extern void bitmap_destroy_heap(u32);
extern s32 bitmap_is_loaded(s32);
extern u16 bitmap_get_image_height(u32);
extern void font_set_add_color(GXColor);
extern void font_print_fit_width(f32, const char *);
extern void font_printf_fit_width(f32, const char *, ...);
extern void font_begin_text_bounds(void);
extern void font_draw_window(GXColor color, f32 value);
extern void font_draw_window_at_z(GXColor color, f32 z, f32 padding);
extern void font_begin_highlight_bounds(void);
extern void font_draw_highlight(GXColor color, f32 z, f32 ofs);
extern s32 sprite_add_pixels(FontDrawPacket *, u32, u16, u16, void *);
extern void sprite_draw_buffer(void);

extern void sprite_draw_nine_slice_margins(void *, f32, f32, f32, f32, f32, f32);
extern void sprite_set_wide_anchor(u32);
extern void sprite_save_wide_anchor(void);
extern void sprite_restore_wide_anchor(void);
extern void sprite_two_color_callback(const FontDrawPacket *packet);
extern void sprite_draw_window(GXColor *, f32, f32, f32, f32, f32);
extern void sprite_set_offset(s32 x, s32 y);
extern void sprite_set_alpha_scale(f32 value);
#ifdef __MWERKS__
extern void car_get_name(u8, s16, u32 *);
#else
extern char *car_get_name(s16, s16, char *);
#define car_get_name(c, l, out) (car_get_name)((s16)(c), (l), (char *)(out))
#endif
extern void screen_set_mode(u8 value);
extern u32 screen_get_mode(void);
extern void replay_unpack_header(void *stream, void *course_id, u8 *cars, void *human_count, void *race_mode, void *class_id, void *racer_count, u8 *has_records, u8 *part_ids);
extern void RumbleSetEnableMask(u8 value);
extern s32 is_game_progress_dirty(void);
extern s32 sync_game_progress_save(void);
extern void load_game_progress_from_save(void);
extern s32 disc_read_sync(void *, void *, u32, u32);
extern GXColor color_pulse_at_frame(GXColor from, GXColor to, f32 speed, s32 counter);
extern GXColor color_pulse(GXColor from, GXColor to, f32 speed);
extern const char *DVDGetCurrentDiskID(void);
extern void VISetPreRetraceCallback(void (*func)(void));
extern void VISetPostRetraceCallback(void (*func)(void));
#ifdef __MWERKS__
extern int __CARDGetFontEncode(void);
#else
extern u16 __CARDGetFontEncode(void);
#endif
extern void __CARDSetFontEncode(u16 value);
extern s32 CARDGetXferredBytes(s32);
extern s32 CARDMount(s32, void *, CARDCallback);
extern s32 CARDDelete(s32 chan, void *fileName);
extern s32 CARDRename(s32 chan, void *oldName, void *newName);
extern s32 CARDSetAttributesAsync(s32 chan, s32 fileNo, u8 attr, CARDCallback callback);
#include "game/name_tables.h"

#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
#include "game/game_main.h"

extern char *strncat(char *, const char *, unsigned long);

void memcard_init(void);
void memcard_start_request(u8 mode, u8 slot, MemcardRequest *param);
void memcard_update_slot_select(void);
void memcard_enter_halt(CardTask *card_slot);
void memcard_update_halt(void);
void memcard_enter_error(CardTask *obj);
void memcard_update_error(void);
void memcard_enter_nosave_exit(CardTask *data);
void memcard_update_nosave_exit(void);
void memcard_detach_callback(int index);
void memcard_enter_mount(CardTask *obj);
void memcard_update_mount(CardTask *task);
void memcard_enter_check(CardTask *task);
void memcard_update_check(CardTask *task);
void memcard_enter_format_query(CardTask *task);
void memcard_update_format_query(CardTask *task);
void memcard_enter_format(CardTask *task);
void memcard_update_format(CardTask *task);
void memcard_enter_get_serial(CardTask *task);
void memcard_update_get_serial(CardTask *task);
void memcard_enter_delete_tmp(CardTask *task);
void memcard_update_delete_tmp(CardTask *task);
void memcard_enter_check_free(CardTask *task);
void memcard_update_check_free(CardTask *task);
void memcard_enter_nofile_checkfree(CardTask *task);
void memcard_update_nofile_checkfree(CardTask *task);
void memcard_enter_check_exist(CardTask *task);
void memcard_update_check_exist(CardTask *task);
void memcard_enter_overwrite_query(CardTask *task);
void memcard_update_overwrite_query(CardTask *task);
void memcard_enter_delete_file(CardTask *task);
void memcard_update_delete_file(CardTask *task);
void memcard_enter_create_tmp(CardTask *task);
void memcard_update_create_tmp(CardTask *task);
void memcard_enter_get_stat(CardTask *task);
void memcard_update_get_stat(CardTask *task);
void memcard_enter_save_tmp(CardTask *task);
void memcard_update_save_tmp(void *card_slot);
void memcard_enter_save_sector_tmp(CardTask *task);
void memcard_update_save_sector_tmp(CardTask *target);
void memcard_enter_save_header_tmp(CardTask *task);
void memcard_update_save_header_tmp(CardTask *target);
void memcard_enter_set_stat(CardTask *target);
void memcard_update_set_stat(CardTask *target);
void memcard_enter_delete_old(CardTask *target);
void memcard_update_delete_old(CardTask *target);
void memcard_enter_rename(CardTask *target);
void memcard_update_rename(CardTask *target);
void memcard_enter_check_free_last(CardTask *target);
void memcard_update_check_free_last(CardTask *target);
void memcard_enter_save_end(CardTask *card_slot);
void memcard_update_save_end(void);
void memcard_enter_noload_exit(CardTask *data);
void memcard_update_noload_exit(void);
void memcard_enter_noload_exit_nomsg(CardTask *self);
void memcard_update_noload_exit_nomsg(void);
void memcard_enter_format_end(CardTask *data);
void memcard_update_format_end(void);
void memcard_enter_load_file(void *task);
void memcard_update_load_file(void *task);
void memcard_enter_load_end(CardTask *card_slot);
void memcard_update_load_end(void);
void memcard_enter_nolist_exit(CardTask *state);
void memcard_update_nolist_exit(void);
uintptr_t memcard_enter_get_list(CardTask *card_slot);
void memcard_update_get_list(CardTask *obj);
void memcard_enter_get_list_nobar(CardTask *self);
void memcard_update_get_list_nobar(CardTask *state);
void memcard_enter_list_end(void *card_slot);
void memcard_update_list_end(void);
void memcard_enter_check_end(CardTask *obj);
void memcard_update_check_end(void);
void memcard_enter_delete_name(CardTask* obj);
void memcard_update_delete_name(CardTask* obj);
void memcard_enter_nodel_exit(CardTask* obj);
void memcard_update_nodel_exit(void);
void memcard_enter_delete_end(CardTask* obj);
void memcard_update_delete_end(void);
void memcard_enter_get_list_middle(void);
void memcard_update_get_list_middle(void *card_slot);
void memcard_enter_encoding(u8 *chan);
void memcard_update_encoding(void);
void memcard_enter_attribute(CardTask *obj);
void memcard_update_attribute(CardTask *object);
void memcard_start_save_mode(MemcardRequest *request, CardTask *object);
void memcard_update_save_mode(CardTask *a);
void memcard_start_save_sector_mode(MemcardRequest *request, CardTask *operation);
void memcard_update_save_sector_mode(CardTask *card_slot);
void memcard_start_load_mode(void *request, void *card_slot);
void memcard_update_load_mode(CardTask *card_slot);
void memcard_start_list_mode(MemcardRequest *request, CardTask *task);
void memcard_update_list_mode(void *card_slot);
void memcard_add_list_entry(CardTask *ctx, s32 file_type);
void memcard_start_list_and_load_mode(MemcardRequest *request, CardTask *task);
void memcard_update_list_and_load_mode(CardTask *ctx);
void memcard_start_delete_mode(MemcardRequest *request, CardTask *task);
void memcard_update_delete_mode(CardTask *card_slot);
void memcard_start_check_mode(MemcardRequest *request, CardTask *task);
void memcard_update_check_mode(void *card_slot);
void memcard_update(void);
void memcard_replace_text(char *destination, void *text, const char *placeholder, const char *replacement);
void memcard_draw_slot_select(void);
void memcard_draw_format_query(void);
void memcard_draw_overwrite_query(void);
void memcard_skew_callback(const FontDrawPacket *packet, FontVertex *vertex);
void memcard_draw_access_progress(void);
void memcard_draw(void);
u8 memcard_get_busy_slots(void);
u32 memcard_get_result(void);
s32 memcard_get_probe_result(u32 chan);
s32 memcard_has_succeeded(void);
void memcard_make_file_comment(s32 file_type, char *comment);
void memcard_set_game_comment(void *comment);
int memcard_is_writing(void);
int memcard_is_card_inserted(int index);
s32 memcard_is_card_available(s32 index);
s32 memcard_has_corrupt_file(void);
u32 memcard_has_error(void);
void memcard_forget_game_card(void);
int memcard_get_game_card_serial(s64 *serial);
u32 memcard_get_save_timestamp(void);
void memcard_toggle_font_encode(u8 unused);
int memcard_mount_and_check(s32 index);
void memcard_unmount(s32 index);
u32 memcard_find_existing_files(s32 card);
u8 memcard_read_space_info(s32 chan);
int memcard_read_last_slot_space_info(void);
void memcard_get_space_info(s32 file_type, u8 *out_exists, s32 *out_free_blocks, s32 *out_free_files);
s32 memcard_draw_space_warning(s32 index);
void memcard_draw_error(s32 idx, u8 mode, s32 type, u32 result);
void memcard_init_file_lists(void);
void memcard_free_file_lists(void);
void memcard_clear_file_list(s32 index);
void memcard_request_file_list(s32 index, s32 flags);
void memcard_sort_files_by_type(void *unused);
void memcard_draw_tab(s32 x, s32 y, s32 width, s32 height, GXColor *color);
void memcard_draw_frame_left(s32 x, s32 y, s32 width, s32 height, GXColor *color, s32 flip);
void memcard_draw_frame_right(s32 frame_x, s32 frame_y, s32 frame_width, s32 frame_height, GXColor *frame_color);
void memcard_draw_frame(s32 x, s32 y, s32 width, s32 height, u32 *tint);
void memcard_draw_rect(s32 x, s32 y, s32 width, s32 height, u32 *color, f32 z);
void memcard_draw_car_icon(s32 index, s32 cell, s32 mode, s32 x, s32 y, f32 scale_x, f32 scale_y, f32 z);
void memcard_draw_course_title(s32 course, s32 x, s32 y, f32 text_scale, f32 z);
void memcard_draw_course_name(s32 course, s32 x, s32 y, f32 text_scale, f32 z);
void memcard_draw_time(s32 min, s32 sec, s32 ms, s32 x, s32 y, f32 text_scale, f32 z);
void memcard_draw_scroll_bar(s32 x, s32 y, f32 z, f32 width, f32 height, f32 scroll_ratio, f32 visible_ratio);
void memcard_draw_mode_difficulty(u8 a, u8 b, s32 x, s32 y, f32 scale);
void memcard_draw_list_car_name(s32 a, s32 b, f32 value, s32 c, s32 d, s32 e, s32 f, s32 g, f32 unused);
void memcard_draw_detail_car_name(s32 x, s32 y, f32 value, u32 car_type, u32 is_custom, u32 body_id, u32 cockpit_id, u32 booster_id, f32 unused);
void memcard_start_file_save(MemcardFileMenu *menu, McFile *first, McFile *second);
void memcard_load_selected_file(MemcardFileMenu *menu, void *unused1, void *unused2);
void memcard_start_file_copy(MemcardFileMenu *menu, McFile *first, McFile *second);
void memcard_start_file_delete(MemcardFileMenu *object, McFile *data, void *unused2);
void memcard_finish_file_save(void *unused0, void *unused1, void *unused2);
void memcard_add_copied_file(void *menu, McFile *file, McFile *src);
void memcard_remove_file_entry(uintptr_t menu, McFile *file, void *unused2);
void *memcard_scale_texture(void *src, u32 w, u32 h, f32 scale);
void memcard_blit_texture(void *base0, u32 stride0, u32 dst_height, void *base1, u32 stride1, u32 height, u32 dst_x, u32 y);
void memcard_init_game_save(void);
s32 memcard_update_game_save(void);
void memcard_reset_game_data(void);
void memcard_apply_game_data(void);
u32 memcard_make_timestamp(void);
void memcard_store_race_settings(void);
void memcard_recover_tmp_file(void);
/* Card task states: indices into memcard_submode_enter_funcs and memcard_submode_update_funcs. */
enum {
    MEMCARD_SM_HALT,
    MEMCARD_SM_ERROR,
    MEMCARD_SM_NOSAVE_EXIT,
    MEMCARD_SM_MOUNT,
    MEMCARD_SM_CHECK,
    MEMCARD_SM_FORMAT_QUERY,
    MEMCARD_SM_FORMAT,
    MEMCARD_SM_GET_SERIAL,
    MEMCARD_SM_DELETE_TMP,
    MEMCARD_SM_CHECK_FREE,
    MEMCARD_SM_CHECK_EXIST,
    MEMCARD_SM_OVERWRITE_QUERY,
    MEMCARD_SM_DELETE_FILE,
    MEMCARD_SM_CREATE_TMP,
    MEMCARD_SM_GET_STAT,
    MEMCARD_SM_SAVE_TMP,
    MEMCARD_SM_SET_STAT,
    MEMCARD_SM_DELETE_OLD,
    MEMCARD_SM_RENAME,
    MEMCARD_SM_CHECK_FREE_LAST,
    MEMCARD_SM_SAVE_END,
    MEMCARD_SM_NOLOAD_EXIT,
    MEMCARD_SM_FORMAT_END,
    MEMCARD_SM_LOAD_FILE,
    MEMCARD_SM_LOAD_END,
    MEMCARD_SM_GET_LIST,
    MEMCARD_SM_LIST_END,
    MEMCARD_SM_NOLIST_EXIT,
    MEMCARD_SM_DELETE_NAME,
    MEMCARD_SM_DELETE_END,
    MEMCARD_SM_NODEL_EXIT,
    MEMCARD_SM_NOFILE_CHECKFREE,
    MEMCARD_SM_NOLOAD_EXIT_NOMSG,
    MEMCARD_SM_GET_LIST_MIDDLE,
    MEMCARD_SM_CHECK_END,
    MEMCARD_SM_GET_LIST_NOBAR,
    MEMCARD_SM_SAVE_SECTOR_TMP,
    MEMCARD_SM_SAVE_HEADER_TMP,
    MEMCARD_SM_ENCODING,
    MEMCARD_SM_ATTRIBUTE,
    MEMCARD_SM_NONE = 0xFF
};


/* TU M data objects (mkdefs.py) */
static const MemcardFileType memcard_file_types[6] = {
    { "f_zero_debug", 0, VERSION_SELECT("sys_e.bin", "sys_e.bin", "sys.bin"), 0, 0, 0x03, MC_RAW(0x50), 4, -1, -1 },
    { "f_zero", 1, VERSION_SELECT("sys_e.bin", "sys_e.bin", "sys.bin"), 0, 0, 0x0B, MC_RAW(0x4F), 0x59E0, -1, -1 },
    { "fzg", 2, VERSION_SELECT("gho_e.bin", "gho_e.bin", "gho.bin"), 0, 0, 0x01, MC_RAW(0x53), 0, -1, -1 },
    { "fzc", 3, VERSION_SELECT("gar_e.bin", "gar_e.bin", "gar.bin"), 0, 0, 0x01, VERSION_SELECT(0x54, 0x59, MC_ROW_JPN(0x54)), 0x20700, -1, -1 },
    { "fze", 4, VERSION_SELECT("emb_e.bin", "emb_e.bin", "emb.bin"), 0, 0, 0x01, MC_RAW(0x52), 0, -1, -1 },
    { "fzr", 5, VERSION_SELECT("rep_e.bin", "rep_e.bin", "rep.bin"), 0, 0, VERSION_SELECT(0x04, 0x04, 0x03), MC_RAW(0x51), 0, -1, -1 },
};
/* set while list-and-load has exchanged its two buffers */
static u8 memcard_buffers_swapped = 0;
/* Unknown retail object: 4 unread bytes */
static u32 memcard_unused_u32 = 0;
static CardTask memcard_slots[2];
static u32 memcard_draw_count;
s32 memcard_enabled;
static CardTask memcard_pending_request;
static u8 memcard_pad_port;
static u8 memcard_last_slot;
static u8 memcard_slot_cursor;
static s32 memcard_last_result;
static u8 memcard_succeeded;
static u8 memcard_corrupt_file;
static s32 memcard_file_menu_wave_frames;
SaveRaceSelect *memcard_race_settings;
/* 32-byte aligned like memcard_files: the card transfer buffer at +0x55C2 is handed to CARD */
SaveData memcard_game_data __attribute__((aligned(32)));
static s32 memcard_shown_message_rows[2];
static u8 memcard_saving_file_name[0x40];
static volatile u8 memcard_slot_answer; /* fzgx-allow: S2 retail reloads it after a store to another variable */
static u8 memcard_pad_pressed;
static s8 memcard_game_slot;
s32 memcard_sector_reading;
static u8 memcard_progress_sounds;
static s32 memcard_access_fade_timer;
static s32 memcard_slot_select_slide_timer;
static s32 memcard_format_query_slide_timer;
static s32 memcard_overwrite_query_slide_timer;
static s32 memcard_access_slide_timer[3];
static s32 memcard_space_warning_frame;
static u8 memcard_space_warning_opening;
static u8 memcard_space_slot;
static u32 memcard_existing_files[2];
static s32 memcard_needed_blocks[2][6];
/* 32-byte aligned (retail leaves 12 bytes after memcard_needed_blocks): CARD transfers need 32-byte aligned buffers */
McFile memcard_files[2][128] __attribute__((aligned(32)));
static void *memcard_menu_buffer;
/* MWCC lays out unreferenced .bss objects in reverse definition order. */
u32 debug_save_buffer __attribute__((aligned(32)));
u32 debug_save_last[8] __attribute__((aligned(32)));
static u64 memcard_menu_slot_serials[2];
static u8 memcard_file_menu_space_warning;
static McFileKey memcard_file_keys[2][127];
static u8 memcard_delete_cursor;
static u32 memcard_saved_file_time;
static char memcard_saved_file_name[0x20];
static u32 memcard_saved_file_type;
static u32 memcard_saved_file_size;
/* accepted shortcut: only byte 0 is read or written; the next object starts 8 bytes on (Unknown retail object) */
static u8 memcard_game_save_started[8];
static u8 memcard_game_save_warning_shown;
static u32 memcard_game_save_delay_frames;
/* accepted shortcut: only byte 0 is read or written; the rest of the extent to the TU end is unread (Unknown retail object) */
static u8 memcard_game_save_cancelled[84];
static u32 memcard_unused_u32_04040400 = 67371008;
static char memcard_replay_event_str_overtake[12] = "OVERTAKE";
static char memcard_replay_event_str_jump[8] = "JUMP";
static char memcard_replay_event_str_enemyhit[12] = "ENEMYHIT";
static char memcard_replay_event_str_wallhit[8] = "WALLHIT";
static char memcard_replay_event_str_sidebyside[12] = "SIDEBYSIDE";
static char memcard_replay_event_str_start[8] = "START";
static char memcard_replay_event_str_goal[8] = "GOAL";
static char memcard_replay_event_str_lap[4] = "LAP";
static char *memcard_replay_event_names[8] = {memcard_replay_event_str_overtake, memcard_replay_event_str_jump, memcard_replay_event_str_enemyhit, memcard_replay_event_str_wallhit, memcard_replay_event_str_sidebyside, memcard_replay_event_str_start, memcard_replay_event_str_goal, memcard_replay_event_str_lap};
#if VERSION != VERSION_JPN
static char memcard_path_emb_e_bin[20] = "./memcard/emb_e.bin";
#endif
#if VERSION == VERSION_PAL
static char memcard_path_emb_g_bin[] = "./memcard/emb_g.bin";
static char memcard_path_emb_f_bin[] = "./memcard/emb_f.bin";
static char memcard_path_emb_s_bin[] = "./memcard/emb_s.bin";
static char memcard_path_emb_i_bin[] = "./memcard/emb_i.bin";
#endif
static char memcard_path_emb_bin[20] = "./memcard/emb.bin";
#if VERSION == VERSION_JPN
static char *memcard_emblem_file_paths[6] = {
    memcard_path_emb_bin, memcard_path_emb_bin, memcard_path_emb_bin, memcard_path_emb_bin, memcard_path_emb_bin, memcard_path_emb_bin,
};
#else
static char *memcard_emblem_file_paths[6] = {memcard_path_emb_e_bin, VERSION_SELECT(memcard_path_emb_e_bin, memcard_path_emb_g_bin, memcard_path_emb_e_bin), VERSION_SELECT(memcard_path_emb_e_bin, memcard_path_emb_f_bin, memcard_path_emb_e_bin), VERSION_SELECT(memcard_path_emb_e_bin, memcard_path_emb_s_bin, memcard_path_emb_e_bin), VERSION_SELECT(memcard_path_emb_e_bin, memcard_path_emb_i_bin, memcard_path_emb_e_bin), memcard_path_emb_bin};
#endif
#if VERSION != VERSION_JPN
static char memcard_path_gho_e_bin[20] = "./memcard/gho_e.bin";
#endif
#if VERSION == VERSION_PAL
static char memcard_path_gho_g_bin[] = "./memcard/gho_g.bin";
static char memcard_path_gho_f_bin[] = "./memcard/gho_f.bin";
static char memcard_path_gho_s_bin[] = "./memcard/gho_s.bin";
static char memcard_path_gho_i_bin[] = "./memcard/gho_i.bin";
#endif
static char memcard_path_gho_bin[20] = "./memcard/gho.bin";
#if VERSION == VERSION_JPN
static char *memcard_ghost_file_paths[6] = {
    memcard_path_gho_bin, memcard_path_gho_bin, memcard_path_gho_bin, memcard_path_gho_bin, memcard_path_gho_bin, memcard_path_gho_bin,
};
#else
static char *memcard_ghost_file_paths[6] = {memcard_path_gho_e_bin, VERSION_SELECT(memcard_path_gho_e_bin, memcard_path_gho_g_bin, memcard_path_gho_e_bin), VERSION_SELECT(memcard_path_gho_e_bin, memcard_path_gho_f_bin, memcard_path_gho_e_bin), VERSION_SELECT(memcard_path_gho_e_bin, memcard_path_gho_s_bin, memcard_path_gho_e_bin), VERSION_SELECT(memcard_path_gho_e_bin, memcard_path_gho_i_bin, memcard_path_gho_e_bin), memcard_path_gho_bin};
#endif
#if VERSION != VERSION_JPN
static char memcard_path_rep_e_bin[20] = "./memcard/rep_e.bin";
#endif
#if VERSION == VERSION_PAL
static char memcard_path_rep_g_bin[] = "./memcard/rep_g.bin";
static char memcard_path_rep_f_bin[] = "./memcard/rep_f.bin";
static char memcard_path_rep_s_bin[] = "./memcard/rep_s.bin";
static char memcard_path_rep_i_bin[] = "./memcard/rep_i.bin";
#endif
static char memcard_path_rep_bin[20] = "./memcard/rep.bin";
#if VERSION == VERSION_JPN
static char *memcard_replay_file_paths[6] = {
    memcard_path_rep_bin, memcard_path_rep_bin, memcard_path_rep_bin, memcard_path_rep_bin, memcard_path_rep_bin, memcard_path_rep_bin,
};
#else
static char *memcard_replay_file_paths[6] = {memcard_path_rep_e_bin, VERSION_SELECT(memcard_path_rep_e_bin, memcard_path_rep_g_bin, memcard_path_rep_e_bin), VERSION_SELECT(memcard_path_rep_e_bin, memcard_path_rep_f_bin, memcard_path_rep_e_bin), VERSION_SELECT(memcard_path_rep_e_bin, memcard_path_rep_s_bin, memcard_path_rep_e_bin), VERSION_SELECT(memcard_path_rep_e_bin, memcard_path_rep_i_bin, memcard_path_rep_e_bin), memcard_path_rep_bin};
#endif
#if VERSION == VERSION_JPN
/* Unknown retail object: the Japanese executable keeps this caption table, and nothing in it reads the table */
static char *memcard_unread_jpn_captions[4][6] = {
    {"SAVE", "", "", "", "", "\203Z\201[\203u"},
    {"LOAD", "", "", "", "", "\203\215\201[\203h"},
    {"COPY", "", "", "", "", "\203R\203s\201["},
    {"DEL", "", "", "", "", "\202\257 \202\267"},
};
#endif
static char memcard_caption_nocard[VERSION_SELECT(80, 80, 36)] = VERSION_SELECT("A Memory Card is not inserted in SLOT.\nPlease properly insert a Memory Card.", "A Memory Card is not inserted in SLOT.\nPlease properly insert a Memory Card.", "There is no Memory Card in SLOT. ");
static char memcard_caption_nocard_ger[] = VERSION_SELECT("NOCARD GER", "Es ist keine Memory Card (Speicherkarte)\nin SLOT eingesteckt. Bitte\nstecke eine Memory Card\n (Speicherkarte) in SLOT ein.", "NOCARD GER");
static char memcard_caption_nocard_fra[] = VERSION_SELECT("NOCARD FRA", "Aucune Memory Card (carte m\351moire)\n n'est d\351tect\351e. Veuillez ins\351rer\n une Memory Card (carte m\351moire).", "NOCARD FRA");
static char memcard_caption_nocard_spa[] = VERSION_SELECT("NOCARD SPA", "No se ha detectado ninguna Memory Card\n (tarjeta de memoria). Inserta una Memory Card.", "NOCARD SPA");
static char memcard_caption_nocard_ita[] = VERSION_SELECT("NOCARD ITA", "Nello Slot A non \350 inserita\nalcuna Memory Card (Scheda Memoria). Inserisci una\nMemory Card (Scheda Memoria).", "NOCARD ITA");
static char memcard_caption_nocard_jpn[108] = "SLOT\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\314\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_wrongdevice[VERSION_SELECT(68, 68, 68)] = VERSION_SELECT("The device in SLOT is not supported.\nPlease insert a Memory Card.", "The device in SLOT is not supported.\nPlease insert a Memory Card.", "The device in SLOT is not supported. \nReplace with a Memory Card. ");
static char memcard_caption_wrongdevice_ger[] = VERSION_SELECT("WRONGDEVICE GER", "Das Objekt in SLOT wird nicht als\nMemory Card (Speicherkarte) anerkannt.\nBitte stecke eine Memory Card ein.", "WRONGDEVICE GER");
static char memcard_caption_wrongdevice_fra[] = VERSION_SELECT("WRONGDEVICE FRA", "L'objet ins\351r\351 dans le SLOT n'est pas valide.\nRemplacez-le par une Memory Card (carte m\351moire).", "WRONGDEVICE FRA");
static char memcard_caption_wrongdevice_spa[] = VERSION_SELECT("WRONGDEVICE SPA", "El objeto insertado en la SLOT no es v\341lido.\nInserta una Memory Card (tarjeta de memoria).", "WRONGDEVICE SPA");
static char memcard_caption_wrongdevice_ita[] = VERSION_SELECT("WRONGDEVICE ITA", "L'oggetto presente nello SLOT non \350 idoneo.\nInserisci una Memory Card (Scheda Memoria) idonea.", "WRONGDEVICE ITA");
static char memcard_caption_wrongdevice_jpn[96] = "SLOT\202\311\202\315\n\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_fatal[VERSION_SELECT(112, 112, 124)] = VERSION_SELECT("A fatal error has occured.\nTurn the power off and refer to the Nintendo GameCube\nhardware manual for details. ", "A fatal error has occured.\nTurn the power off and refer to the Nintendo GameCube\nhardware manual for details. ", "An error has occurred. \n\nTurn the power off and refer to the\nNintendo GameCube Instruction Booklet\nfor more information. ");
static char memcard_caption_fatal_ger[12] = "FATAL GER";
static char memcard_caption_fatal_fra[12] = "FATAL FRA";
static char memcard_caption_fatal_spa[12] = "FATAL SPA";
static char memcard_caption_fatal_ita[12] = "FATAL ITA";
static char memcard_caption_fatal_jpn[232] = "\222v[\202\277]\226\275[\202\337\202\242]\223I[\202\304\202\253]\202\310\203G\203\211\201[\202\252\213N[\202\250]\202\261\202\350\202\334\202\265\202\275\201B\n\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203p\203\217\201[\203{\203^\203\223\202\360\211\237[\202\250]\202\265\202\304\n\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\360\202n\202e\202e\202\311\202\265\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\216\346[\202\306]\202\350\210\265[\202\240\202\302\202\251]\202\242\220\340[\202\271\202\302]\226\276[\202\337\202\242]\217\221[\202\265\202\345]\202\314\n\216w[\202\265]\216\246[\202\266]\202\311\217][\202\265\202\275\202\252]\202\301\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_version[VERSION_SELECT(88, 88, 16)] = VERSION_SELECT("This data version is incorrect.\nSave game data again in the Game Data menu in Options. ", "This data version is incorrect.\nSave game data again in the Game Data menu in Options. ", "Version Error. ");
static char memcard_caption_version_ger[12] = "VERSION GER";
static char memcard_caption_version_fra[12] = "VERSION FRA";
static char memcard_caption_version_spa[12] = "VERSION SPA";
static char memcard_caption_version_ita[12] = "VERSION ITA";
static char memcard_caption_version_jpn[104] = "\203f\201[\203^\202\314\203o\201[\203W\203\207\203\223\202\252\210\341[\202\277\202\252]\202\242\202\334\202\267\201B\n\203I\203v\203V\203\207\203\223\202\314\203Q\201[\203\200\203f\201[\203^\202\305\n\203f\201[\203^\202\360\203Z\201[\203u\202\265\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_load_retry[] = VERSION_SELECT("\203\237 \201c Continue without loading\n  \203\262 \201c Try again ", "\203\237 \201c Continue without loading\n \203\262 \201c Try again ", "\203\237 \201c Continue without loading\n\203\262 \201c Retry");
static char memcard_caption_load_retry_ger[] = VERSION_SELECT("CAPTION_LOAD_RETRY GER", "\203\237-Knopf: Ohne Laden fortfahren\n\203\262-Knopf: Wiederholen", "CAPTION_LOAD_RETRY GER");
static char memcard_caption_load_retry_fra[] = VERSION_SELECT("CAPTION_LOAD_RETRY FRA", "\203\237: Continuer sans charger\n\203\262: R\351essayer", "CAPTION_LOAD_RETRY FRA");
static char memcard_caption_load_retry_spa[] = VERSION_SELECT("CAPTION_LOAD_RETRY SPA", "\203\237: continuar sin cargar el archivo\n\203\262: volver a intentarlo", "CAPTION_LOAD_RETRY SPA");
static char memcard_caption_load_retry_ita[] = VERSION_SELECT("CAPTION_LOAD_RETRY ITA", "\203\237: Prosegui senza caricare\n\203\262: Riprova", "CAPTION_LOAD_RETRY ITA");
static char memcard_caption_load_retry_jpn[40] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char memcard_caption_save_retry[VERSION_SELECT(48, 48, 44)] = VERSION_SELECT("\203\237 \201c Continue without saving\n\203\262 \201c Try again ", "\203\237 \201c Continue without saving\n\203\262 \201c Try again ", "\203\237 \201c Continue without saving\n\203\262 \201c Retry");
static char memcard_caption_save_retry_ger[] = VERSION_SELECT("CAPTION_SAVE_RETRY GER", "\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen", "CAPTION_SAVE_RETRY GER");
static char memcard_caption_save_retry_fra[] = VERSION_SELECT("CAPTION_SAVE_RETRY FRA", "\203\237: Continuer sans sauvegarder\n\203\262: R\351essayer", "CAPTION_SAVE_RETRY FRA");
static char memcard_caption_save_retry_spa[] = VERSION_SELECT("CAPTION_SAVE_RETRY SPA", "\203\237: continuar sin guardar\n\203\262: volver a intentarlo", "CAPTION_SAVE_RETRY SPA");
static char memcard_caption_save_retry_ita[] = VERSION_SELECT("CAPTION_SAVE_RETRY ITA", "\203\237: Prosegui senza salvare\n\203\262: Riprova", "CAPTION_SAVE_RETRY ITA");
static char memcard_caption_save_retry_jpn[40] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char memcard_caption_list_retry[VERSION_SELECT(48, 48, 48)] = VERSION_SELECT("\203\237 \201c Continue without saving\n\203\262 \201c Try again", "\203\237 \201c Continue without saving\n\203\262 \201c Try again", "\203\237 \201c Quit without reading the list\n\203\262 \201c Retry");
static char memcard_caption_list_retry_ger[] = VERSION_SELECT("CAPTION_LIST_RETRY GER", "\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen", "CAPTION_LIST_RETRY GER");
static char memcard_caption_list_retry_fra[] = VERSION_SELECT("CAPTION_LIST_RETRY FRA", "\203\237: Continuer sans sauvegarder\n\203\262: R\351essayer", "CAPTION_LIST_RETRY FRA");
static char memcard_caption_list_retry_spa[] = VERSION_SELECT("CAPTION_LIST_RETRY SPA", "\203\237: continuar sin guardar\n\203\262: volver a intentarlo", "CAPTION_LIST_RETRY SPA");
static char memcard_caption_list_retry_ita[] = VERSION_SELECT("CAPTION_LIST_RETRY ITA", "\203\237: Prosegui senza salvare\n\203\262: Riprova", "CAPTION_LIST_RETRY ITA");
static char memcard_caption_list_retry_jpn[48] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char memcard_caption_delete_retry[VERSION_SELECT(48, 48, 44)] = VERSION_SELECT("\203\237 \201c Continue without erasing\n\203\262 \201c Try again ", "\203\237 \201c Continue without erasing\n\203\262 \201c Try again ", "\203\237 \201c Continue without deleting\n\203\262 \201c Retry");
static char memcard_caption_delete_retry_ger[] = VERSION_SELECT("CAPTION_DELETE_RETRY GER", "\203\237-Knopf: Ohne L\366schen fortfahren\n \203\262-Knopf: Wiederholen ", "CAPTION_DELETE_RETRY GER");
static char memcard_caption_delete_retry_fra[] = VERSION_SELECT("CAPTION_DELETE_RETRY FRA", "\203\237: Continuer sans effacer\n\203\262: R\351essayer", "CAPTION_DELETE_RETRY FRA");
static char memcard_caption_delete_retry_spa[] = VERSION_SELECT("CAPTION_DELETE_RETRY SPA", "\203\237: continuar sin borrar\n\203\262: volver a intentarlo", "CAPTION_DELETE_RETRY SPA");
static char memcard_caption_delete_retry_ita[] = VERSION_SELECT("CAPTION_DELETE_RETRY ITA", "\203\237: Prosegui senza cancellare\n \203\262: Riprova", "CAPTION_DELETE_RETRY ITA");
static char memcard_caption_delete_retry_jpn[40] = "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char memcard_caption_check_retry[VERSION_SELECT(52, 52, 44)] = VERSION_SELECT("\203\237 \201c Continue without checking\n\203\262 \201c Try again ", "\203\237 \201c Continue without checking\n\203\262 \201c Try again ", "\203\237 \201c Continue without checking\n\203\262 \201c Retry");
static char memcard_caption_check_retry_ger[28] = "CAPTION_DELETE_RETRY GER";
static char memcard_caption_check_retry_fra[28] = "CAPTION_DELETE_RETRY FRA";
static char memcard_caption_check_retry_spa[28] = "CAPTION_DELETE_RETRY SPA";
static char memcard_caption_check_retry_ita[28] = "CAPTION_DELETE_RETRY ITA";
static char memcard_caption_check_retry_jpn[44] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char memcard_caption_load_retry_choice[VERSION_SELECT(68, 68, 64)] = VERSION_SELECT("\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without loading\n\203\262 \201c Retry\n\203\264 \201c Choose a Slot");
static char memcard_caption_load_retry_choice_ger[] = VERSION_SELECT("CAPTION_LOAD_RETRY_CHOICE GER", "\203\237-Knopf: Ohne Laden fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Steckplatz w\344hlen", "CAPTION_LOAD_RETRY_CHOICE GER");
static char memcard_caption_load_retry_choice_fra[] = VERSION_SELECT("CAPTION_LOAD_RETRY_CHOICE FRA", "\203\237: Continuer sans charger\n\203\262: R\351essayer\n\203\264: Choisir le Slot", "CAPTION_LOAD_RETRY_CHOICE FRA");
static char memcard_caption_load_retry_choice_spa[] = VERSION_SELECT("CAPTION_LOAD_RETRY_CHOICE SPA", "\203\237: continuar sin cargar el archivo\n\203\262: volver a intentarlo\n\203\264: elegir ranura", "CAPTION_LOAD_RETRY_CHOICE SPA");
static char memcard_caption_load_retry_choice_ita[] = VERSION_SELECT("CAPTION_LOAD_RETRY_CHOICE ITA", "\203\237: Prosegui senza caricare\n\203\262: Riprova\n\203\264: Scegli Slot", "CAPTION_LOAD_RETRY_CHOICE ITA");
static char memcard_caption_load_retry_choice_jpn[68] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_save_retry_choice[VERSION_SELECT(68, 68, 64)] = VERSION_SELECT("\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without saving\n\203\262 \201c Retry\n\203\264 \201c Choose a Slot");
static char memcard_caption_save_retry_choice_ger[] = VERSION_SELECT("CAPTION_SAVE_RETRY_CHOICE GER", "\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Steckplatz w\344hlen", "CAPTION_SAVE_RETRY_CHOICE GER");
static char memcard_caption_save_retry_choice_fra[] = VERSION_SELECT("CAPTION_SAVE_RETRY_CHOICE FRA", "\203\237: Continuer sans sauvegarder\n\203\262: R\351essayer\n\203\264: Choisir le Slot", "CAPTION_SAVE_RETRY_CHOICE FRA");
static char memcard_caption_save_retry_choice_spa[] = VERSION_SELECT("CAPTION_SAVE_RETRY_CHOICE SPA", "\203\237: continuar sin guardar\n\203\262: volver a intentarlo\n\203\264: elegir ranura", "CAPTION_SAVE_RETRY_CHOICE SPA");
static char memcard_caption_save_retry_choice_ita[] = VERSION_SELECT("CAPTION_SAVE_RETRY_CHOICE ITA", "\203\237: Prosegui senza salvare\n\203\262: Riprova\n\203\264: Scegli Slot", "CAPTION_SAVE_RETRY_CHOICE ITA");
static char memcard_caption_save_retry_choice_jpn[68] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_list_retry_choice[VERSION_SELECT(48, 48, 48)] = VERSION_SELECT("\203\237 \201c Continue without saving\n\203\262 \201c Try again ", "\203\237 \201c Continue without saving\n\203\262 \201c Try again ", "\203\237 \201c Quit without reading the list\n\203\262 \201c Retry");
static char memcard_caption_list_retry_choice_ger[] = VERSION_SELECT("CAPTION_LIST_RETRY_CHOICE GER", "\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Steckplatz w\344hlen", "CAPTION_LIST_RETRY_CHOICE GER");
static char memcard_caption_list_retry_choice_fra[] = VERSION_SELECT("CAPTION_LIST_RETRY_CHOICE FRA", "\203\237: Continuer sans sauvegarder\n\203\262: R\351essayer\n\203\264: Choisir le Slot", "CAPTION_LIST_RETRY_CHOICE FRA");
static char memcard_caption_list_retry_choice_spa[] = VERSION_SELECT("CAPTION_LIST_RETRY_CHOICE SPA", "\203\237: continuar sin guardar\n\203\262: volver a intentarlo\n\203\264: elegir ranura", "CAPTION_LIST_RETRY_CHOICE SPA");
static char memcard_caption_list_retry_choice_ita[] = VERSION_SELECT("CAPTION_LIST_RETRY_CHOICE ITA", "\203\237: Prosegui senza salvare\n\203\262: Riprova\n\203\264: Scegli Slot", "CAPTION_LIST_RETRY_CHOICE ITA");
static char memcard_caption_list_retry_choice_jpn[48] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C";
static char memcard_caption_delete_retry_choice[VERSION_SELECT(68, 68, 64)] = VERSION_SELECT("\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without deleting\n\203\262 \201c Retry\n\203\264 \201c Choose a Slot");
static char memcard_caption_delete_retry_choice_ger[] = VERSION_SELECT("CAPTION_DELETE_RETRY_CHOICE GER", "\203\237-Knopf: Ohne L\366schen fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Steckplatz w\344hlen", "CAPTION_DELETE_RETRY_CHOICE GER");
static char memcard_caption_delete_retry_choice_fra[] = VERSION_SELECT("CAPTION_DELETE_RETRY_CHOICE FRA", "\203\237: Continuer sans effacer\n\203\262: R\351essayer\n\203\264: Choisir le Slot", "CAPTION_DELETE_RETRY_CHOICE FRA");
static char memcard_caption_delete_retry_choice_spa[] = VERSION_SELECT("CAPTION_DELETE_RETRY_CHOICE SPA", "\203\237: continuar sin borrar\n\203\262: volver a intentarlo\n\203\264: elegir ranura", "CAPTION_DELETE_RETRY_CHOICE SPA");
static char memcard_caption_delete_retry_choice_ita[] = VERSION_SELECT("CAPTION_DELETE_RETRY_CHOICE ITA", "\203\237: Prosegui senza cancellare\n\203\262: Riprova\n\203\264: Scegli Slot", "CAPTION_DELETE_RETRY_CHOICE ITA");
static char memcard_caption_delete_retry_choice_jpn[68] = "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_check_retry_choice[VERSION_SELECT(68, 68, 64)] = VERSION_SELECT("\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ", "\203\237 \201c Continue without checking\n\203\262 \201c Retry\n\203\264 \201c Choose a Slot");
static char memcard_caption_check_retry_choice_ger[32] = "CAPTION_DELETE_RETRY_CHOICE GER";
static char memcard_caption_check_retry_choice_fra[32] = "CAPTION_DELETE_RETRY_CHOICE FRA";
static char memcard_caption_check_retry_choice_spa[32] = "CAPTION_DELETE_RETRY_CHOICE SPA";
static char memcard_caption_check_retry_choice_ita[32] = "CAPTION_DELETE_RETRY_CHOICE ITA";
static char memcard_caption_check_retry_choice_jpn[68] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_press_a[VERSION_SELECT(32, 32, 20)] = VERSION_SELECT("Please press the \203\237 Button. ", "Please press the \203\237 Button. ", "Please press \203\237. ");
static char memcard_caption_press_a_ger[] = VERSION_SELECT("CAPTION_A GER", "\203\237-Knopf dr\374cken.", "CAPTION_A GER");
static char memcard_caption_press_a_fra[] = VERSION_SELECT("CAPTION_A FRA", "Appuyez sur \203\237.", "CAPTION_A FRA");
static char memcard_caption_press_a_spa[] = VERSION_SELECT("CAPTION_A SPA", "Pulsa \203\237.", "CAPTION_A SPA");
static char memcard_caption_press_a_ita[] = VERSION_SELECT("CAPTION_A ITA", "Premi \203\237.", "CAPTION_A ITA");
static char memcard_caption_press_a_jpn[28] = "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_delete_file[VERSION_SELECT(20, 20, 16)] = VERSION_SELECT("\203\237 \201c Delete file", "\203\237 \201c Delete file", "\203\237 \201c Delete. ");
static char memcard_caption_delete_file_ger[] = VERSION_SELECT("CAPTION_A GER", "\203\237-Knopf: L\366schen", "CAPTION_A GER");
static char memcard_caption_delete_file_fra[] = VERSION_SELECT("CAPTION_A FRA", "\203\237: Effacer", "CAPTION_A FRA");
static char memcard_caption_delete_file_spa[] = VERSION_SELECT("CAPTION_A SPA", "\203\237: borrar", "CAPTION_A SPA");
static char memcard_caption_delete_file_ita[] = VERSION_SELECT("CAPTION_A ITA", "\203\237: Cancella", "CAPTION_A ITA");
static char memcard_caption_delete_file_jpn[16] = "\203\237\201c\217\301[\202\257]\202\267";
static char memcard_caption_load_choice[VERSION_SELECT(52, 52, 52)] = VERSION_SELECT("\203\237 \201c Continue without loading\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without loading\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without loading\n\203\264 \201c Choose a Slot");
static char memcard_caption_load_choice_ger[] = VERSION_SELECT("CAPTION_LOAD_CHOICE GER", "\203\237-Knopf: Ohne Laden fortfahren\n \203\264-Knopf: Steckplatz w\344hlen", "CAPTION_LOAD_CHOICE GER");
static char memcard_caption_load_choice_fra[] = VERSION_SELECT("CAPTION_LOAD_CHOICE FRA", "\203\237: Continuer sans charger\n\203\264: Choisir le Slot", "CAPTION_LOAD_CHOICE FRA");
static char memcard_caption_load_choice_spa[] = VERSION_SELECT("CAPTION_LOAD_CHOICE SPA", "\203\237: continuar sin cargar el archivo\n\203\264: elegir ranura", "CAPTION_LOAD_CHOICE SPA");
static char memcard_caption_load_choice_ita[] = VERSION_SELECT("CAPTION_LOAD_CHOICE ITA", "\203\237: Prosegui senza caricare\n\203\264: Scegli Slot", "CAPTION_LOAD_CHOICE ITA");
static char memcard_caption_load_choice_jpn[52] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_save_choice[VERSION_SELECT(52, 52, 52)] = VERSION_SELECT("\203\237 \201c Continue without saving\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without saving\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without saving\n\203\264 \201c Choose a Slot");
static char memcard_caption_save_choice_ger[] = VERSION_SELECT("CAPTION_SAVE_CHOICE GER", "\203\237-Knopf: Ohne Speichern fortfahren\n \203\264-Knopf: Steckplatz w\344hlen", "CAPTION_SAVE_CHOICE GER");
static char memcard_caption_save_choice_fra[] = VERSION_SELECT("CAPTION_SAVE_CHOICE FRA", "\203\237: Continuer sans sauvegarder\n\203\264: Choisir le Slot", "CAPTION_SAVE_CHOICE FRA");
static char memcard_caption_save_choice_spa[] = VERSION_SELECT("CAPTION_SAVE_CHOICE SPA", "\203\237: continuar sin guardar\n\203\264: elegir ranura", "CAPTION_SAVE_CHOICE SPA");
static char memcard_caption_save_choice_ita[] = VERSION_SELECT("CAPTION_SAVE_CHOICE ITA", "\203\237: Prosegui senza salvare\n\203\264: Scegli Slot", "CAPTION_SAVE_CHOICE ITA");
static char memcard_caption_save_choice_jpn[52] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_list_choice[VERSION_SELECT(32, 32, 36)] = VERSION_SELECT("\203\237 \201c Continue without saving", "\203\237 \201c Continue without saving", "\203\237 \201c Quit without reading the list");
static char memcard_caption_list_choice_ger[] = VERSION_SELECT("CAPTION_LIST_CHOICE GER", "\203\237-Knopf: Ohne Speichern fortfahren", "CAPTION_LIST_CHOICE GER");
static char memcard_caption_list_choice_fra[] = VERSION_SELECT("CAPTION_LIST_CHOICE FRA", "\203\237: Continuer sans sauvegarder", "CAPTION_LIST_CHOICE FRA");
static char memcard_caption_list_choice_spa[] = VERSION_SELECT("CAPTION_LIST_CHOICE SPA", "\203\237: continuar sin guardar", "CAPTION_LIST_CHOICE SPA");
static char memcard_caption_list_choice_ita[] = VERSION_SELECT("CAPTION_LIST_CHOICE ITA", "\203\237: Prosegui senza salvare", "CAPTION_LIST_CHOICE ITA");
static char memcard_caption_list_choice_jpn[36] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351";
static char memcard_caption_delete_choice[VERSION_SELECT(52, 52, 52)] = VERSION_SELECT("\203\237 \201c Continue without erasing\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without erasing\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without deleting\n\203\264 \201c Choose a Slot");
static char memcard_caption_delete_choice_ger[] = VERSION_SELECT("CAPTION_DELETE_CHOICE GER", "\203\237-Knopf: Ohne L\366schen fortfahren\n \203\264-Knopf: Steckplatz w\344hlen", "CAPTION_DELETE_CHOICE GER");
static char memcard_caption_delete_choice_fra[] = VERSION_SELECT("CAPTION_DELETE_CHOICE FRA", "\203\237: Continuer sans effacer\n\203\264: Choisir le Slot", "CAPTION_DELETE_CHOICE FRA");
static char memcard_caption_delete_choice_spa[] = VERSION_SELECT("CAPTION_DELETE_CHOICE SPA", "\203\237: continuar sin borrar\n\203\264: elegir ranura", "CAPTION_DELETE_CHOICE SPA");
static char memcard_caption_delete_choice_ita[] = VERSION_SELECT("CAPTION_DELETE_CHOICE ITA", "\203\237: Prosegui senza cancellare\n\203\264: Scegli Slot", "CAPTION_DELETE_CHOICE ITA");
static char memcard_caption_delete_choice_jpn[48] = "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_check_choice[VERSION_SELECT(56, 56, 52)] = VERSION_SELECT("\203\237 \201c Continue without checking\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without checking\n\203\264 \201c Choose a Slot ", "\203\237 \201c Continue without checking\n\203\264 \201c Choose a Slot");
static char memcard_caption_check_choice_ger[28] = "CAPTION_DELETE_CHOICE GER";
static char memcard_caption_check_choice_fra[28] = "CAPTION_DELETE_CHOICE FRA";
static char memcard_caption_check_choice_spa[28] = "CAPTION_DELETE_CHOICE SPA";
static char memcard_caption_check_choice_ita[28] = "CAPTION_DELETE_CHOICE ITA";
static char memcard_caption_check_choice_jpn[56] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char memcard_caption_load_retry_format[VERSION_SELECT(64, 64, 56)] = VERSION_SELECT("\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without loading\n\203\262 \201c Retry\n\203\264 \201c Format");
static char memcard_caption_load_retry_format_ger[] = VERSION_SELECT("CAPTION_LOAD_RETRY_FORMAT GER", "\203\237-Knopf: Ohne Laden fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Formatieren", "CAPTION_LOAD_RETRY_FORMAT GER");
static char memcard_caption_load_retry_format_fra[] = VERSION_SELECT("CAPTION_LOAD_RETRY_FORMAT FRA", "\203\237: Continuer sans charger\n\203\262: R\351essayer\n\203\264: Formater", "CAPTION_LOAD_RETRY_FORMAT FRA");
static char memcard_caption_load_retry_format_spa[] = VERSION_SELECT("CAPTION_LOAD_RETRY_FORMAT SPA", "\203\237: continuar sin cargar el archivo\n\203\262: volver a intentarlo\n\203\264: formatear", "CAPTION_LOAD_RETRY_FORMAT SPA");
static char memcard_caption_load_retry_format_ita[] = VERSION_SELECT("CAPTION_LOAD_RETRY_FORMAT ITA", "\203\237: Prosegui senza caricare\n\203\262: Riprova\n\203\264: Formatta", "CAPTION_LOAD_RETRY_FORMAT ITA");
static char memcard_caption_load_retry_format_jpn[64] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char memcard_caption_save_retry_format[VERSION_SELECT(60, 60, 56)] = VERSION_SELECT("\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without saving\n\203\262 \201c Retry\n\203\264 \201c Format");
static char memcard_caption_save_retry_format_ger[] = VERSION_SELECT("CAPTION_SAVE_RETRY_FORMAT GER", "\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Formatieren ", "CAPTION_SAVE_RETRY_FORMAT GER");
static char memcard_caption_save_retry_format_fra[] = VERSION_SELECT("CAPTION_SAVE_RETRY_FORMAT FRA", "\203\237: Continuer sans sauvegarder\n\203\262: R\351essayer\n\203\264: Formater", "CAPTION_SAVE_RETRY_FORMAT FRA");
static char memcard_caption_save_retry_format_spa[] = VERSION_SELECT("CAPTION_SAVE_RETRY_FORMAT SPA", "\203\237: continuar sin guardar\n\203\262: volver a intentarlo\n\203\264: formatear", "CAPTION_SAVE_RETRY_FORMAT SPA");
static char memcard_caption_save_retry_format_ita[] = VERSION_SELECT("CAPTION_SAVE_RETRY_FORMAT ITA", "\203\237: Prosegui senza salvare\n\203\262: Riprova\n\203\264: Formatta", "CAPTION_SAVE_RETRY_FORMAT ITA");
static char memcard_caption_save_retry_format_jpn[64] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char memcard_caption_list_retry_format[VERSION_SELECT(60, 60, 64)] = VERSION_SELECT("\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Quit without reading the list\n\203\262 \201c Retry\n\203\264 \201c Format");
static char memcard_caption_list_retry_format_ger[] = VERSION_SELECT("CAPTION_LIST_RETRY_FORMAT GER", "\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Formatieren", "CAPTION_LIST_RETRY_FORMAT GER");
static char memcard_caption_list_retry_format_fra[] = VERSION_SELECT("CAPTION_LIST_RETRY_FORMAT FRA", "\203\237: Continuer sans sauvegarder\n\203\262: R\351essayer\n\203\264: Formater", "CAPTION_LIST_RETRY_FORMAT FRA");
static char memcard_caption_list_retry_format_spa[] = VERSION_SELECT("CAPTION_LIST_RETRY_FORMAT SPA", "\203\237: continuar sin guardar\n\203\262: volver a intentarlo\n\203\264: formatear", "CAPTION_LIST_RETRY_FORMAT SPA");
static char memcard_caption_list_retry_format_ita[] = VERSION_SELECT("CAPTION_LIST_RETRY_FORMAT ITA", "\203\237: Prosegui senza salvare\n\203\262: Riprova\n\203\264: Formatta", "CAPTION_LIST_RETRY_FORMAT ITA");
static char memcard_caption_list_retry_format_jpn[68] = "\203\237\201c\203\212\203X\203g\202\360\202\306\202\347\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char memcard_caption_delete_retry_format[VERSION_SELECT(64, 64, 60)] = VERSION_SELECT("\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without deleting\n\203\262 \201c Retry\n\203\264 \201c Format");
static char memcard_caption_delete_retry_format_ger[] = VERSION_SELECT("CAPTION_DELETE_RETRY_FORMAT GER", "\203\237-Knopf: Ohne L\366schen fortfahren\n \203\262-Knopf: Wiederholen\n \203\264-Knopf: Formatieren", "CAPTION_DELETE_RETRY_FORMAT GER");
static char memcard_caption_delete_retry_format_fra[] = VERSION_SELECT("CAPTION_DELETE_RETRY_FORMAT FRA", "\203\237: Continuer sans effacer\n\203\262: R\351essayer\n\203\264: Formater", "CAPTION_DELETE_RETRY_FORMAT FRA");
static char memcard_caption_delete_retry_format_spa[] = VERSION_SELECT("CAPTION_DELETE_RETRY_FORMAT SPA", "\203\237: continuar sin borrar\n\203\262: volver a intentarlo\n\203\264: formatear", "CAPTION_DELETE_RETRY_FORMAT SPA");
static char memcard_caption_delete_retry_format_ita[] = VERSION_SELECT("CAPTION_DELETE_RETRY_FORMAT ITA", "\203\237: Prosegui senza cancellare\n\203\262: Riprova\n\203\264: Formatta", "CAPTION_DELETE_RETRY_FORMAT ITA");
static char memcard_caption_delete_retry_format_jpn[60] = "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char memcard_caption_check_retry_format[VERSION_SELECT(64, 64, 60)] = VERSION_SELECT("\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Format ", "\203\237 \201c Continue without checking\n\203\262 \201c Retry\n\203\264 \201c Format");
static char memcard_caption_check_retry_format_ger[32] = "CAPTION_DELETE_RETRY_FORMAT GER";
static char memcard_caption_check_retry_format_fra[32] = "CAPTION_DELETE_RETRY_FORMAT FRA";
static char memcard_caption_check_retry_format_spa[32] = "CAPTION_DELETE_RETRY_FORMAT SPA";
static char memcard_caption_check_retry_format_ita[32] = "CAPTION_DELETE_RETRY_FORMAT ITA";
static char memcard_caption_check_retry_format_jpn[64] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char memcard_caption_begin_retry[] = VERSION_SELECT("\203\237 \201c Begin without saveing\n\203\262 \201c Try again", "\203\237 \201c Begin without saving\n\203\262 \201c Try again", "\203\237 \201c Continue without saving new file\n\203\262 \201c Retry");
static char memcard_caption_begin_retry_ger[] = VERSION_SELECT("CAPTION_SAVE_RETRY GER", "\203\237-Knopf: Ohne Speichern starten\n \203\262-Knopf: Wiederholen", "CAPTION_SAVE_RETRY GER");
static char memcard_caption_begin_retry_fra[] = VERSION_SELECT("CAPTION_SAVE_RETRY FRA", "\203\237: Commencer sans sauvegarder\n\203\262: R\351essayer", "CAPTION_SAVE_RETRY FRA");
static char memcard_caption_begin_retry_spa[] = VERSION_SELECT("CAPTION_SAVE_RETRY SPA", "\203\237: comenzar sin guardar\n\203\262: volver a intentarlo", "CAPTION_SAVE_RETRY SPA");
static char memcard_caption_begin_retry_ita[] = VERSION_SELECT("CAPTION_SAVE_RETRY ITA", "\203\237: Inizia senza salvare\n\203\262: Riprova", "CAPTION_SAVE_RETRY ITA");
static char memcard_caption_begin_retry_jpn[44] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char memcard_caption_begin_retry_reset[VERSION_SELECT(92, 92, 76)] = VERSION_SELECT("\203\237 \201c Begin without saving\n\203\262 \201c Try again\n\203\264 \201c Reset and access system Memory Card screen", "\203\237 \201c Begin without saving\n\203\262 \201c Try again\n\203\264 \201c Reset and access system Memory Card screen", "\203\237 \201c Continue without saving new file\n\203\262 \201c Retry\n\203\264 \201c Manage Memory Card");
static char memcard_caption_begin_retry_reset_ger[] = VERSION_SELECT("CAPTION_SAVE_RETRY GER", "\203\237-Knopf: Ohne Speichern starten\n\203\262-Knopf: Erneut versuchen\n\203\264-Knopf: Reset und Zugriff auf den Memory Card- (Speicherkarten) Men\374bildschirm", "CAPTION_SAVE_RETRY GER");
static char memcard_caption_begin_retry_reset_fra[] = VERSION_SELECT("CAPTION_SAVE_RETRY FRA", "\203\237: Commencer sans sauvegarder\n\203\262: R\351essayer\n\203\264: Red\351marrer la console et acc\351der\n \340 l'Ecran Memory Card (carte m\351moire)", "CAPTION_SAVE_RETRY FRA");
static char memcard_caption_begin_retry_reset_spa[] = VERSION_SELECT("CAPTION_SAVE_RETRY SPA", "\203\237: continuar sin cargar el archivo\n\203\262: volver a intentarlo\n\203\264: reiniciar e ir a la pantalla Memory Card (tarjeta de memoria)", "CAPTION_SAVE_RETRY SPA");
static char memcard_caption_begin_retry_reset_ita[] = VERSION_SELECT("CAPTION_SAVE_RETRY ITA", "\203\237: Inizia senza salvare\n\203\262: Riprova\n\203\264: Accedi allo schermo Memory Card (Scheda Memoria)", "CAPTION_SAVE_RETRY ITA");
static char memcard_caption_begin_retry_reset_jpn[108] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203\262\201c\203\212\203g\203\211\203C\n\203\264\201c\203\212\203Z\203b\203g\202\265\202\304\226{[\202\331\202\361]\221\314[\202\275\202\242]\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\326";
static char memcard_caption_choice_slot[VERSION_SELECT(48, 48, 52)] = VERSION_SELECT("Choose the Slot with the Memory Card inserted. ", "Choose the Slot with the Memory Card inserted. ", "Please select the Slot\ncontaining the Memory Card. ");
static char memcard_caption_choice_slot_ger[] = VERSION_SELECT("CHOICE_SLOT GER", "W\344hle den Steckplatz, in dem eine\n Memory Card (Speicherkarte) eingesteckt ist.", "CHOICE_SLOT GER");
static char memcard_caption_choice_slot_fra[] = VERSION_SELECT("CHOICE_SLOT FRA", "Choisir le Slot contenant la Memory Card\n (carte m\351moire). ", "CHOICE_SLOT FRA");
static char memcard_caption_choice_slot_spa[] = VERSION_SELECT("CHOICE_SLOT SPA", "Selecciona la ranura que contiene la\n Memory Card (tarjeta de memoria).", "CHOICE_SLOT SPA");
static char memcard_caption_choice_slot_ita[] = VERSION_SELECT("CHOICE_SLOT ITA", "Scegli lo Slot in cui \350 inserita\n una Memory Card (Scheda Memoria).", "CHOICE_SLOT ITA");
static char memcard_caption_choice_slot_jpn[56] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\275\203X\203\215\203b\203g\202\360\n\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_choice[VERSION_SELECT(84, 84, 80)] = VERSION_SELECT("Use  \203\255 or \203\265to select.\nPress the \203\237 Button to confirm and the \203\240 Button cancel. ", "Use  \203\255 or \203\265to select.\nPress the \203\237 Button to confirm and the \203\240 Button cancel. ", "Please use \203\255 or \203\265\nand press \203\237 to select. \nYou can cancel by pressing \203\240. ");
static char memcard_caption_choice_ger[] = VERSION_SELECT("CAPTION_CHOICE GER", "Benutze \203\255 oder \203\265 zum Ausw\344hlen.\n Dr\374cke \203\237-Knopf, um deine\n Wahl zu best\344tigen und \203\240-Knopf zum Widerrufen.", "CAPTION_CHOICE GER");
static char memcard_caption_choice_fra[] = VERSION_SELECT("CAPTION_CHOICE FRA", "S\351lectionner avec \203\255 ou \203\265.\n Appuyer sur \203\237 pour confirmer\n ou sur \203\240 pour annuler.", "CAPTION_CHOICE FRA");
static char memcard_caption_choice_spa[] = VERSION_SELECT("CAPTION_CHOICE SPA", "Elige una opci\363n con \203\255 o \203\265.\n Pulsa \203\237 para confirmar y\n\203\240 para cancelar.", "CAPTION_CHOICE SPA");
static char memcard_caption_choice_ita[] = VERSION_SELECT("CAPTION_CHOICE ITA", "\203\255 e \203\265: Seleziona.\n \203\237: Conferma. \203\240: Annulla. ", "CAPTION_CHOICE ITA");
static char memcard_caption_choice_jpn[72] = "\203\255\202\251\203\265\202\305\221I[\202\246\202\347]\202\361\202\305\201A\203\237\202\305\214\210[\202\253]\202\337\202\304\202\255\202\276\202\263\202\242\201B\n\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B";
static char memcard_caption_nosave_exit[VERSION_SELECT(68, 68, 52)] = VERSION_SELECT("The FILE Data save to the Memory Card\nin SLOT has been cancelled.", "The FILE Data save to the Memory Card\nin SLOT has been cancelled.", "FILE Data has not been saved\nin the Memory Card. ");
static char memcard_caption_nosave_exit_ger[] = VERSION_SELECT("NOSAVE_EXIT GER", "Der Speichervorgang der FILE-\nDaten auf die Memory Card\n(Speicherkarte) in SLOT wurde abgebrochen.", "NOSAVE_EXIT GER");
static char memcard_caption_nosave_exit_fra[] = VERSION_SELECT("NOSAVE_EXIT FRA", "La sauvegarde des donn\351es FILE sur\nla Memory Card dans le SLOT\n a \351t\351 annul\351e. ", "NOSAVE_EXIT FRA");
static char memcard_caption_nosave_exit_spa[] = VERSION_SELECT("NOSAVE_EXIT SPA", "No se han guardado los datos FILE en\nla Memory Card (tarjeta de memoria)\n de la SLOT.", "NOSAVE_EXIT SPA");
static char memcard_caption_nosave_exit_ita[] = VERSION_SELECT("NOSAVE_EXIT ITA", "Il salvataggio della lista dei\n dati della Memory Card (Scheda Memoria)\n nello SLOT \350 stato annullato. ", "NOSAVE_EXIT ITA");
static char memcard_caption_nosave_exit_jpn[68] = "FILE\203f\201[\203^\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\326\202\314\203Z\201[\203u\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
static char memcard_caption_wrong_sector[VERSION_SELECT(56, 56, 68)] = VERSION_SELECT("The Memory Card in SLOT\nis damaged and cannot be used.", "The Memory Card in SLOT\nis damaged and cannot be used.", "The Memory Card in SLOT\nis incompatible with\nthe GAME_NAME game. ");
static char memcard_caption_wrong_sector_ger[] = VERSION_SELECT("WRONG_SECTOR GER", "Die Memory Card (Speicherkarte) in SLOT ist\nbesch\344digt und kann nicht verwendet werden.", "WRONG_SECTOR GER");
static char memcard_caption_wrong_sector_fra[] = VERSION_SELECT("WRONG_SECTOR FRA", "La Memory Card (carte m\351moire) dans le SLOT\nest endommag\351e et ne peut \352tre utilis\351e.", "WRONG_SECTOR FRA");
static char memcard_caption_wrong_sector_spa[] = VERSION_SELECT("WRONG_SECTOR SPA", "La Memory Card (tarjeta de memoria) de la SLOT\nest\341 da\361ada y no puede utilizarse.\nInserta otra Memory Card.", "WRONG_SECTOR SPA");
static char memcard_caption_wrong_sector_ita[] = VERSION_SELECT("WRONG_SECTOR ITA", "La Memory Card (Scheda Memoria) nello SLOT \350\ndanneggiata e non pu\362 essere utilizzata.", "WRONG_SECTOR ITA");
static char memcard_caption_wrong_sector_jpn[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B";
static char memcard_caption_wrong_card[VERSION_SELECT(56, 56, 56)] = VERSION_SELECT("The Memory Card in SLOT\nis damaged and cannot be used.", "The Memory Card in SLOT\nis damaged and cannot be used.", "The Memory Card in SLOT is damaged\nand cannot be used. ");
static char memcard_caption_wrong_card_ger[] = VERSION_SELECT("WRONG_CARD GER", "Die Memory Card (Speicherkarte) in SLOT ist\nbesch\344digt und kann nicht verwendet werden.", "WRONG_CARD GER");
static char memcard_caption_wrong_card_fra[] = VERSION_SELECT("WRONG_CARD FRA", "La Memory Card (carte m\351moire) dans le SLOT\nest endommag\351e et ne peut \352tre utilis\351e.", "WRONG_CARD FRA");
static char memcard_caption_wrong_card_spa[] = VERSION_SELECT("WRONG_CARD SPA", "La Memory Card (tarjeta de memoria) de la SLOT\nest\341 da\361ada y no puede utilizarse.\nInserta otra Memory Card.", "WRONG_CARD SPA");
static char memcard_caption_wrong_card_ita[] = VERSION_SELECT("WRONG_CARD ITA", "La Memory Card (Scheda Memoria) nello SLOT \350\ndanneggiata e non pu\362 essere utilizzata.", "WRONG_CARD ITA");
static char memcard_caption_wrong_card_jpn[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B";
static char memcard_caption_encoding_query[VERSION_SELECT(96, 96, 84)] = VERSION_SELECT("The Memory Card in SLOT\nis corrupted and must be formatted.\nOK to format the Memory Card now?", "The Memory Card in SLOT\nis corrupted and must be formatted.\nOK to format the Memory Card now?", "The Memory Card in SLOT is formatted\nfor another market\nand needs to be formatted. ");
static char memcard_caption_encoding_query_ger[] = VERSION_SELECT("ENCODING GER", "Die Memory Card (Speicherkarte) in SLOT\nist fehlerhaft und muss formatiert werden.", "ENCODING GER");
static char memcard_caption_encoding_query_fra[] = VERSION_SELECT("ENCODING FRA", "La Memory Card (carte m\351moire) dans le\n SLOT contient des donn\351es corrompues et a\n besoin d'\352tre format\351e.", "ENCODING FRA");
static char memcard_caption_encoding_query_spa[] = VERSION_SELECT("ENCODING SPA", "La Memory Card (tarjeta de memoria) de la\n SLOT contiene datos da\361ados y hay que\n formatearla. ", "ENCODING SPA");
static char memcard_caption_encoding_query_ita[] = VERSION_SELECT("ENCODING ITA", "La Memory Card (Scheda Memoria) nello\n SLOT contiene dati danneggiati e deve\n essere formattata.", "ENCODING ITA");
static char memcard_caption_encoding_query_jpn[88] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_encoding[VERSION_SELECT(60, 60, 68)] = VERSION_SELECT("The Memory Card in SLOT\nis corrupted and must be formatted.", "The Memory Card in SLOT\nis corrupted and must be formatted.", "The Memory Card in SLOT is corrupt\nand needs to be formatted. \nOK\077");
#if VERSION != VERSION_JPN
static char memcard_caption_encoding_ger[] = VERSION_SELECT("ENCODING GER", "Die Memory Card (Speicherkarte) in SLOT\nist fehlerhaft und muss formatiert werden.", "ENCODING GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_encoding_fra[] = VERSION_SELECT("ENCODING FRA", "La Memory Card (carte m\351moire) dans le\n SLOT contient des donn\351es\n corrompues et a besoin d'\352tre format\351e.", "ENCODING FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_encoding_spa[] = VERSION_SELECT("ENCODING SPA", "La Memory Card (tarjeta de memoria) de la\n SLOT contiene datos da\361ados\n y hay que formatearla.", "ENCODING SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_encoding_ita[] = VERSION_SELECT("ENCODING ITA", "La Memory Card (Scheda Memoria) nello\n SLOT contiene dati danneggiati\n e deve essere formattata.", "ENCODING ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_encoding_jpn[88] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_format_query[96] = "The Memory Card in SLOT\nis corrupted and must be formatted.\nOK to format the Memory Card now?";
#endif
static char memcard_caption_format_query_ger[] = VERSION_SELECT("FORMAT_QUERY GER", "Die Memory Card (Speicherkarte) in SLOT\nist fehlerhaft und muss formatiert werden.\nSoll sie jetzt formatiert werden\077", "FORMAT_QUERY GER");
static char memcard_caption_format_query_fra[] = VERSION_SELECT("FORMAT_QUERY FRA", "La Memory Card (carte m\351moire) dans le SLOT\n contient des donn\351es corrompues et a besoin\n d'\352tre format\351e. Voulez-vous la formater\077", "FORMAT_QUERY FRA");
static char memcard_caption_format_query_spa[] = VERSION_SELECT("FORMAT_QUERY SPA", "La Memory Card (tarjeta de memoria) de la\n SLOT est\341 da\361ada y hay\n que formatearla. \277Deseas formatearla\077", "FORMAT_QUERY SPA");
static char memcard_caption_format_query_ita[] = VERSION_SELECT("FORMAT_QUERY ITA", "La Memory Card (Scheda Memoria) nello\n SLOT contiene dati danneggiati e deve\n essere formattata. Vuoi formattare\077", "FORMAT_QUERY ITA");
static char memcard_caption_format_query_jpn[108] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\203f\201[\203^\202\252\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\203t\203H\201[\203}\203b\203g\202\252\225K\227v\202\305\202\267\201B\n\203t\203H\201[\203}\203b\203g\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char memcard_caption_format_query2[VERSION_SELECT(40, 40, 48)] = VERSION_SELECT("OK to format the\nMemory Card in SLOT?", "OK to format the\nMemory Card in SLOT?", "Do you want to format\nthe Memory Card in SLOT\077");
static char memcard_caption_format_query2_ger[20] = "FORMAT_QUERY2 GER";
static char memcard_caption_format_query2_fra[20] = "FORMAT_QUERY2 FRA";
static char memcard_caption_format_query2_spa[20] = "FORMAT_QUERY2 SPA";
static char memcard_caption_format_query2_ita[20] = "FORMAT_QUERY2 ITA";
static char memcard_caption_format_query2_jpn[60] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n\203t\203H\201[\203}\203b\203g\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char memcard_caption_slot_a[8] = "Slot A";
static char memcard_caption_slot_a_ger[] = VERSION_SELECT("SLOT_A GER", "Steckplatz A", "SLOT_A GER");
static char memcard_caption_slot_a_fra[] = VERSION_SELECT("SLOT_A FRA", "Slot A", "SLOT_A FRA");
static char memcard_caption_slot_a_spa[] = VERSION_SELECT("SLOT_A SPA", "Ranura A", "SLOT_A SPA");
static char memcard_caption_slot_a_ita[] = VERSION_SELECT("SLOT_A ITA", "Slot A", "SLOT_A ITA");
static char memcard_caption_slot_a_jpn[12] = "\203X\203\215\203b\203g\202`";
static char memcard_caption_slot_b[8] = "Slot B";
static char memcard_caption_slot_b_ger[] = VERSION_SELECT("SLOT_B GER", "Steckplatz B", "SLOT_B GER");
static char memcard_caption_slot_b_fra[] = VERSION_SELECT("SLOT_B FRA", "Slot B", "SLOT_B FRA");
static char memcard_caption_slot_b_spa[] = VERSION_SELECT("SLOT_B SPA", "Ranura B", "SLOT_B SPA");
static char memcard_caption_slot_b_ita[] = VERSION_SELECT("SLOT_B ITA", "Slot B", "SLOT_B ITA");
static char memcard_caption_slot_b_jpn[12] = "\203X\203\215\203b\203g\202a";
static char memcard_caption_yes[4] = "YES";
static char memcard_caption_yes_ger[] = VERSION_SELECT("HAI GER", "JA", "HAI GER");
static char memcard_caption_yes_fra[] = VERSION_SELECT("HAI FRA", "OUI", "HAI FRA");
static char memcard_caption_yes_spa[] = VERSION_SELECT("HAI SPA", "S\315", "HAI SPA");
static char memcard_caption_yes_ita[] = VERSION_SELECT("HAI ITA", "S\315", "HAI ITA");
static char memcard_caption_yes_jpn[8] = "\202\315\202\242";
static char memcard_caption_no[] = VERSION_SELECT("NO", "NO\n", "NO");
static char memcard_caption_no_ger[] = VERSION_SELECT("IIE GER", "NEIN", "IIE GER");
static char memcard_caption_no_fra[] = VERSION_SELECT("IIE FRA", "NON", "IIE FRA");
static char memcard_caption_no_spa[] = VERSION_SELECT("IIE SPA", "NO", "IIE SPA");
static char memcard_caption_no_ita[] = VERSION_SELECT("IIE ITA", "NO", "IIE ITA");
static char memcard_caption_no_jpn[8] = "\202\242\202\242\202\246";
static char memcard_caption_format_cancel[VERSION_SELECT(60, 60, 44)] = VERSION_SELECT("Formatting of the Memory Card in SLOT\nhas been cancelled.", "Formatting of the Memory Card in SLOT\nhas been cancelled.", "Stopped formatting Memory Card\nin SLOT. ");
static char memcard_caption_format_cancel_ger[] = VERSION_SELECT("FORMAT_CANCEL GER", "Der Formatiervorgang der Memory Card (Speicherkarte)\n in SLOT wurde abgebrochen.", "FORMAT_CANCEL GER");
static char memcard_caption_format_cancel_fra[] = VERSION_SELECT("FORMAT_CANCEL FRA", "Le formatage de la Memory Card (carte m\351moire)\n dans le SLOT a \351t\351 annul\351.", "FORMAT_CANCEL FRA");
static char memcard_caption_format_cancel_spa[] = VERSION_SELECT("FORMAT_CANCEL SPA", "Se ha cancelado el formateo de la Memory Card\n (tarjeta de memoria) insertada en la SLOT.", "FORMAT_CANCEL SPA");
static char memcard_caption_format_cancel_ita[] = VERSION_SELECT("FORMAT_CANCEL ITA", "La formattazione della Memory Card (Scheda Memoria)\n nello SLOT \350 stata annullata.", "FORMAT_CANCEL ITA");
static char memcard_caption_format_cancel_jpn[64] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203t\203H\201[\203}\203b\203g\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B";
static char memcard_caption_noent[VERSION_SELECT(400, 400, 228)] = VERSION_SELECT("The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to save its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: 1 File and 3\201`13 Blocks", "The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to save its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: 1 File and 3\201`13 Blocks", "There is insufficient space to save\nall types of new files in SLOT. \n\nGAME_NAME requires:\n1 file and 2 blocks to save Game Data\n1 file and 2 to 10 blocks\nto save Replay Data. \nExisting Game Data may be\nloaded and overwritten. \n");
static char memcard_caption_noent_ger[] = VERSION_SELECT("NOENT GER", "Es befindet sich nicht gen\374gend freier Platz\nauf der Memory Card (Speicherkarte) in SLOT. \nF-ZERO GX ben\366tigt den nachstehenden Platz\nzum Speichern der verschiedenen Dateien\nund Bl\366cke:\nSpielstand-Daten: 1 freie Datei und 4 Bl\366cke\nFuhrpark-Daten: 1 freie Datei und 18 Bl\366cke\nGeist-Daten: 1 freie Datei und 3 Bl\366cke\nAbzeichen-Daten: 1 freie Datei und 3 Bl\366cke\nReplay-Daten: 1 freie Datei und 3 ~ 13 Bl\366cke", "NOENT GER");
static char memcard_caption_noent_fra[] = VERSION_SELECT("NOENT FRA", "Il n'y a pas assez d'espace libre sur la Memory Card\n(carte m\351moire) dans le SLOT pour sauvegarder tous les\ntypes de fichiers. Les fichiers F-ZERO existants peuvent\n\352tre effac\351s ou remplac\351s. (Pour g\351rer le\ncontenu de votre Memory Card (carte m\351moire), utilisez\nl'Ecran Memory Card (carte m\351moire).) L'espace libre\nn\351cessaire pour sauvegarder les donn\351es varie\nen fonction du type de donn\351es \340 sauvegarder:\nDonn\351es de jeu:   1 fichier et 4 blocs\nDonn\351es du garage:  1 fichier et 18 blocs\nDonn\351es du fant\364me:   1 fichier et 3 blocs\nDonn\351es de l'embl\350me: 1 fichier et 3 blocs\nDonn\351es de la course:   1 fichier et 3\201`13 blocs", "NOENT FRA");
static char memcard_caption_noent_spa[] = VERSION_SELECT("NOENT SPA", "No hay suficiente espacio libre en la Memory Card\n(tarjeta de memoria) de la SLOT. Para guardar cada\ntipo de datos, F-ZERO GX requiere:\nDatos del juego: 1 archivo y 4 bloques\nDatos del garaje: 1 archivo y 18 bloques\nDatos de nave fantasma: 1 archivo y 3 bloques\nDatos de escudos: 1 archivo y 3 bloques\nDatos de repetici\363n: 1 archivo y de 3 a 13 bloques", "NOENT SPA");
static char memcard_caption_noent_ita[] = VERSION_SELECT("NOENT ITA", "Lo spazio libero nella Memory Card (Scheda Memoria)\nnello SLOT \350 insufficiente per salvare tutti i nuovi\ntipi di dati. \310 possibile cancellare i dati di F-ZERO\nche si trovano nella Memory Card (Scheda Memoria).\nVai allo schermo Memory Card (Scheda Memoria) del\nNintendo GameCube per organizzare i dati della Memory\nCard (Scheda Memoria).\nDati di gioco: 1 file e 4 blocchi\nDati garage: 1 file and 18 blocchi\nDati fantasma: 1 file and 3 blocchi\nDati simbolo: 1 file and 3 blocchi\nDati replay: 1 file e da 3 a 13 blocchi", "NOENT ITA");
static char memcard_caption_noent_jpn[592] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n  \203Q\201[\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n \203K\203\214\201[\203W\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n \203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n  \203\212\203v\203\214\203C\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
static char memcard_caption_noent_file[VERSION_SELECT(228, 228, 172)] = VERSION_SELECT("There is not enough free space on the\nMemory Card in SLOT. To save FILE Data,\nyou need at least 1 file and REQUIRED blocks.\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)", "There is not enough free space on the\nMemory Card in SLOT. To save FILE Data,\nyou need at least 1 file and REQUIRED blocks.\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)", "There is insufficient space\nto save this Replay Data. \n\nThis Replay Data requires\n1 file and REQUIRED blocks to save. \nThere are no files available\non this Memory Card. ");
static char memcard_caption_noent_file_ger[] = VERSION_SELECT("NOENT GER", "Es befindet sich nicht gen\374gend freier Platz auf\nder Memory Card (Speicherkarte) in SLOT. Um FILE-Daten\nzu speichern, werden mindestens 1 Datei und REQUIRED Bl\366cke\nben\366tigt. Bitte rufe den Memory Card (Speicherkarten)-\nBildschirm deines Nintendo GameCube auf, um die Inhalte\nder Memory Card zu verwalten.", "NOENT GER");
static char memcard_caption_noent_file_fra[] = VERSION_SELECT("NOENT FRA", "Il n'y a pas assez d'espace libre sur  la Memory Card\n(carte m\351moire) dans le SLOT. 1 fichier et REQUIRED blocs\nsont n\351cessaires pour sauvegarder les donn\351es FILE.\nPour g\351rer le contenu de votre Memory Card (carte\nm\351moire), utilisez l'Ecran Memory Card (carte m\351moire).", "NOENT FRA");
static char memcard_caption_noent_file_spa[] = VERSION_SELECT("NOENT SPA", "No hay suficiente espacio libre en la Memory Card (tarjeta\nde memoria). Para guardar los datos FILE, se requiere el\nmenos 1 archivo y REQUIRED bloques. Ve a la pantalla Memory\nCard (tarjeta de memoria) para reorganizar el contenido de\nla Memory Card.", "NOENT SPA");
static char memcard_caption_noent_file_ita[] = VERSION_SELECT("NOENT ITA", "Lo spazio libero nella Memory Card (Scheda Memoria)\nnello SLOT \350 insufficiente. Per salvare F-ZERO GX sono\nnecessari 1 file e REQUIRED blocchi. Vai allo schermo Memory\nCard (Scheda Memoria) del Nintendo GameCube per\norganizzare i dati della Memory Card.", "NOENT ITA");
static char memcard_caption_noent_file_jpn[348] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nFILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
static char memcard_caption_insspace[VERSION_SELECT(400, 400, 228)] = VERSION_SELECT("The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to save its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: 1 File and 3\201`13 Blocks", "The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to save its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: 1 File and 3\201`13 Blocks", "There is insufficient space to save\nall types of new files in SLOT. \n\nGAME_NAME requires:\n1 file and 2 blocks to save Game Data\n1 file and 2 to 10 blocks\nto save Replay Data. \nExisting Game Data may be\nloaded and overwritten. \n");
static char memcard_caption_insspace_ger[] = VERSION_SELECT("INSSPACE GER", "Es befindet sich nicht gen\374gend freier Platz auf der Memory Card\n(Speicherkarte) in SLOT, um alle neuen Dateien zu speichern.\nBereits bestehende F-ZERO Dateien k\366nnten evtl. gel\366scht oder\n\374berschrieben werden. (Bitte rufe den Memory Card (Speicherkarten)-\nBildschirm deines Nintendo GameCube auf, um die Inhalte der Memory\nCard (Speicherkarte) zu verwalten.) Um eine neue Datei anzulegen,\nwird die nachstehende Anzahl an freien Dateien und Bl\366cken ben\366tigt.\nSpielstand-Daten: 1 freie Datei und 4 Bl\366cke\nFuhrpark-Daten: 1 freie Datei und 18 Bl\366cke\nGeist-Daten: 1 freie Datei und 3 Bl\366cke\nAbzeichen-Daten: 1 freie Datei und 3 Bl\366cke\nReplay-Daten: 1 freie Datei und 3 ~ 13 Bl\366cke", "INSSPACE GER");
static char memcard_caption_insspace_fra[] = VERSION_SELECT("INSSPACE FRA", "Il n'y a pas assez d'espace libre sur la Memory Card (carte m\351moire)\ndans le SLOT pour sauvegarder tous les types de fichiers. Les fichiers\nF-ZERO existants peuvent \352tre effac\351s ou remplac\351s. (Pour\ng\351rer le contenu de votre Memory Card (carte m\351moire), utilisez\nl'Ecran Memory Card (carte m\351moire.) L'espace libre n\351cessaire\npour sauvegarder les donn\351es varie en fonction\ndu type de donn\351es \340 sauvegarder:\nDonn\351es de jeu:   1 fichier et 4 blocs\nDonn\351es du garage:  1 fichier et 18 blocs\nDonn\351es du fant\364me:   1 fichier et 3 blocs\nDonn\351es de l'embl\350me: 1 fichier et 3 blocs\nDonn\351es de la course:   1 fichier et 3\201`13 blocs", "INSSPACE FRA");
static char memcard_caption_insspace_spa[] = VERSION_SELECT("INSSPACE SPA", "No hay suficiente espacio libre en la Memory Card (tarjeta de memoria).\nEs posible que se borren o sobrescriban archivos existentes de F-ZERO.\nPara reorganizar el contenido de la Memory Card (tarjeta de memoria),\nve a la pantalla Memory Card (tarjeta de memoria) de la consola\nNintendo GameCube. Para guardar nuevos datos, se requiere el siguiente\nn\372mero de archivos y bloques libres:\nDatos del juego: 1archivo y 4 bloques\nDatos del garaje: 1archivo y 18 bloques\nDatos de nave fantasma: 1archivo y 3 bloques\nDatos de escudos: 1archivo y 3 bloques\nDatos de repetici\363n: 1archivo y de 3 a 13 bloques", "INSSPACE SPA");
static char memcard_caption_insspace_ita[] = VERSION_SELECT("INSSPACE ITA", "Lo spazio libero nella Memory Card (Scheda Memoria) nello SLOT\n\350 insufficiente per salvare tutti i nuovi tipi di dati. \310 possibile\ncancellare i dati di F-ZERO che si trovano nella Memory Card\n(Scheda Memoria). Vai allo schermo Memory Card (Scheda Memoria) del\nNintendo GameCube per organizzare i dati della Memory Card\n(Scheda Memoria). \nDati di gioco: 1 file e 4 blocchi\nDati garage: 1 file e 18 blocchi\nDati fantasma: 1 file e 3 blocchi\nDati simbolo: 1 file e 3 blocchi\nDati replay: 1 file e da 3 a 13 blocchi", "INSSPACE ITA");
static char memcard_caption_insspace_jpn[592] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n  \203Q\201[\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n \203K\203\214\201[\203W\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n \203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n  \203\212\203v\203\214\203C\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
static char memcard_caption_insspace_replay[VERSION_SELECT(228, 228, 176)] = VERSION_SELECT("The Memory Card in SLOT does not\nhave enough free space. At least 1 file\nand REQUIRED blocks are needed to save\nFILE Data. (To manage files on the Memory\nCard, please go to the Nintendo GameCube\nMemory Card management screen.)", "The Memory Card in SLOT does not\nhave enough free space. At least 1 file\nand REQUIRED blocks are needed to save\nFILE Data. (To manage files on the Memory\nCard, please go to the Nintendo GameCube\nMemory Card management screen.)", "There is insufficient space\nto save this Replay Data. \n\nThis Replay Data requires\n1 file and REQUIRED blocks to save. \nThere are FREE block(s) available\non this Memory Card. ");
static char memcard_caption_insspace_replay_ger[] = VERSION_SELECT("INSSPACE_REPLAY GER", "Es befindet sich nicht gen\374gend freier Platz auf der Memory\nCard (Speicherkarte) in SLOT. Um FILE-Daten zu speichern,\nwerden mindestens 1 Datei und REQUIRED Bl\366cke ben\366tigt.\nBitte rufe den Memory Card (Speicherkarten)-Bildschirm deines\nNintendo GameCube auf, um die Inhalte der Memory Card\n(Speicherkarte) zu verwalten.", "INSSPACE_REPLAY GER");
static char memcard_caption_insspace_replay_fra[] = VERSION_SELECT("INSSPACE_REPLAY FRA", "Il n'y a pas assez d'espace libre sur  la Memory Card\n(carte m\351moire) dans le SLOT. 1 fichier et REQUIRED blocs\nsont n\351cessaires pour sauvegarder les donn\351es FILE.\nPour g\351rer le contenu de votre Memory Card (carte m\351moire),\nutilisez l'Ecran Memory Card (carte m\351moire).", "INSSPACE_REPLAY FRA");
static char memcard_caption_insspace_replay_spa[] = VERSION_SELECT("INSSPACE_REPLAY SPA", "No hay suficiente espacio libre en la Memory Card (tarjeta de\nmemoria). Para guardar los datos FILE, se requiere el menos 1 archivo\ny REQUIRED bloques. Ve a la pantalla Memory Card (tarjeta de memoria)\npara reorganizar el contenido de la Memory Card.", "INSSPACE_REPLAY SPA");
static char memcard_caption_insspace_replay_ita[] = VERSION_SELECT("INSSPACE_REPLAY ITA", "Lo spazio libero nella Memory Card (Scheda Memoria)\nnello SLOT \350 insufficiente. Per salvare F-ZERO GX sono\nnecessari 1 file e REQUIRED blocchi. Vai allo schermo Memory\nCard (Scheda Memoria) del Nintendo GameCube per\norganizzare i dati della Memory Card.", "INSSPACE_REPLAY ITA");
static char memcard_caption_insspace_replay_jpn[348] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nFILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
static char memcard_caption_overwrite_query[VERSION_SELECT(84, 84, 44)] = VERSION_SELECT("There is already FILE Data\non the Memory Card in SLOT.\nOK to save over this data?", "There is already FILE Data\non the Memory Card in SLOT.\nOK to save over this data?", "The FILE Data exists in SLOT. \nOverwrite\077");
static char memcard_caption_overwrite_query_ger[] = VERSION_SELECT("OVERWRITE_QUERY GER", "Auf der Memory Card (Speicherkarte) in SLOT\nsind bereits Fuhrpark-Daten vorhanden.\nIst es in Ordnung, diese Daten zu \374berschreiben\077", "OVERWRITE_QUERY GER");
static char memcard_caption_overwrite_query_fra[] = VERSION_SELECT("OVERWRITE_QUERY FRA", "La Memory Card (carte m\351moire) dans le\n SLOT contient d\351j\340 des donn\351es FILE.\nRemplacer la sauvegarde existante\077", "OVERWRITE_QUERY FRA");
static char memcard_caption_overwrite_query_spa[] = VERSION_SELECT("OVERWRITE_QUERY SPA", "La Memory Card (tarjeta de memoria) de la\nSLOT ya contiene datos FILE.\n\277Deseas sobrescribirlos\077", "OVERWRITE_QUERY SPA");
static char memcard_caption_overwrite_query_ita[] = VERSION_SELECT("OVERWRITE_QUERY ITA", "La Memory Card (Scheda Memoria) nello\n SLOT contiene gi\340 dati FILE.\n Vuoi sovrascrivere i dati presenti\077", "OVERWRITE_QUERY ITA");
static char memcard_caption_overwrite_query_jpn[96] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\202\267\202\305\202\311FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\267\201B\n\217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char memcard_caption_overwrite_cancel[VERSION_SELECT(40, 40, 32)] = VERSION_SELECT("The FILE Data overwrite\nwas canceled.", "The FILE Data overwrite\nwas canceled.", "Stopped saving over FILE Data. ");
static char memcard_caption_overwrite_cancel_ger[] = VERSION_SELECT("OVERWRITE_CANCEL GER", "Das \334berschreiben der\n FILE-Daten wurde abgebrochen.", "OVERWRITE_CANCEL GER");
static char memcard_caption_overwrite_cancel_fra[] = VERSION_SELECT("OVERWRITE_CANCEL FRA", "Le remplacement des donn\351es\n FILE a \351t\351 annul\351.", "OVERWRITE_CANCEL FRA");
static char memcard_caption_overwrite_cancel_spa[] = VERSION_SELECT("OVERWRITE_CANCEL SPA", "No se han sobrescrito\n los datos FILE.", "OVERWRITE_CANCEL SPA");
static char memcard_caption_overwrite_cancel_ita[] = VERSION_SELECT("OVERWRITE_CANCEL ITA", "La sovrascrittura dei dati\n FILE \350 stata annullata.", "OVERWRITE_CANCEL ITA");
static char memcard_caption_overwrite_cancel_jpn[60] = "FILE\203f\201[\203^\202\314\n\217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B";
static char memcard_caption_save_end[VERSION_SELECT(52, 52, 56)] = VERSION_SELECT("FILE Data was saved to\nthe Memory Card in SLOT. ", "FILE Data was saved to\nthe Memory Card in SLOT. ", "Finished saving FILE Data\ninto Memory Card in SLOT. ");
static char memcard_caption_save_end_ger[] = VERSION_SELECT("SAVE_END GER", "Die FILE-Daten wurden auf\ndie Memory Card (Speicherkarte)\nin SLOT gespeichert.", "SAVE_END GER");
static char memcard_caption_save_end_fra[] = VERSION_SELECT("SAVE_END FRA", "Les donn\351es FILE ont \351t\351\n sauvegard\351es sur la Memory Card\n (carte m\351moire) dans le SLOT.", "SAVE_END FRA");
static char memcard_caption_save_end_spa[] = VERSION_SELECT("SAVE_END SPA", "Se han guardado los datos FILE\n en la Memory Card (tarjeta\n de memoria) de la SLOT.", "SAVE_END SPA");
static char memcard_caption_save_end_ita[] = VERSION_SELECT("SAVE_END ITA", "I dati FILE sono stati salvati\n nella Memory Card (Scheda\n Memoria) nello SLOT.", "SAVE_END ITA");
static char memcard_caption_save_end_jpn[64] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\326\nFILE\203f\201[\203^\202\314\203Z\201[\203u\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
static char memcard_caption_remain_blocks[24] = "Free blocks in SLOT:";
static char memcard_caption_remain_blocks_ger[] = VERSION_SELECT("REMAIN_BLOCKS GER", "Freie Bl\366cke in SLOT:", "REMAIN_BLOCKS GER");
static char memcard_caption_remain_blocks_fra[] = VERSION_SELECT("REMAIN_BLOCKS FRA", "Blocs libres dans le SLOT:", "REMAIN_BLOCKS FRA");
static char memcard_caption_remain_blocks_spa[] = VERSION_SELECT("REMAIN_BLOCKS SPA", "Bloques libres en la SLOT:", "REMAIN_BLOCKS SPA");
static char memcard_caption_remain_blocks_ita[] = VERSION_SELECT("REMAIN_BLOCKS ITA", "Blocchi liberi nello SLOT:", "REMAIN_BLOCKS ITA");
static char memcard_caption_remain_blocks_jpn[28] = "SLOT\202\314\213\363[\202\240]\202\253\203u\203\215\203b\203N\201F";
static char memcard_caption_blocks[8] = "Blocks:";
static char memcard_caption_blocks_ger[] = VERSION_SELECT("BLOCKS GER", "Bl\366cke:", "BLOCKS GER");
static char memcard_caption_blocks_fra[] = VERSION_SELECT("BLOCKS FRA", "Blocs:", "BLOCKS FRA");
static char memcard_caption_blocks_spa[] = VERSION_SELECT("BLOCKS SPA", "Bloques:", "BLOCKS SPA");
static char memcard_caption_blocks_ita[] = VERSION_SELECT("BLOCKS ITA", "Blocchi:", "BLOCKS ITA");
static char memcard_caption_blocks_jpn[12] = "\203u\203\215\203b\203N\201F";
static char memcard_caption_noload_exit[VERSION_SELECT(56, 56, 44)] = VERSION_SELECT("Loading FILE Data from\nthe Memory Card was cancelled. ", "Loading FILE Data from\nthe Memory Card was cancelled. ", "Could not load FILE Data\nfrom Memory Card. ");
static char memcard_caption_noload_exit_ger[] = VERSION_SELECT("NOLOAD_EXIT GER", "Der Ladevorgang der Spielstand-Daten\n von der Memory Card (Speicherkarte)\n wurde abgebrochen.", "NOLOAD_EXIT GER");
static char memcard_caption_noload_exit_fra[] = VERSION_SELECT("NOLOAD_EXIT FRA", "Le chargement des donn\351es\n de jeu a \351t\351 annul\351.", "NOLOAD_EXIT FRA");
static char memcard_caption_noload_exit_spa[] = VERSION_SELECT("NOLOAD_EXIT SPA", "No se han cargado los\n datos del juego.", "NOLOAD_EXIT SPA");
static char memcard_caption_noload_exit_ita[] = VERSION_SELECT("NOLOAD_EXIT ITA", "Il caricamento dei dati dalla\n Memory Card (Scheda Memoria) \350 stato annullato. ", "NOLOAD_EXIT ITA");
static char memcard_caption_noload_exit_jpn[68] = "FILE\203f\201[\203^\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202\314\203\215\201[\203h\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
static char memcard_caption_format_end[VERSION_SELECT(44, 44, 44)] = VERSION_SELECT("The Memory Card in SLOT has been formatted.", "The Memory Card in SLOT has been formatted.", "Finished formatting Memory Card\nin SLOT. ");
static char memcard_caption_format_end_ger[] = VERSION_SELECT("FORMAT_END GER", "Die Memory Card (Speicherkarte)\n in SLOT wurde formatiert.", "FORMAT_END GER");
static char memcard_caption_format_end_fra[] = VERSION_SELECT("FORMAT_END FRA", "Le formatage de la Memory Card\n (carte m\351moire) dans le SLOT a r\351ussi.", "FORMAT_END FRA");
static char memcard_caption_format_end_spa[] = VERSION_SELECT("FORMAT_END SPA", "Se ha formateado la Memory Card\n (tarjeta de memoria) de la SLOT.", "FORMAT_END SPA");
static char memcard_caption_format_end_ita[] = VERSION_SELECT("FORMAT_END ITA", "La Memory Card (Scheda Memoria)\n nello SLOT \350 stata formattata.", "FORMAT_END ITA");
static char memcard_caption_format_end_jpn[56] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203t\203H\201[\203}\203b\203g\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
static char memcard_caption_load_end[VERSION_SELECT(64, 64, 56)] = VERSION_SELECT("The FILE Data has been loaded\nfrom the Memory Card in SLOT. ", "The FILE Data has been loaded\nfrom the Memory Card in SLOT. ", "Finished loading FILE Data\nfrom Memory Card in SLOT. ");
static char memcard_caption_load_end_ger[] = VERSION_SELECT("LOAD_END GER", "Die FILE-Daten wurden von der\n Memory Card (Speicherkarte)\n in SLOT geladen.", "LOAD_END GER");
static char memcard_caption_load_end_fra[] = VERSION_SELECT("LOAD_END FRA", "Le chargement des donn\351es\n FILE contenues sur la Memory Card (carte m\351moire)\n dans le SLOT a r\351ussi.", "LOAD_END FRA");
static char memcard_caption_load_end_spa[] = VERSION_SELECT("LOAD_END SPA", "Se han cargado los datos FILE\n de la Memory Card (tarjeta\n de memoria) insertada en la SLOT.", "LOAD_END SPA");
static char memcard_caption_load_end_ita[] = VERSION_SELECT("LOAD_END ITA", "I dati FILE sono stati caricati\n dalla Memory Card (Scheda\n Memoria) nello SLOT.", "LOAD_END ITA");
static char memcard_caption_load_end_jpn[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202\314\nFILE\203f\201[\203^\202\314\203\215\201[\203h\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
static char memcard_caption_data_broken[VERSION_SELECT(88, 88, 48)] = VERSION_SELECT("The F-ZERO GX FILE Data on\nthe Memory Card in SLOT\nis corrupted and must be deleted.", "The F-ZERO GX FILE Data on\nthe Memory Card in SLOT\nis corrupted and must be deleted.", "This FILE Data is corrupt\nand must be deleted. ");
static char memcard_caption_data_broken_ger[] = VERSION_SELECT("DATA_BROKEN GER", "Die FILE-Daten sind\n fehlerhaft und m\374ssen\n gel\366scht werden.", "DATA_BROKEN GER");
static char memcard_caption_data_broken_fra[] = VERSION_SELECT("DATA_BROKEN FRA", "La Memory Card (carte m\351moire) dans\n le SLOT contient des donn\351es FILE\n corrompues qui doivent \352tre effac\351es.", "DATA_BROKEN FRA");
static char memcard_caption_data_broken_spa[] = VERSION_SELECT("DATA_BROKEN SPA", "Los datos FILE est\341n da\361ados\n y hay que borrarlos.", "DATA_BROKEN SPA");
static char memcard_caption_data_broken_ita[] = VERSION_SELECT("DATA_BROKEN ITA", "I dati FILE sono danneggiati\n e devono essere cancellati.", "DATA_BROKEN ITA");
static char memcard_caption_data_broken_jpn[68] = "FILE\203f\201[\203^\202\252\202\261\202\355\202\352\202\304\202\242\202\334\202\267\201B\n\203t\203@\203C\203\213\202\360\217\301[\202\265\202\345\202\244]\213\216[ \202\253\202\345]\202\265\202\334\202\267\201B";
static char memcard_caption_detach[VERSION_SELECT(72, 72, 64)] = VERSION_SELECT("The Memory Card in SLOT was removed.\nMemory Card access was stopped. ", "The Memory Card in SLOT was removed.\nMemory Card access was stopped. ", "The Memory Card was removed. \nThe operation has been stopped. ");
static char memcard_caption_detach_ger[] = VERSION_SELECT("DETACH GER", "Die Memory Card (Speicherkarte) in SLOT\n wurde entfernt. Zugriff auf die\n Memory Card (Speicherkarte)\n wurde abgebrochen.", "DETACH GER");
static char memcard_caption_detach_fra[] = VERSION_SELECT("DETACH FRA", "La Memory Card (carte m\351moire) dans\n le SLOT a \351t\351 retir\351e.\n L'acc\350s \340 la Memory Card\n (carte m\351moire) a \351t\351 annul\351.", "DETACH FRA");
static char memcard_caption_detach_spa[] = VERSION_SELECT("DETACH SPA", "Se ha extra\355do la Memory Card\n (tarjeta de memoria) de la SLOT.\n Se ha detenido el proceso.", "DETACH SPA");
static char memcard_caption_detach_ita[] = VERSION_SELECT("DETACH ITA", "La Memory Card (Scheda Memoria)\n \350 stata rimossa dallo SLOT. Interrotto\n l'accesso alla Memory Card (Scheda Memoria).", "DETACH ITA");
static char memcard_caption_detach_jpn[84] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262[\202\312]\202\251\202\352\202\334\202\265\202\275\201B\n\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\267\201B";
static char memcard_caption_nofile[VERSION_SELECT(52, 52, 32)] = VERSION_SELECT("There is no FILE Data on\nthe Memory Card in SLOT. ", "There is no FILE Data on\nthe Memory Card in SLOT. ", "There is no FILE Data in SLOT. ");
static char memcard_caption_nofile_ger[] = VERSION_SELECT("NOFILE GER", "Auf der Memory Card (Speicherkarte)\n in SLOT befinden sich keine FILE-Daten.", "NOFILE GER");
static char memcard_caption_nofile_fra[] = VERSION_SELECT("NOFILE FRA", "La Memory Card (carte m\351moire)\n dans le SLOT ne contient pas\n de donn\351es FILE.", "NOFILE FRA");
static char memcard_caption_nofile_spa[] = VERSION_SELECT("NOFILE SPA", "No existen datos FILE en la\nMemory Card (tarjeta\n de memoria) de la SLOT.", "NOFILE SPA");
static char memcard_caption_nofile_ita[] = VERSION_SELECT("NOFILE ITA", "Nella Memory Card (Scheda Memoria)\n nello SLOT non si trovano dati FILE.", "NOFILE ITA");
static char memcard_caption_nofile_jpn[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
static char memcard_caption_nofile_replay[VERSION_SELECT(56, 56, 52)] = VERSION_SELECT("There is no Replay Data on\nthe Memory Card in SLOT. ", "There is no Replay Data on\nthe Memory Card in SLOT. ", "Could not read the list of the FILE Data\nin SLOT. ");
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_replay_ger[] = VERSION_SELECT("NOFILE GER", "Auf der Memory Card (Speicherkarte)\n in SLOT befinden sich keine Replay-Daten.", "NOFILE GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_replay_fra[] = VERSION_SELECT("NOFILE FRA", "La Memory Card (carte m\351moire)\n dans le SLOT ne contient pas\n de donn\351es de la course.", "NOFILE FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_replay_spa[] = VERSION_SELECT("NOFILE SPA", "No hay de repetici\363n en la Memory Card\n (tarjeta de memoria) de la SLOT.", "NOFILE SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_replay_ita[] = VERSION_SELECT("NOFILE ITA", "Nella Memory Card (Scheda Memoria)\n nello SLOT non si trovano dati replay.", "NOFILE ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_replay_jpn[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_ghost[52] = "There is no Ghost Data on\nthe Memory Card in SLOT. ";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_ghost_ger[] = VERSION_SELECT("NOFILE GER", "Auf der Memory Card (Speicherkarte)\n in SLOT befinden sich keine Geist-Daten.", "NOFILE GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_ghost_fra[] = VERSION_SELECT("NOFILE FRA", "La Memory Card (carte m\351moire)\n dans le SLOT ne contient pas\n de donn\351es du fant\364me.", "NOFILE FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_ghost_spa[] = VERSION_SELECT("NOFILE SPA", "No hay datos de nave fantasma en la Memory Card\n (tarjeta de memoria) de la SLOT.", "NOFILE SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_ghost_ita[] = VERSION_SELECT("NOFILE ITA", "Nella Memory Card (Scheda Memoria)\n nello SLOT non si trovano dati fantasma.", "NOFILE ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_ghost_jpn[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_emblem[56] = "There is no Emblem Data on\nthe Memory Card in SLOT. ";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_emblem_ger[] = VERSION_SELECT("NOFILE GER", "Auf der Memory Card (Speicherkarte)\n in SLOT befinden sich keine Abzeichen-Daten.", "NOFILE GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_emblem_fra[] = VERSION_SELECT("NOFILE FRA", "La Memory Card (carte m\351moire)\n dans le SLOT ne contient pas\n de donn\351es de l'embl\350me.", "NOFILE FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_emblem_spa[] = VERSION_SELECT("NOFILE SPA", "No hay del escudo en la Memory Card\n (tarjeta de memoria) de la SLOT.", "NOFILE SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_emblem_ita[] = VERSION_SELECT("NOFILE ITA", "Nella Memory Card (Scheda Memoria)\n nello SLOT non si trovano dati simbolo.", "NOFILE ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nofile_emblem_jpn[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_nolist_exit[60] = "Unable to get the data list\non the Memory Card in SLOT. ";
#endif
static char memcard_caption_nolist_exit_ger[] = VERSION_SELECT("NOLIST_EXIT GER", "Die Liste der Daten konnte auf\n die Memory Card (Speicherkarte)\n in SLOT nicht gespeichert werden.", "NOLIST_EXIT GER");
static char memcard_caption_nolist_exit_fra[] = VERSION_SELECT("NOLIST_EXIT FRA", "Impossible d'obtenir la liste des\n donn\351es contenues sur la Memory\n Card (carte m\351moire) dans le SLOT.", "NOLIST_EXIT FRA");
static char memcard_caption_nolist_exit_spa[] = VERSION_SELECT("NOLIST_EXIT SPA", "No se han podido leer los\n datos de la Memory Card\n (tarjeta de memoria) de la SLOT.", "NOLIST_EXIT SPA");
static char memcard_caption_nolist_exit_ita[] = VERSION_SELECT("NOLIST_EXIT ITA", "Impossibile caricare la lista\n dei dati della Memory Card\n (Scheda Memoria) nello SLOT.", "NOLIST_EXIT ITA");
static char memcard_caption_nolist_exit_jpn[40] = "SLOT\202\314\203f\201[\203^\203\212\203X\203g\202\252\n\202\306\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B";
static char memcard_caption_list_no_exist[VERSION_SELECT(48, 48, 48)] = VERSION_SELECT("There is no data on\nthe Memory Card in SLOT. ", "There is no data on\nthe Memory Card in SLOT. ", "There is no FILE Data\nin Memory Card in SLOT. ");
static char memcard_caption_list_no_exist_ger[] = VERSION_SELECT("LIST_NO_EXIST GER", "Auf der Memory Card (Speicherkarte)\n in SLOT befinden sich keine Spielstand-Daten.", "LIST_NO_EXIST GER");
static char memcard_caption_list_no_exist_fra[] = VERSION_SELECT("LIST_NO_EXIST FRA", "Aucune donn\351e sur la Memory Card\n (carte m\351moire) dans le SLOT.", "LIST_NO_EXIST FRA");
static char memcard_caption_list_no_exist_spa[] = VERSION_SELECT("LIST_NO_EXIST SPA", "No existen en la  Memory Card\n (tarjeta de memoria) de la SLOT.", "LIST_NO_EXIST SPA");
static char memcard_caption_list_no_exist_ita[] = VERSION_SELECT("LIST_NO_EXIST ITA", "Nella Memory Card (Scheda Memoria)\n nello SLOT  non vi sono dati.", "LIST_NO_EXIST ITA");
static char memcard_caption_list_no_exist_jpn[60] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\203f\201[\203^\202\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B";
static char memcard_caption_list_end[VERSION_SELECT(60, 60, 68)] = VERSION_SELECT("The data list on the Memory Card\nin SLOT has been loaded.", "The data list on the Memory Card\nin SLOT has been loaded.", "Finished reading\nthe list of the FILE Data\non Memory Card in SLOT. ");
static char memcard_caption_list_end_ger[] = VERSION_SELECT("LIST_END GER", "Die Liste der Daten von der\n Memory Card (Speicherkarte)\n in SLOT wurde geladen.", "LIST_END GER");
static char memcard_caption_list_end_fra[] = VERSION_SELECT("LIST_END FRA", "La liste des donn\351es\n contenues sur la Memory Card\n (carte m\351moire) dans le\n SLOT a \351t\351 charg\351e.", "LIST_END FRA");
static char memcard_caption_list_end_spa[] = VERSION_SELECT("LIST_END SPA", "Se han cargado los datos\n de la Memory Card (tarjeta de\n memoria) insertada en la SLOT.", "LIST_END SPA");
static char memcard_caption_list_end_ita[] = VERSION_SELECT("LIST_END ITA", "\310 stata caricata la lista\n dei dati della Memory Card\n (Scheda Memoria) che si trova\n nello SLOT. ", "LIST_END ITA");
static char memcard_caption_list_end_jpn[60] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203f\201[\203^\203\212\203X\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B";
static char memcard_caption_check_end[VERSION_SELECT(40, 40, 16)] = VERSION_SELECT("Done checking the Memory Card in SLOT.", "Done checking the Memory Card in SLOT.", "CHECK_END_ENG");
static char memcard_caption_check_end_ger[] = VERSION_SELECT("CHECK_END GER", "\334berpr\374fung der\n Memory Card (Speicherkarte)\n in SLOT abgeschlossen.", "CHECK_END GER");
static char memcard_caption_check_end_fra[] = VERSION_SELECT("CHECK_END FRA", "V\351rification de la\n Memory Card (carte m\351moire)\n dans le SLOT termin\351e.", "CHECK_END FRA");
static char memcard_caption_check_end_spa[] = VERSION_SELECT("CHECK_END SPA", "Se ha efectuado la\n comprobaci\363n de la Memory Card\n (tarjeta de memoria) de la SLOT.", "CHECK_END SPA");
static char memcard_caption_check_end_ita[] = VERSION_SELECT("CHECK_END ITA", "Il controllo della Memory\n Card (Scheda Memoria) nello\n SLOT \350 stato completato.", "CHECK_END ITA");
static char memcard_caption_check_end_jpn[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203`\203F\203b\203N\202\252[\202\265]\217I[\202\343\202\244]\227\271[\202\350\202\345]\202\265[\202\244]\202\334\202\265\202\275\201B";
static char memcard_caption_nodel_exit[VERSION_SELECT(64, 64, 40)] = VERSION_SELECT("FILE Data deletion on the Memory Card\nin SLOT was cancelled.", "FILE Data deletion on the Memory Card\nin SLOT was cancelled.", "Did not delete the FILE Data in SLOT. ");
static char memcard_caption_nodel_exit_ger[] = VERSION_SELECT("NODEL_EXIT GER", "Der L\366schvorgang der\n FILE-Daten auf der Memory Card\n (Speicherkarte) wurde abgebrochen.", "NODEL_EXIT GER");
static char memcard_caption_nodel_exit_fra[] = VERSION_SELECT("NODEL_EXIT FRA", "L'effacement des donn\351es\n FILE sur la Memory Card (carte\n m\351moire) dans le SLOT a \351t\351 annul\351.", "NODEL_EXIT FRA");
static char memcard_caption_nodel_exit_spa[] = VERSION_SELECT("NODEL_EXIT SPA", "No se han borrado los datos FILE de\n la Memory Card (tarjeta de\n memoria) insertada en la SLOT.", "NODEL_EXIT SPA");
static char memcard_caption_nodel_exit_ita[] = VERSION_SELECT("NODEL_EXIT ITA", "La cancellazione dei dati FILE\n nella Memory Card (Scheda Memoria)\n nello SLOT \350 stata annullata.", "NODEL_EXIT ITA");
static char memcard_caption_nodel_exit_jpn[64] = "SLOT\202\314FILE\203f\201[\203^\202\314\215\355[\202\263\202\255]\217\234[\202\266\202\345]\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
static char memcard_caption_delete_end[VERSION_SELECT(56, 56, 40)] = VERSION_SELECT("1 FILE Data was erased from the Memory Card in SLOT.", "1 FILE Data was erased from the Memory Card in SLOT.", "Deleted a file in the FILE Data\nin SLOT");
static char memcard_caption_delete_end_ger[] = VERSION_SELECT("DELETE_END GER", "Von der Memory Card (Speicherkarte)\n in SLOT wurde 1 Datei der\n FILE-Daten gel\366scht.", "DELETE_END GER");
static char memcard_caption_delete_end_fra[] = VERSION_SELECT("DELETE_END FRA", "Les donn\351es FILE ont \351t\351\n effac\351es de la Memory Card\n (carte m\351moire) dans le SLOT.", "DELETE_END FRA");
static char memcard_caption_delete_end_spa[] = VERSION_SELECT("DELETE_END SPA", "Se ha borrado 1 archivo de\ndatos FILE de la Memory Card\n(tarjeta de memoria) insertada\n en la SLOT. ", "DELETE_END SPA");
static char memcard_caption_delete_end_ita[] = VERSION_SELECT("DELETE_END ITA", "Cancellato 1 file di dati\n FILE della Memory Card\n (Scheda Memoria) nello SLOT.", "DELETE_END ITA");
static char memcard_caption_delete_end_jpn[40] = "SLOT\202\314FILE\203f\201[\203^\202\360\202P\202\302\217\301[\202\257]\202\265\202\334\202\265\202\275\201B";
static char memcard_caption_format_now[VERSION_SELECT(16, 16, 16)] = VERSION_SELECT("NOW FORMATTING", "NOW FORMATTING", "Now formatting");
static char memcard_caption_format_now_ger[] = VERSION_SELECT("FORMAT_NOW GER", "FORMATIERVORGANG...", "FORMAT_NOW GER");
static char memcard_caption_format_now_fra[] = VERSION_SELECT("FORMAT_NOW FRA", "FORMATAGE EN  COURS", "FORMAT_NOW FRA");
static char memcard_caption_format_now_spa[] = VERSION_SELECT("FORMAT_NOW SPA", "FORMATEANDO...", "FORMAT_NOW SPA");
static char memcard_caption_format_now_ita[] = VERSION_SELECT("FORMAT_NOW ITA", "FORMATTAZIONE IN CORSO", "FORMAT_NOW ITA");
static char memcard_caption_format_now_jpn[16] = "NOW FORMATTING";
static char memcard_caption_save_now[VERSION_SELECT(12, 12, 12)] = VERSION_SELECT("NOW SAVING", "NOW SAVING", "Now saving");
static char memcard_caption_save_now_ger[] = VERSION_SELECT("SAVE_NOW GER", "SPEICHERVORGANG...", "SAVE_NOW GER");
static char memcard_caption_save_now_fra[] = VERSION_SELECT("SAVE_NOW FRA", "SAUVEGARDE EN COURS", "SAVE_NOW FRA");
static char memcard_caption_save_now_spa[] = VERSION_SELECT("SAVE_NOW SPA", "GUARDANDO...", "SAVE_NOW SPA");
static char memcard_caption_save_now_ita[] = VERSION_SELECT("SAVE_NOW ITA", "SALVATAGGIO IN CORSO", "SAVE_NOW ITA");
static char memcard_caption_save_now_jpn[12] = "NOW SAVING";
static char memcard_caption_list_now[VERSION_SELECT(16, 16, 24)] = VERSION_SELECT("NOW MAKING LIST", "NOW MAKING LIST", " Now reading the list");
static char memcard_caption_list_now_ger[] = VERSION_SELECT("LIST_NOW GER", "LISTE WIRD ERSTELLT...", "LIST_NOW GER");
static char memcard_caption_list_now_fra[] = VERSION_SELECT("LIST_NOW FRA", "CREATION DE LA LISTE EN COURS", "LIST_NOW FRA");
static char memcard_caption_list_now_spa[] = VERSION_SELECT("LIST_NOW SPA", "CREANDO LISTA...", "LIST_NOW SPA");
static char memcard_caption_list_now_ita[] = VERSION_SELECT("LIST_NOW ITA", "PREPARAZIONE LISTA", "LIST_NOW ITA");
static char memcard_caption_list_now_jpn[16] = "NOW MAKING LIST";
static char memcard_caption_check_now[VERSION_SELECT(16, 16, 16)] = VERSION_SELECT("NOW CHECKING", "NOW CHECKING", " Now checking");
static char memcard_caption_check_now_ger[16] = "LIST_NOW GER";
static char memcard_caption_check_now_fra[16] = "LIST_NOW FRA";
static char memcard_caption_check_now_spa[16] = "LIST_NOW SPA";
static char memcard_caption_check_now_ita[16] = "LIST_NOW ITA";
static char memcard_caption_check_now_jpn[16] = "NOW CHECKING";
static char memcard_caption_access_load[VERSION_SELECT(84, 84, 88)] = VERSION_SELECT("Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.", "Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.", "Loading FILE Data from Memory Card. \nDo not touch the Memory Card\nor the POWER Button. ");
static char memcard_caption_access_load_ger[] = VERSION_SELECT("ACCESS GER", "Zugriff auf die Memory Card (Speicherkarte) in\nSLOT. Bitte entferne nicht die Memory Card\n(Speicherkarte) und bet\344tige nicht den POWER-Schalter.", "ACCESS GER");
static char memcard_caption_access_load_fra[] = VERSION_SELECT("ACCESS FRA", "Acc\350s \340 la Memory Card (carte m\351moire) dans le\nSLOT en cours... Veuillez ne pas toucher \340 la\nMemory Card (carte m\351moire) ni au bouton POWER.", "ACCESS FRA");
static char memcard_caption_access_load_spa[] = VERSION_SELECT("ACCESS SPA", "Se van a guardar los datos. No toques\nni la Memory Card (tarjeta de\nmemoria) ni el Bot\363n POWER.", "ACCESS SPA");
static char memcard_caption_access_load_ita[] = VERSION_SELECT("ACCESS ITA", "Accesso alla Memory Card (Scheda Memoria) nello\nSLOT in corso. Non toccare la Memory Card\n(Scheda Memoria) o il pulsante POWER.", "ACCESS ITA");
static char memcard_caption_access_load_jpn[104] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202\343\202\244]\202\305\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B\n";
static char memcard_caption_access[VERSION_SELECT(84, 84, 76)] = VERSION_SELECT("Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.", "Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.", "Accessing Memory Card. \nDo not touch the Memory Card\nor the POWER Button. ");
static char memcard_caption_access_ger[] = VERSION_SELECT("ACCESS GER", "Zugriff auf die Memory Card (Speicherkarte) in\nSLOT. Bitte entferne nicht die Memory Card\n(Speicherkarte) und bet\344tige nicht den POWER-Schalter.", "ACCESS GER");
static char memcard_caption_access_fra[] = VERSION_SELECT("ACCESS FRA", "Acc\350s \340 la Memory Card (carte m\351moire) dans le\nSLOT en cours... Veuillez ne pas toucher \340 la\nMemory Card (carte m\351moire) ni au bouton POWER.", "ACCESS FRA");
static char memcard_caption_access_spa[] = VERSION_SELECT("ACCESS SPA", "Se van a guardar los datos. No toques\nni la Memory Card (tarjeta de\nmemoria) ni el Bot\363n POWER.", "ACCESS SPA");
static char memcard_caption_access_ita[] = VERSION_SELECT("ACCESS ITA", "Accesso alla Memory Card (Scheda Memoria) nello\nSLOT in corso. Non toccare la Memory Card\n(Scheda Memoria) o il pulsante POWER.", "ACCESS ITA");
static char memcard_caption_access_jpn[104] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202\343\202\244]\202\305\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B\n";
static char memcard_caption_save_query[VERSION_SELECT(44, 44, 40)] = VERSION_SELECT("OK to save FILE to the Memory Card in SLOT?", "OK to save FILE to the Memory Card in SLOT?", "Do you want to save\nFILE Data in SLOT\077");
static char memcard_caption_save_query_ger[] = VERSION_SELECT("SAVE_QUERY GER", "Sollen die FILE-Daten auf die\n Memory Card (Speicherkarte)\n in SLOT gespeichert werden\077", "SAVE_QUERY GER");
static char memcard_caption_save_query_fra[] = VERSION_SELECT("SAVE_QUERY FRA", "Voulez-vous sauvegarder les\n donn\351es FILE sur la Memory Card\n (carte m\351moire) dans le SLOT\077", "SAVE_QUERY FRA");
static char memcard_caption_save_query_spa[] = VERSION_SELECT("SAVE_QUERY SPA", "\277Seguro que deseas guardar\n los datos FILE en la Memory Card (tarjeta\n de memoria) de la SLOT\077", "SAVE_QUERY SPA");
static char memcard_caption_save_query_ita[] = VERSION_SELECT("SAVE_QUERY ITA", "Vuoi salvare i dati FILE nella\n Memory Card (Scheda\n Memoria) nello SLOT\077", "SAVE_QUERY ITA");
static char memcard_caption_save_query_jpn[44] = "SLOT\202\311FILE\202\360\203Z\201[\203u\202\265\202\304\202\340\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char memcard_caption_cannot_save[VERSION_SELECT(48, 48, 60)] = VERSION_SELECT("If you start now,\nyou will not be able to save.", "If you start now,\nyou will not be able to save.", "You can't save data if you\nstart with this Memory Card. ");
static char memcard_caption_cannot_save_ger[] = VERSION_SELECT("CANNOT_SAVE GER", "Wenn du jetzt beginnst,\n kannst du nicht mehr speichern!", "CANNOT_SAVE GER");
static char memcard_caption_cannot_save_fra[] = VERSION_SELECT("CANNOT_SAVE FRA", "Votre partie ne pourra pas \352tre\n sauvegard\351e si vous commencez maintenant.", "CANNOT_SAVE FRA");
static char memcard_caption_cannot_save_spa[] = VERSION_SELECT("CANNOT_SAVE SPA", "Si comienzas a jugar ahora,\n no podr\341s guardar datos.", "CANNOT_SAVE SPA");
static char memcard_caption_cannot_save_ita[] = VERSION_SELECT("CANNOT_SAVE ITA", "Se inizi il gioco ora\n non potrai salvare.", "CANNOT_SAVE ITA");
static char memcard_caption_cannot_save_jpn[52] = "\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215\207[\202\240\202\242]\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361";
static char memcard_caption_cannot_save_nocard[VERSION_SELECT(152, 152, 72)] = VERSION_SELECT("There are no Memory Cards inserted properly.\nPlease check connections or insert a Memory Card.\nIf you start now, you will not be able to save the game.", "There are no Memory Cards inserted properly.\nPlease check connections or insert a Memory Card.\nIf you start now, you will not be able to save the game.", "No Memory Card Detected. \nYou can't save data\nwithout a Memory Card. ");
static char memcard_caption_cannot_save_nocard_ger[] = VERSION_SELECT("CANNOT_SAVE_NOCARD GER", "Es sind keine Memory Cards (Speicherkarten)\nordnungsgem\344\337 eingesteckt. Bitte \374berpr\374fe die\nVerbindungen oder stecke eine Memory Card (Speicherkarte)\nein. Wenn du jetzt beginnst, kannst du nicht speichern.", "CANNOT_SAVE_NOCARD GER");
static char memcard_caption_cannot_save_nocard_fra[] = VERSION_SELECT("CANNOT_SAVE_NOCARD FRA", "Aucune Memory Card (carte m\351moire) n'est d\351tect\351e.\nVeuillez v\351rifier qu'une Memory Card (carte m\351moire)\nest bien ins\351r\351e. Sans Memory Card (carte m\351moire)\nvotre partie ne pourra pas \352tre sauvegard\351e.", "CANNOT_SAVE_NOCARD FRA");
static char memcard_caption_cannot_save_nocard_spa[] = VERSION_SELECT("CANNOT_SAVE_NOCARD SPA", "No se ha detectado ninguna Memory Card (tarjeta de\nmemoria). Comprueba las conexiones o inserta una Memory\nCard. Si comienzas a jugar ahora, no podr\341s guardar datos.", "CANNOT_SAVE_NOCARD SPA");
static char memcard_caption_cannot_save_nocard_ita[] = VERSION_SELECT("CANNOT_SAVE_NOCARD ITA", "Nello SLOT non \350 inserita alcuna Memory Card (Scheda\nMemoria) o la Memory Card (Scheda Memoria) non \350 inserita\ncorrettamente. Se inizi il gioco ora non potrai salvare.", "CANNOT_SAVE_NOCARD ITA");
static char memcard_caption_cannot_save_nocard_jpn[140] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215\207[\202\240\202\242]\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361";
static char memcard_caption_cannot_save_wrongdevice[VERSION_SELECT(68, 68, 44)] = VERSION_SELECT("The device in SLOT is not supported.\nPlease insert a Memory Card.", "The device in SLOT is not supported.\nPlease insert a Memory Card.", "You can't save data\nwithout a Memory Card. ");
static char memcard_caption_cannot_save_wrongdevice_ger[] = VERSION_SELECT("CANNOT_SAVE_NOCARD GER", "Das Objekt in SLOT wird nicht als\n Memory Card (Speicherkarte) anerkannt.\n Bitte stecke eine Memory Card ein.", "CANNOT_SAVE_NOCARD GER");
static char memcard_caption_cannot_save_wrongdevice_fra[] = VERSION_SELECT("CANNOT_SAVE_NOCARD FRA", "L'objet ins\351r\351 dans le SLOT\n n'est pas valide.  Remplacez-le par\n une Memory Card (carte m\351moire).", "CANNOT_SAVE_NOCARD FRA");
static char memcard_caption_cannot_save_wrongdevice_spa[] = VERSION_SELECT("CANNOT_SAVE_NOCARD SPA", "El objeto insertado en la SLOT no\n es v\341lido.  Inserta una Memory\n Card (tarjeta de memoria).", "CANNOT_SAVE_NOCARD SPA");
static char memcard_caption_cannot_save_wrongdevice_ita[] = VERSION_SELECT("CANNOT_SAVE_NOCARD ITA", "L'oggetto presente nello SLOT non\n \350 idoneo. Inserisci una Memory\n Card (Scheda Memoria) idonea.", "CANNOT_SAVE_NOCARD ITA");
static char memcard_caption_cannot_save_wrongdevice_jpn[80] = "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_game_data_not_loaded_options[VERSION_SELECT(116, 116, 32)] = VERSION_SELECT("Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was loaded,\nhas been removed.", "Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was loaded,\nhas been removed.", "This card isn't a same card. ");
static char memcard_caption_game_data_not_loaded_options_ger[] = VERSION_SELECT("GER", "Entweder konnten die Spielstand-Daten nicht geladen\n werden oder die urspr\374nglich eingesteckte Memory\n Card (Speicherkarte), von der die Spielstand-Daten\n geladen worden waren, wurde entfernt.", "GER");
static char memcard_caption_game_data_not_loaded_options_fra[] = VERSION_SELECT("FRA", "Soit le chargement de la partie a \351chou\351,\n soit la Memory Card (carte m\351moire) contenant\n la sauvegarde a \351t\351 retir\351e.", "FRA");
static char memcard_caption_game_data_not_loaded_options_spa[] = VERSION_SELECT("SPA", "No se han cargado los datos del juego o se ha\n extra\355do la Memory Card (tarjeta de memoria)\n que conten\355a dichos datos.", "SPA");
static char memcard_caption_game_data_not_loaded_options_ita[] = VERSION_SELECT("ITA", "I dati di gioco non sono stati caricati,\n oppure \350 stata rimossa la Memory Card\n (Scheda Memoria) da cui il gioco \350 stato\n caricato inizialmente.", "ITA");
static char memcard_caption_game_data_not_loaded_options_jpn[188] = "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202\310\202\242\202\251\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\n\202\305\202\315\202\240\202\350\202\334\202\271\202\361\201B(\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u\201A\n\203\215\201[\203h\202\315\201A\203I\203v\203V\203\207\203\223\202\314\203\201\203\202\203\212\201[\203J\201[\203h\n\203\201\203j\203\205\201[\202\251\202\347\211\302[\202\251]\224\\[\202\314\202\244]\202\305\202\267\201B)";
static char memcard_caption_game_data_not_loaded[VERSION_SELECT(120, 120, 32)] = VERSION_SELECT("Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was loaded,\n has been removed.", "Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was loaded,\n has been removed.", "This card isn't a same card. ");
static char memcard_caption_game_data_not_loaded_ger[] = VERSION_SELECT("GER", "Entweder konnten die Spielstand-Daten nicht geladen\n werden oder die urspr\374nglich eingesteckte Memory\n Card (Speicherkarte), von der die Spielstand-Daten\n geladen worden waren, wurde entfernt.", "GER");
static char memcard_caption_game_data_not_loaded_fra[] = VERSION_SELECT("FRA", "Soit le chargement de la partie a \351chou\351,\n soit la Memory Card (carte m\351moire) contenant\n la sauvegarde a \351t\351 retir\351e.", "FRA");
static char memcard_caption_game_data_not_loaded_spa[] = VERSION_SELECT("SPA", "No se han cargado los datos del juego o se ha\n extra\355do la Memory Card (tarjeta de memoria)\n que conten\355a dichos datos.", "SPA");
static char memcard_caption_game_data_not_loaded_ita[] = VERSION_SELECT("ITA", "I dati di gioco non sono stati caricati,\n oppure \350 stata rimossa la Memory Card\n (Scheda Memoria) da cui il gioco \350 stato\n caricato inizialmente.", "ITA");
static char memcard_caption_game_data_not_loaded_jpn[92] = "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202\310\202\242\202\251\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\n\202\305\202\315\202\240\202\350\202\334\202\271\202\361\201B";
static char memcard_caption_file[8] = "Data";
static char memcard_caption_file_ger[] = VERSION_SELECT("File GER", "Daten", "File GER");
static char memcard_caption_file_fra[] = VERSION_SELECT("File FRA", "Donn\351es", "File FRA");
static char memcard_caption_file_spa[] = VERSION_SELECT("File SPA", "datos", "File SPA");
static char memcard_caption_file_ita[] = VERSION_SELECT("File ITA", "Dati", "File ITA");
static char memcard_caption_file_jpn[8] = "\203f\201[\203^";
static char memcard_caption_system[8] = "Game";
static char memcard_caption_system_ger[] = VERSION_SELECT("System GER", "Spiel", "System GER");
static char memcard_caption_system_fra[] = VERSION_SELECT("System FRA", "de jeu", "System FRA");
static char memcard_caption_system_spa[] = VERSION_SELECT("System SPA", "del juego", "System SPA");
static char memcard_caption_system_ita[] = VERSION_SELECT("System ITA", "di gioco", "System ITA");
static char memcard_caption_system_jpn[8] = "\203Q\201[\203\200";
static char memcard_caption_debug[8] = "Debug";
static char memcard_caption_debug_ger[12] = "Debug GER";
static char memcard_caption_debug_fra[12] = "Debug FRA";
static char memcard_caption_debug_spa[12] = "Debug SPA";
static char memcard_caption_debug_ita[12] = "Debug ITA";
static char memcard_caption_debug_jpn[12] = "\203f\203o\203b\203O";
static char memcard_caption_replay[8] = "Replay";
static char memcard_caption_replay_ger[] = VERSION_SELECT("Replay GER", "Replay", "Replay GER");
static char memcard_caption_replay_fra[] = VERSION_SELECT("Replay FRA", "de la course", "Replay FRA");
static char memcard_caption_replay_spa[] = VERSION_SELECT("Replay SPA", "de repetici\363n", "Replay SPA");
static char memcard_caption_replay_ita[] = VERSION_SELECT("Replay ITA", "replay", "Replay ITA");
static char memcard_caption_replay_jpn[12] = "\203\212\203v\203\214\203C";
static char memcard_caption_emblem[8] = "Emblem";
static char memcard_caption_emblem_ger[] = VERSION_SELECT("Emblem GER", "Abzeichen", "Emblem GER");
static char memcard_caption_emblem_fra[] = VERSION_SELECT("Emblem FRA", "de l'embl\350me", "Emblem FRA");
static char memcard_caption_emblem_spa[] = VERSION_SELECT("Emblem SPA", "de escudos", "Emblem SPA");
static char memcard_caption_emblem_ita[] = VERSION_SELECT("Emblem ITA", "simbolo", "Emblem ITA");
static char memcard_caption_emblem_jpn[12] = "\203G\203\223\203u\203\214\203\200";
static char memcard_caption_ghost[8] = "Ghost";
static char memcard_caption_ghost_ger[] = VERSION_SELECT("Ghost GER", "Geist", "Ghost GER");
static char memcard_caption_ghost_fra[] = VERSION_SELECT("Ghost FRA", "du fant\364me", "Ghost FRA");
static char memcard_caption_ghost_spa[] = VERSION_SELECT("Ghost SPA", "de nave fantasma", "Ghost SPA");
static char memcard_caption_ghost_ita[] = VERSION_SELECT("Ghost ITA", "fantasma", "Ghost ITA");
#if VERSION == VERSION_PAL
static char memcard_caption_ghost_jpn[] = "\203S\201[\203X\203g";
static char memcard_caption_replay_data[] = "Replay";
static char memcard_caption_replay_data_ger[] = "Replay";
static char memcard_caption_replay_data_fra[] = "Donn\351es de la course";
static char memcard_caption_replay_data_spa[] = "Datos de repetici\363n";
static char memcard_caption_replay_data_ita[] = "Dati replay";
static char memcard_caption_replay_data_jpn[] = "\203\212\203v\203\214\203C";
static char memcard_caption_emblem_data[] = "Emblem";
static char memcard_caption_emblem_data_ger[] = "Abzeichen";
static char memcard_caption_emblem_data_fra[] = "Donn\351es de l'embl\350me";
static char memcard_caption_emblem_data_spa[] = "Datos de escudos";
static char memcard_caption_emblem_data_ita[] = "Dati simbolo";
static char memcard_caption_emblem_data_jpn[] = "\203G\203\223\203u\203\214\203\200";
static char memcard_caption_ghost_data[] = "Ghost";
static char memcard_caption_ghost_data_ger[] = "Geist";
static char memcard_caption_ghost_data_fra[] = "Donn\351es du fant\364me";
static char memcard_caption_ghost_data_spa[] = "Datos de nave fantasma";
static char memcard_caption_ghost_data_ita[] = "Dati fantasma";
#endif
static char memcard_caption_ghost_data_jpn[12] = "\203S\201[\203X\203g";
static char memcard_caption_custom[VERSION_SELECT(8, 8, 8)] = VERSION_SELECT("Garage", "Garage", "Custom");
static char memcard_caption_custom_ger[] = VERSION_SELECT("Custom GER", "Fuhrpark", "Custom GER");
static char memcard_caption_custom_fra[] = VERSION_SELECT("Custom FRA", "Donn\351es du garage", "Custom FRA");
static char memcard_caption_custom_spa[] = VERSION_SELECT("Custom SPA", "Datos del garaje", "Custom SPA");
static char memcard_caption_custom_ita[] = VERSION_SELECT("Custom ITA", "Dati Garage", "Custom ITA");
static char memcard_caption_custom_jpn[12] = "\203K\203\214\201[\203W";
static char memcard_caption_game[8] = "Game";
static char memcard_caption_game_ger[] = VERSION_SELECT("Game GER", "Spiel", "Game GER");
static char memcard_caption_game_fra[] = VERSION_SELECT("Game FRA", "Donn\351es de jeu", "Game FRA");
static char memcard_caption_game_spa[] = VERSION_SELECT("Game SPA", "Datos del juego", "Game SPA");
static char memcard_caption_game_ita[] = VERSION_SELECT("Game ITA", "Dati di gioco", "Game ITA");
#if VERSION == VERSION_PAL
static char memcard_caption_game_jpn[] = "\203Q\201[\203\200";
static char memcard_caption_of_garage[] = "Garage";
static char memcard_caption_of_garage_ger[] = "Fuhrpark";
static char memcard_caption_of_garage_fra[] = "du garage";
static char memcard_caption_of_garage_spa[] = "del garaje";
static char memcard_caption_of_garage_ita[] = "Garage";
static char memcard_caption_of_garage_jpn[] = "\203K\203\214\201[\203W";
static char memcard_caption_of_game[] = "Game";
static char memcard_caption_of_game_ger[] = "Spiel";
static char memcard_caption_of_game_fra[] = "de jeu";
static char memcard_caption_of_game_spa[] = "del juego";
static char memcard_caption_of_game_ita[] = "di gioco";
#endif
static char memcard_caption_of_game_jpn[8] = "\203Q\201[\203\200";
static char memcard_caption_not_enough_space[VERSION_SELECT(324, 324, 4)] = VERSION_SELECT("There is not enough free space on the Memory Card\nin %s to save all types of new files.\nExisting F-ZERO GX files may be erased or overwritten.\n(To manage files on the Memory Card, please go to\nthe Memory Card management screen.) In order to save\na new file, the following number of free files\nand blocks must be available:", "There is not enough free space on the Memory Card\nin %s to save all types of new files.\nExisting F-ZERO GX files may be erased or overwritten.\n(To manage files on the Memory Card, please go to\nthe Memory Card management screen.) In order to save\na new file, the following number of free files\nand blocks must be available:", "ENG");
static char memcard_caption_not_enough_space_ger[] = VERSION_SELECT("GER", "Es befindet sich nicht gen\374gend freier Platz auf der\nMemory Card (Speicherkarte) in %s, um alle neuen\nDateien zu speichern. Bereits bestehende F-ZERO Dateien k\366nnten\nevtl. gel\366scht oder \374berschrieben werden. (Bitte rufe\nden Memory Card (Speicherkarten)-Bildschirm deines Nintendo\nGameCube auf, um die Inhalte der Memory Card (Speicherkarte)\nzu verwalten.) Um eine neue Datei anzulegen, wird die\nnachstehende Anzahl an freien Dateien und Bl\366cken ben\366tigt.\nSpielstand-Daten:", "GER");
static char memcard_caption_not_enough_space_fra[] = VERSION_SELECT("FRA", "Il n'y a pas assez d'espace libre sur la Memory Card\n(carte m\351moire) dans le %s pour sauvegarder tous les\ntypes de fichiers. Les fichiers F-ZERO existants peuvent\n\352tre effac\351s ou remplac\351s. (Pour g\351rer le contenu\nde votre Memory Card (carte m\351moire), utilisez l'Ecran\nMemory Card (carte m\351moire).) L'espace libre n\351cessaire\npour sauvegarder les donn\351es varie en fonction du type de\ndonn\351es \340 sauvegarder:", "FRA");
static char memcard_caption_not_enough_space_spa[] = VERSION_SELECT("SPA", "No hay suficiente espacio libre en la Memory Card\n(tarjeta de memoria). Es posible que se borren o sobrescriban\narchivos existentes de F-ZERO. Para reorganizar el contenido\nde la Memory Card (tarjeta de memoria), ve a la pantalla\nMemory Card (tarjeta de memoria) de la consola Nintendo\nGameCube. Para guardar nuevos datos, se requiere el siguiente\nn\372mero de archivos y bloques libres:", "SPA");
static char memcard_caption_not_enough_space_ita[] = VERSION_SELECT("ITA", "Lo spazio libero nella Memory Card (Scheda Memoria) nello\n%s \350 insufficiente per salvare tutti i nuovi tipi di dati.\n\310 possibile cancellare i dati di F-ZERO che si trovano nella\nMemory Card (Scheda Memoria). Vai allo schermo Memory Card\n(Scheda Memoria) del Nintendo GameCube per organizzare i dati\ndella Memory Card (Scheda Memoria).  Dati di gioco:", "ITA");
static char memcard_caption_not_enough_space_jpn[368] = "\202\242\202\255\202\302\202\251\202\314\203f\201[\203^\202\315\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\201B\n%s\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
static char memcard_caption_file_blocks[] = VERSION_SELECT("/bcffa0a0/1/bcffffff/ File and /bcffa0a0/        /bcffffff/ Blocks", "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/            /bcffffff/ Blocks", "ENG");
static char memcard_caption_file_blocks_ger[] = VERSION_SELECT("GER", "/bcffa0a0/1/bcffffff/ Datei und /bcffa0a0/         /bcffffff/ Bl\366cke", "GER");
static char memcard_caption_file_blocks_fra[] = VERSION_SELECT("FRA", "/bcffa0a0/1/bcffffff/ fichier et /bcffa0a0/        /bcffffff/ blocs", "FRA");
static char memcard_caption_file_blocks_spa[] = VERSION_SELECT("SPA", "/bcffa0a0/1/bcffffff/ archivo y /bcffa0a0/         /bcffffff/ bloques", "SPA");
static char memcard_caption_file_blocks_ita[] = VERSION_SELECT("ITA", "/bcffa0a0/1/bcffffff/ file e     /bcffa0a0/             /bcffffff/ blocchi", "ITA");
static char memcard_caption_file_blocks_jpn[68] = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/%4d/bcffffff/\203u\203\215\203b\203N";
static char memcard_caption_file_block_range[VERSION_SELECT(68, 68, 4)] = VERSION_SELECT("/bcffa0a0/1/bcffffff/ File and /bcffa0a0/\202R\201`%2d/bcffffff/ Blocks", "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/\202R\201`%2d/bcffffff/ Blocks", "ENG");
static char memcard_caption_file_block_range_ger[] = VERSION_SELECT("GER", "/bcffa0a0/1/bcffffff/ Datei und /bcffa0a0/\202R\201`\202P\202R/bcffffff/ Bl\366cke", "GER");
static char memcard_caption_file_block_range_fra[] = VERSION_SELECT("FRA", "/bcffa0a0/1/bcffffff/ fichier et /bcffa0a0/\202R\201`\202P\202R/bcffffff/ blocs", "FRA");
static char memcard_caption_file_block_range_spa[] = VERSION_SELECT("SPA", "/bcffa0a0/1/bcffffff/ archivo y /bcffa0a0/\202R a \202P\202R/bcffffff/ bloques", "SPA");
static char memcard_caption_file_block_range_ita[] = VERSION_SELECT("ITA", "/bcffa0a0/1/bcffffff/ file e da /bcffa0a0/\202R a \202P\202R/bcffffff/ blocchi", "ITA");
static char memcard_caption_file_block_range_jpn[72] = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/\202R\201`%2d/bcffffff/\203u\203\215\203b\203N";
static char memcard_caption_no_memory_card[VERSION_SELECT(56, 56, 16)] = VERSION_SELECT("No Memory Card in SLOT.\nPlease insert a Memory Card.", "No Memory Card in SLOT.\nPlease insert a Memory Card.", "NO MEMORY CARD");
static char memcard_caption_no_memory_card_ger[] = VERSION_SELECT("GER", "Es befindet sich keine Memory Card\n (Speicherkarte) in SLOT.\n Bitte stecke eine Memory\n Card (Speicherkarte) ein.", "GER");
static char memcard_caption_no_memory_card_fra[] = VERSION_SELECT("FRA", "Aucune Memory Card (carte m\351moire)\n n'est d\351tect\351e. Veuillez ins\351rer\n une Memory Card (carte m\351moire).", "FRA");
static char memcard_caption_no_memory_card_spa[] = VERSION_SELECT("SPA", "No se ha detectado ninguna Memory Card\n (tarjeta de memoria) en la SLOT.\n Inserta una Memory Card.", "SPA");
static char memcard_caption_no_memory_card_ita[] = VERSION_SELECT("ITA", "Nello SLOT non \350 inserita alcuna\n Memory Card (Scheda Memoria). Inserisci\n una Memory Card (Scheda Memoria).", "ITA");
static char memcard_caption_no_memory_card_jpn[88] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_save[8] = "SAVE";
static char memcard_caption_save_ger[] = VERSION_SELECT("GER", "SPEICHERN", "GER");
static char memcard_caption_save_fra[] = VERSION_SELECT("FRA", "SAUVEGARDER", "FRA");
static char memcard_caption_save_spa[] = VERSION_SELECT("SPA", "GUARDAR", "SPA");
static char memcard_caption_save_ita[] = VERSION_SELECT("ITA", "SALVA", "ITA");
static char memcard_caption_save_jpn[8] = "\203Z\201[\203u";
static char memcard_caption_load[8] = "LOAD";
static char memcard_caption_load_ger[] = VERSION_SELECT("GER", "LADEN", "GER");
static char memcard_caption_load_fra[] = VERSION_SELECT("FRA", "CHARGER", "FRA");
static char memcard_caption_load_spa[] = VERSION_SELECT("SPA", "CARGAR", "SPA");
static char memcard_caption_load_ita[] = VERSION_SELECT("ITA", "CARICA", "ITA");
static char memcard_caption_load_jpn[8] = "\203\215\201[\203h";
static char memcard_caption_copy[8] = "COPY";
static char memcard_caption_copy_ger[] = VERSION_SELECT("GER", "KOPIEREN", "GER");
static char memcard_caption_copy_fra[] = VERSION_SELECT("FRA", "COPIER", "FRA");
static char memcard_caption_copy_spa[] = VERSION_SELECT("SPA", "COPIAR", "SPA");
static char memcard_caption_copy_ita[] = VERSION_SELECT("ITA", "COPIA", "ITA");
static char memcard_caption_copy_jpn[8] = "\203R\203s\201[";
static char memcard_caption_erase[VERSION_SELECT(8, 8, 4)] = VERSION_SELECT("ERASE", "ERASE", "DEL");
static char memcard_caption_erase_ger[] = VERSION_SELECT("GER", "L\326SCHEN", "GER");
static char memcard_caption_erase_fra[] = VERSION_SELECT("FRA", "EFFACER", "FRA");
static char memcard_caption_erase_spa[] = VERSION_SELECT("SPA", "BORRAR", "SPA");
static char memcard_caption_erase_ita[] = VERSION_SELECT("ITA", "CANCELLA", "ITA");
static char memcard_caption_erase_jpn[8] = "\202\257 \202\267";
static char memcard_caption_card_unusable[VERSION_SELECT(52, 52, 28)] = VERSION_SELECT("This Memory Card cannot be used.\nPlease remove it. ", "This Memory Card cannot be used.\nPlease remove it. ", "This memory card can't use");
static char memcard_caption_card_unusable_ger[] = VERSION_SELECT("GER", "Diese Memory Card (Speicherkarte)\n kann nicht verwendet werden.\n Bitte entferne sie aus SLOT.", "GER");
static char memcard_caption_card_unusable_fra[] = VERSION_SELECT("FRA", "La Memory Card (carte m\351moire)\n dans le SLOT ne peut \352tre\n utilis\351e.  Veuillez la retirer du SLOT. ", "FRA");
static char memcard_caption_card_unusable_spa[] = VERSION_SELECT("SPA", "No se puede utilizar esta Memory Card\n (tarjeta de memoria).\n Extr\341ela de la SLOT.", "SPA");
static char memcard_caption_card_unusable_ita[] = VERSION_SELECT("ITA", "L'oggetto presente non \350 idoneo.\n Inserisci una Memory Card\n (Scheda Memoria) idonea.", "ITA");
static char memcard_caption_card_unusable_jpn[84] = "\202\261\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\224\262[\202\312]\202\242\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_access_slot_a[VERSION_SELECT(84, 84, 28)] = VERSION_SELECT("Accessing the Memory Card in Slot A. Do not touch the Memory Card or POWER Button.", "Accessing the Memory Card in Slot A. Do not touch the Memory Card or POWER Button.", "This memory card can't use");
static char memcard_caption_access_slot_a_ger[] = VERSION_SELECT("GER", "Zugriff auf die Memory Card (Speicherkarte) in Steckplatz A. Bitte entferne nicht die Memory Card (Speicherkarte) und bet\344tige nicht den POWER-Schalter.", "GER");
static char memcard_caption_access_slot_a_fra[] = VERSION_SELECT("FRA", "Acc\350s \340 la Memory Card (carte m\351moire) dans le Slot A en cours... Veuillez ne pas toucher \340 la Memory Card (carte m\351moire) ni au bouton POWER.", "FRA");
static char memcard_caption_access_slot_a_spa[] = VERSION_SELECT("SPA", "Se van a guardar los datos. No toques ni la Memory Card (tarjeta de memoria) ni el Bot\363n POWER.", "SPA");
static char memcard_caption_access_slot_a_ita[] = VERSION_SELECT("ITA", "Accesso alla Memory Card (Scheda Memoria) nello Slot A in corso. Non toccare la Memory Card (Scheda Memoria) o il pulsante POWER.", "ITA");
static char memcard_caption_access_slot_a_jpn[76] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267\201B\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d\214\271\202\311\220G\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_saving[8] = "Saving";
static char memcard_caption_saving_ger[] = VERSION_SELECT("GER", "SPEICHERN", "GER");
static char memcard_caption_saving_fra[] = VERSION_SELECT("FRA", "Sauvegarde en cours", "FRA");
static char memcard_caption_saving_spa[] = VERSION_SELECT("SPA", "Guardando", "SPA");
static char memcard_caption_saving_ita[] = VERSION_SELECT("ITA", "Salvataggio", "ITA");
static char memcard_caption_saving_jpn[12] = "\203Z\201[\203u\222\206";
static char memcard_caption_broken_files[VERSION_SELECT(64, 64, 48)] = VERSION_SELECT("Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\n", "Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\n", "There is no FILE Data\nin Memory Card in SLOT. ");
static char memcard_caption_broken_files_ger[] = VERSION_SELECT("LIST_NO_EXIST GER", "Einige F-ZERO GX Daten auf\n der Memory Card (Speicherkarte)\n in SLOT sind fehlerhaft.", "LIST_NO_EXIST GER");
static char memcard_caption_broken_files_fra[] = VERSION_SELECT("LIST_NO_EXIST FRA", "Certains fichiers F-ZERO GX\n sur la Memory Card (carte m\351moire)\n dans le SLOT sont corrompus.", "LIST_NO_EXIST FRA");
static char memcard_caption_broken_files_spa[] = VERSION_SELECT("LIST_NO_EXIST SPA", "Algunos archivos de F-ZERO GX\n contenidos en la Memory Card (tarjeta de\n memoria) de la SLOT est\341n da\361ados.", "LIST_NO_EXIST SPA");
static char memcard_caption_broken_files_ita[] = VERSION_SELECT("LIST_NO_EXIST ITA", "Alcuni dati di F-ZERO GX nella\n Memory Card (Scheda Memoria)\n nello SLOT sono danneggiati.", "LIST_NO_EXIST ITA");
static char memcard_caption_broken_files_jpn[220] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\203f\201[\203^\202\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B\n(\202\261\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202\264\202\242]\202\265\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\202\250\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)";
static char memcard_caption_list_end_broken[VERSION_SELECT(124, 124, 68)] = VERSION_SELECT("The data list on the Memory Card in SLOT\nhas been read. (Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.)", "The data list on the Memory Card in SLOT\nhas been read. (Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.)", "Finished reading\nthe list of the FILE Data\non Memory Card in SLOT. ");
static char memcard_caption_list_end_broken_ger[] = VERSION_SELECT("LIST_END GER", "Die Liste der Daten von der Memory Card\n(Speicherkarte) in SLOT wurde gelesen.\n(Einige F-ZERO GX Dateien auf der Memory Card\n(Speicherkarte) in SLOT sind fehlerhaft.", "LIST_END GER");
static char memcard_caption_list_end_broken_fra[] = VERSION_SELECT("LIST_END FRA", "La liste des donn\351es contenues sur la Memory\nCard (carte m\351moire) dans le SLOT a \351t\351 lue.\nCertains fichiers F-ZERO GX sur la Memory Card\n(carte m\351moire) dans le SLOT sont corrompus.", "LIST_END FRA");
static char memcard_caption_list_end_broken_spa[] = VERSION_SELECT("LIST_END SPA", "Se han le\355do los datos de la Memory Card\n(tarjeta de memoria) de la SLOT. La Memory Card\nde la SLOT contiene archivos da\361ados de\nF-ZERO GX. ", "LIST_END SPA");
static char memcard_caption_list_end_broken_ita[] = VERSION_SELECT("LIST_END ITA", "La lista dei dati della Memory Card (Scheda\nMemoria) nello SLOT \350 stata caricata. Alcuni\ndati nella Memory Card (Scheda Memoria) nello\nSLOT sono danneggiati.", "LIST_END ITA");
static char memcard_caption_list_end_broken_jpn[224] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203f\201[\203^\203\212\203X\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B\n(\202\261\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202\264\202\242]\202\265\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\202\250\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)";
static char memcard_caption_broken_files_options[VERSION_SELECT(112, 112, 4)] = VERSION_SELECT("Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\nPlease go to Options to manage the Memory Card.", "Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\nPlease go to Options to manage the Memory Card.", "ENG");
#if VERSION != VERSION_JPN
static char memcard_caption_broken_files_options_ger[] = VERSION_SELECT("LIST_NO_EXIST GER", "Einige F-ZERO GX Dateien auf der Memory\nCard (Speicherkarte) in SLOT sind fehlerhaft.\nDu kannst unter dem Men\374punkt Optionen die\nDaten der Memory Card (Speicherkarte) verwalten.", "LIST_NO_EXIST GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_files_options_fra[] = VERSION_SELECT("LIST_NO_EXIST FRA", "Certains fichiers F-ZERO GX sur la Memory Card\n(carte m\351moire) dans le SLOT sont corrompus.\nPour g\351rer le contenu de votre Memory Card\n(carte m\351moire), utilisez l'Ecran Memory Card\n(carte m\351moire) depuis le menu d'options. ", "LIST_NO_EXIST FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_files_options_spa[] = VERSION_SELECT("LIST_NO_EXIST SPA", "La Memory Card (tarjeta de memoria) de la SLOT\ncontiene archivos da\361ados de F-ZERO GX. Ve a\nOptions para reorganizar la Memory\nCard (tarjeta de memoria). ", "LIST_NO_EXIST SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_files_options_ita[] = VERSION_SELECT("LIST_NO_EXIST ITA", "Alcuni dati nella Memory Card (Scheda Memoria)\nnello SLOT sono danneggiati. Per organizzare\nla Memory Card (Scheda Memoria) vai allo\nschermo Memory Card (Scheda Memoria)\ndal menu Opzioni.", "LIST_NO_EXIST ITA");
#endif
#if VERSION != VERSION_JPN
static u8 memcard_caption_broken_files_options_jpn[4] = {0x00, 0x00, 0x00, 0x00};
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_list_end_broken_options[168] = "The data list on the Memory Card in SLOT\nhas been read. (Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\nPlease go to Options manage the Memory Card.)";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_list_end_broken_options_ger[] = VERSION_SELECT("LIST_END GER", "Die Liste der Daten von der Memory Card\n(Speicherkarte) in SLOT wurde gelesen.\n(Einige F-ZERO GX Dateien auf der Memory Card\n(Speicherkarte) in SLOT sind fehlerhaft. Du\nkannst unter dem Men\374punkt Optionen die\nDaten der Memory Card (Speicherkarte) verwalten)", "LIST_END GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_list_end_broken_options_fra[] = VERSION_SELECT("LIST_END FRA", "La liste des donn\351es contenues sur la\nMemory Card (carte m\351moire) dans le SLOT\na \351t\351 lue. Certains fichiers F-ZERO GX\nsur la Memory Card (carte m\351moire) dans le\nSLOT sont corrompus. Pour g\351rer le contenu de\nvotre Memory Card (carte m\351moire), utilisez\nl'Ecran Memory Card (carte m\351moire) depuis\nle menu d'options.", "LIST_END FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_list_end_broken_options_spa[] = VERSION_SELECT("LIST_END SPA", "Se han le\355do los datos de la Memory Card\n(tarjeta de memoria) de la SLOT. (La Memory Card de\nla SLOT contiene archivos da\361ados de F-ZERO GX.\nVe a Options para reorganizar la Memory Card\n(tarjeta de memoria).", "LIST_END SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_list_end_broken_options_ita[] = VERSION_SELECT("LIST_END ITA", "Alcuni dati nella Memory Card (Scheda Memoria)\nnello SLOT sono danneggiati. Per organizzare la\nMemory Card (Scheda Memoria) vai allo schermo\nMemory Card (Scheda Memoria) dal menu Opzioni.", "LIST_END ITA");
#endif
#if VERSION != VERSION_JPN
static u8 memcard_caption_list_end_broken_options_jpn[4] = {0x00, 0x00, 0x00, 0x00};
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_original_card_missing[168] = "No Memory Card found in Slot A. Please re-insert the\noriginal Memory Card from which the Game data was loaded.\n\203\237 Button \201c Retry\n\203\240 Button \201c Continue without saving";
#endif
static char memcard_caption_original_card_missing_ger[] = VERSION_SELECT("LIST_END GER", "Es befindet sich keine Memory Card (Speicherkarte)\nin Slot A. Bitte stecke die urspr\374ngliche\nMemory Card (Speicherkarte), von der die\nSpielstand-Daten geladen wurden, wieder ein.\n\203\237-Knopf: Wiederholen\n\203\240-Knopf: Ohne Speichern fortfahren", "LIST_END GER");
static char memcard_caption_original_card_missing_fra[] = VERSION_SELECT("LIST_END FRA", "Aucune Memory Card (carte m\351moire) n'est\nd\351tect\351e dans le Slot A. Veuillez ins\351rer\nla Memory Card (carte m\351moire) contenant la\nsauvegarde utilis\351e pour la partie en cours.\n\203\237 - R\351essayer\n\203\240 - Continuer sans sauvegarder", "LIST_END FRA");
static char memcard_caption_original_card_missing_spa[] = VERSION_SELECT("LIST_END SPA", "No se ha detectado ninguna Memory Card\n(tarjeta de memoria) en la Ranura A. Inserta la\nMemory Card que contiene los datos del juego.\n\203\237: volver a intentar\n\203\240: continuar sin guardar", "LIST_END SPA");
static char memcard_caption_original_card_missing_ita[] = VERSION_SELECT("LIST_END ITA", "Nello Slot A non \350 inserita alcuna Memory\nCard (Scheda Memoria). Inserisci la Memory Card\n(Scheda memoria) originale dalla quale sono\nstati caricati i dati di gioco.\n\203\237: Riprova\n\203\240: Continua senza salvare ", "LIST_END ITA");
static char memcard_caption_original_card_missing_jpn[184] = "\203X\203\215\203b\203g\202`\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262[\202\312]\202\251\202\352\202\304\202\242\202\334\202\267\201B\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n\203X\203\215\203b\203g\202`\202\311\202\263\202\265\202\304\203\237\203{\203^\203\223\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\203L\203\203\203\223\203Z\203\213\202\267\202\351\202\311\202\315\203\240\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char memcard_caption_delete_query[VERSION_SELECT(40, 40, 4)] = VERSION_SELECT("Are you sure you\nwant to delete this?", "Are you sure you\nwant to delete this?", "ENG");
static char memcard_caption_delete_query_ger[] = VERSION_SELECT("LIST_END GER", "M\366chtest du das\n wirklich l\366schen\077", "LIST_END GER");
static char memcard_caption_delete_query_fra[] = VERSION_SELECT("LIST_END FRA", "Confirmer l'effacement\077", "LIST_END FRA");
static char memcard_caption_delete_query_spa[] = VERSION_SELECT("LIST_END SPA", "\277Seguro que quieres\n borrar estos datos\077", "LIST_END SPA");
static char memcard_caption_delete_query_ita[] = VERSION_SELECT("LIST_END ITA", "Questi dati di gioco\n verranno cancellati.\nVuoi proseguire\077", "LIST_END ITA");
static char memcard_caption_delete_query_jpn[48] = "\226{[\202\331\202\361]\223\226[\202\306\202\244]\202\311\217\301[\202\257]\202\265\202\304\202\340\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?";
static char memcard_caption_not_memory_card[VERSION_SELECT(72, 72, 4)] = VERSION_SELECT("The device in SLOT is not a Memory Card.\nPlease insert a Memory Card.", "The device in SLOT is not a Memory Card.\nPlease insert a Memory Card.", "ENG");
static char memcard_caption_not_memory_card_ger[] = VERSION_SELECT("LIST_END GER", "Das Objekt in SLOT wird nicht als\n Memory Card (Speicherkarte) anerkannt.\n Bitte stecke eine Memory Card\n (Speicherkarte) ein.", "LIST_END GER");
static char memcard_caption_not_memory_card_fra[] = VERSION_SELECT("LIST_END FRA", "L'objet ins\351r\351 dans\n le SLOT n'est pas valide.\n  Remplacez-le par une Memory\n Card (carte m\351moire).", "LIST_END FRA");
static char memcard_caption_not_memory_card_spa[] = VERSION_SELECT("LIST_END SPA", "El objeto insertado en la\n SLOT no es v\341lido.\n Inserta una Memory\n Card (tarjeta de memoria). ", "LIST_END SPA");
static char memcard_caption_not_memory_card_ita[] = VERSION_SELECT("LIST_END ITA", "L'oggetto presente nello SLOT\n non \350 idoneo.\n Inserisci una Memory\n Card (Scheda Memoria) idonea.", "LIST_END ITA");
static char memcard_caption_not_memory_card_jpn[104] = "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n\202\261\202\314\202\334\202\334\202\305\202\315\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333[\202\331]\221\266[\202\274\202\361]\202\305\202\253\202\334\202\271\202\361\201B";
static char memcard_caption_emblem_not_saved[VERSION_SELECT(56, 56, 4)] = VERSION_SELECT("Created Emblems cannot be\nsaved to this Memory Card.", "Created Emblems cannot be\nsaved to this Memory Card.", "ENG");
static char memcard_caption_emblem_not_saved_ger[] = VERSION_SELECT("LIST_END GER", "Die erstellten Abzeichen k\366nnen\n nicht auf diese Memory Card\n (Speicherkarte) gespeichert werden.", "LIST_END GER");
static char memcard_caption_emblem_not_saved_fra[] = VERSION_SELECT("LIST_END FRA", "Les embl\350mes cr\351\351s ne\n peuvent pas \352tre sauvegard\351s\n  sur la Memory Card (carte m\351moire).", "LIST_END FRA");
static char memcard_caption_emblem_not_saved_spa[] = VERSION_SELECT("LIST_END SPA", "No se pueden guardar los\n escudos que has creado en esta\n Memory Card (tarjeta de memoria).", "LIST_END SPA");
static char memcard_caption_emblem_not_saved_ita[] = VERSION_SELECT("LIST_END ITA", "I simboli creati non possono\n essere salvati nella Memory\n Card (Scheda Memoria).", "LIST_END ITA");
static char memcard_caption_emblem_not_saved_jpn[72] = "\202\261\202\314\202\334\202\334\202\305\202\315\203G\203\223\203u\203\214\203\200\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333[\202\331]\221\266[\202\274\202\361]\202\305\202\253\202\334\202\271\202\361\201B";
static char memcard_caption_overwrite_slot_query[44] = "The FILE Data exists in SLOT. \nOverwrite?";
static char memcard_caption_overwrite_slot_query_ger[] = VERSION_SELECT("OVERWRITE_QUERY GER", "In SLOT gibt es bereits FILE-Daten.\n Sollen diese \374berschrieben\n werden\077", "OVERWRITE_QUERY GER");
static char memcard_caption_overwrite_slot_query_fra[] = VERSION_SELECT("OVERWRITE_QUERY FRA", "La Memory Card (carte m\351moire)\n dans le SLOT contient d\351j\340 des\n donn\351es FILE. Remplacer\n la sauvegarde\077", "OVERWRITE_QUERY FRA");
static char memcard_caption_overwrite_slot_query_spa[] = VERSION_SELECT("OVERWRITE_QUERY SPA", "Ya existen datos FILE en la SLOT.\n \277Deseas sobrescribirlos\077", "OVERWRITE_QUERY SPA");
static char memcard_caption_overwrite_slot_query_ita[] = VERSION_SELECT("OVERWRITE_QUERY ITA", "Nella Memory Card (Scheda Memoria)\n nello SLOT vi sono gi\340\n dati FILE. Vuoi sovrascriverli\077", "OVERWRITE_QUERY ITA");
static char memcard_caption_overwrite_slot_query_jpn[48] = "    \217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H    ";
#if VERSION != VERSION_JPN
static char memcard_caption_new_create[20] = "Create a New File";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_ger[] = VERSION_SELECT("NEW_CREATE GER", "Neue Spielstand-Daten erstellen.", "NEW_CREATE GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_fra[] = VERSION_SELECT("NEW_CREATE FRA", "Cr\351er un nouveau fichier", "NEW_CREATE FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_spa[] = VERSION_SELECT("NEW_CREATE SPA", "Crear un nuevo archivo", "NEW_CREATE SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_ita[] = VERSION_SELECT("NEW_CREATE ITA", "Crea nuovi dati di gioco.", "NEW_CREATE ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_jpn[12] = "\220V\213K\215\354\220\254";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_do[20] = "Create a new file.";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_do_ger[] = VERSION_SELECT("NEW_CREATE_DO GER", "Neue Spielstand-Daten erstellen.", "NEW_CREATE_DO GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_do_fra[] = VERSION_SELECT("NEW_CREATE_DO FRA", "Cr\351er un nouveau fichier", "NEW_CREATE_DO FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_do_spa[] = VERSION_SELECT("NEW_CREATE_DO SPA", "Crea un nuevo archivo.", "NEW_CREATE_DO SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_do_ita[] = VERSION_SELECT("NEW_CREATE_DO ITA", "Crea nuovi dati di gioco.", "NEW_CREATE_DO ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_do_jpn[32] = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\265\202\334\202\267\201B";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_dont[28] = "Cannot create a new file.";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_dont_ger[] = VERSION_SELECT("NEW_CREATE_DONT GER", "Es konnten keine neuen Spielstand-Daten erstellt werden.", "NEW_CREATE_DONT GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_dont_fra[] = VERSION_SELECT("NEW_CREATE_DONT FRA", "La cr\351ation du fichier a \351chou\351.", "NEW_CREATE_DONT FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_dont_spa[] = VERSION_SELECT("NEW_CREATE_DONT SPA", "No se puede crear un nuevo archivo.", "NEW_CREATE_DONT SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_dont_ita[] = VERSION_SELECT("NEW_CREATE_DONT ITA", "Non \350 possibile creare nuovi dati di gioco.", "NEW_CREATE_DONT ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_new_create_dont_jpn[36] = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\305\202\253\202\334\202\271\202\361\201B";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_space[32] = "%d block(s) of space available.";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_space_ger[] = VERSION_SELECT("FREE_SPACE GER", "Freie Bl\366cke zur Verf\374gung: %d.", "FREE_SPACE GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_space_fra[] = VERSION_SELECT("FREE_SPACE FRA", "%d bloc(s) libre(s) disponible(s).", "FREE_SPACE FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_space_spa[] = VERSION_SELECT("FREE_SPACE SPA", "Bloques libres: %d", "FREE_SPACE SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_space_ita[] = VERSION_SELECT("FREE_SPACE ITA", "Blocchi disponibili: %d.", "FREE_SPACE ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_space_jpn[20] = "\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_need_space[52] = "%d block(s) needed. (%d free block(s) available)";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_need_space_ger[] = VERSION_SELECT("FREE_NEED_SPACE GER", "Ben\366tigte Bl\366cke: %d (freie Bl\366cke zur Verf\374gung: %d)", "FREE_NEED_SPACE GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_need_space_fra[] = VERSION_SELECT("FREE_NEED_SPACE FRA", "%d blocs n\351cessaires. %d bloc(s) libre(s) disponible(s).", "FREE_NEED_SPACE FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_need_space_spa[] = VERSION_SELECT("FREE_NEED_SPACE SPA", "Bloques requeridos: %d (Bloques disponibles: %d)", "FREE_NEED_SPACE SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_need_space_ita[] = VERSION_SELECT("FREE_NEED_SPACE ITA", "Blocchi necessari: %d. Blocchi disponibili: %d.", "FREE_NEED_SPACE ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_free_need_space_jpn[36] = "%d\203u\203\215\203b\203N\225K\227v(\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N)";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file[16] = "Corrupt File";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_ger[] = VERSION_SELECT("BROKEN_FILE GER", "Fehlerhafte Datei", "BROKEN_FILE GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_fra[] = VERSION_SELECT("BROKEN_FILE FRA", "Fichier corrompu", "BROKEN_FILE FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_spa[] = VERSION_SELECT("BROKEN_FILE SPA", "Archivo da\361ado", "BROKEN_FILE SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_ita[] = VERSION_SELECT("BROKEN_FILE ITA", "Dati danneggiati", "BROKEN_FILE ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_jpn[16] = "\211\363\202\352\202\275\203t\203@\203C\203\213";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_del[44] = "This file is corrupted and must be deleted.";
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_del_ger[] = VERSION_SELECT("BROKEN_FILE_DEL GER", "Die Datei ist fehlerhaft und muss gel\366scht werden.", "BROKEN_FILE_DEL GER");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_del_fra[] = VERSION_SELECT("BROKEN_FILE_DEL FRA", "Ce fichier est corrompu et doit \352tre effac\351.", "BROKEN_FILE_DEL FRA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_del_spa[] = VERSION_SELECT("BROKEN_FILE_DEL SPA", "Este archivo contiene datos\nda\361ados y hay que eliminarlo.", "BROKEN_FILE_DEL SPA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_del_ita[] = VERSION_SELECT("BROKEN_FILE_DEL ITA", "Questi dati sono danneggiati\ne devono essere cancellati.", "BROKEN_FILE_DEL ITA");
#endif
#if VERSION != VERSION_JPN
static char memcard_caption_broken_file_del_jpn[52] = "\202\261\202\314\203t\203@\203C\203\213\202\315\211\363\202\352\202\304\202\242\202\351\202\314\202\305\217\301\202\267\225K\227v\202\252\202\240\202\350\202\334\202\267\201B";
#endif
#if VERSION == VERSION_PAL
static char memcard_caption_access_complete[] = "ACCESS COMPLETE";
static char memcard_caption_access_complete_ger[] = "ZUGRIFF ABGESCHLOSSEN!";
static char memcard_caption_access_complete_fra[] = "ACCES TERMINE";
static char memcard_caption_access_complete_spa[] = "ACCESO COMPLETO";
static char memcard_caption_access_complete_ita[] = "ACCESSO COMPLETO";
static char memcard_caption_access_complete_jpn[4] = "";
static char memcard_caption_warning[] = "WARNING";
static char memcard_caption_warning_ger[] = "ACHTUNG!";
static char memcard_caption_warning_fra[] = "ATTENTION";
static char memcard_caption_warning_spa[] = "AVISO";
static char memcard_caption_warning_ita[] = "ATTENZIONE";
static char memcard_caption_warning_jpn[4] = "";
#endif
#if VERSION == VERSION_JPN
static char *memcard_captions[100][6] = {
    memcard_caption_nocard, memcard_caption_nocard_ger, memcard_caption_nocard_fra, memcard_caption_nocard_spa, memcard_caption_nocard_ita, memcard_caption_nocard_jpn,
    memcard_caption_wrongdevice, memcard_caption_wrongdevice_ger, memcard_caption_wrongdevice_fra, memcard_caption_wrongdevice_spa, memcard_caption_wrongdevice_ita, memcard_caption_wrongdevice_jpn,
    memcard_caption_fatal, memcard_caption_fatal_ger, memcard_caption_fatal_fra, memcard_caption_fatal_spa, memcard_caption_fatal_ita, memcard_caption_fatal_jpn,
    memcard_caption_version, memcard_caption_version_ger, memcard_caption_version_fra, memcard_caption_version_spa, memcard_caption_version_ita, memcard_caption_version_jpn,
    memcard_caption_load_retry, memcard_caption_load_retry_ger, memcard_caption_load_retry_fra, memcard_caption_load_retry_spa, memcard_caption_load_retry_ita, memcard_caption_load_retry_jpn,
    memcard_caption_save_retry, memcard_caption_save_retry_ger, memcard_caption_save_retry_fra, memcard_caption_save_retry_spa, memcard_caption_save_retry_ita, memcard_caption_save_retry_jpn,
    memcard_caption_list_retry, memcard_caption_list_retry_ger, memcard_caption_list_retry_fra, memcard_caption_list_retry_spa, memcard_caption_list_retry_ita, memcard_caption_list_retry_jpn,
    memcard_caption_delete_retry, memcard_caption_delete_retry_ger, memcard_caption_delete_retry_fra, memcard_caption_delete_retry_spa, memcard_caption_delete_retry_ita, memcard_caption_delete_retry_jpn,
    memcard_caption_check_retry, memcard_caption_check_retry_ger, memcard_caption_check_retry_fra, memcard_caption_check_retry_spa, memcard_caption_check_retry_ita, memcard_caption_check_retry_jpn,
    memcard_caption_load_retry_choice, memcard_caption_load_retry_choice_ger, memcard_caption_load_retry_choice_fra, memcard_caption_load_retry_choice_spa, memcard_caption_load_retry_choice_ita, memcard_caption_load_retry_choice_jpn,
    memcard_caption_save_retry_choice, memcard_caption_save_retry_choice_ger, memcard_caption_save_retry_choice_fra, memcard_caption_save_retry_choice_spa, memcard_caption_save_retry_choice_ita, memcard_caption_save_retry_choice_jpn,
    memcard_caption_list_retry_choice, memcard_caption_list_retry_choice_ger, memcard_caption_list_retry_choice_fra, memcard_caption_list_retry_choice_spa, memcard_caption_list_retry_choice_ita, memcard_caption_list_retry_choice_jpn,
    memcard_caption_delete_retry_choice, memcard_caption_delete_retry_choice_ger, memcard_caption_delete_retry_choice_fra, memcard_caption_delete_retry_choice_spa, memcard_caption_delete_retry_choice_ita, memcard_caption_delete_retry_choice_jpn,
    memcard_caption_check_retry_choice, memcard_caption_check_retry_choice_ger, memcard_caption_check_retry_choice_fra, memcard_caption_check_retry_choice_spa, memcard_caption_check_retry_choice_ita, memcard_caption_check_retry_choice_jpn,
    memcard_caption_press_a, memcard_caption_press_a_ger, memcard_caption_press_a_fra, memcard_caption_press_a_spa, memcard_caption_press_a_ita, memcard_caption_press_a_jpn,
    memcard_caption_delete_file, memcard_caption_delete_file_ger, memcard_caption_delete_file_fra, memcard_caption_delete_file_spa, memcard_caption_delete_file_ita, memcard_caption_delete_file_jpn,
    memcard_caption_load_choice, memcard_caption_load_choice_ger, memcard_caption_load_choice_fra, memcard_caption_load_choice_spa, memcard_caption_load_choice_ita, memcard_caption_load_choice_jpn,
    memcard_caption_save_choice, memcard_caption_save_choice_ger, memcard_caption_save_choice_fra, memcard_caption_save_choice_spa, memcard_caption_save_choice_ita, memcard_caption_save_choice_jpn,
    memcard_caption_list_choice, memcard_caption_list_choice_ger, memcard_caption_list_choice_fra, memcard_caption_list_choice_spa, memcard_caption_list_choice_ita, memcard_caption_list_choice_jpn,
    memcard_caption_delete_choice, memcard_caption_delete_choice_ger, memcard_caption_delete_choice_fra, memcard_caption_delete_choice_spa, memcard_caption_delete_choice_ita, memcard_caption_delete_choice_jpn,
    memcard_caption_check_choice, memcard_caption_check_choice_ger, memcard_caption_check_choice_fra, memcard_caption_check_choice_spa, memcard_caption_check_choice_ita, memcard_caption_check_choice_jpn,
    memcard_caption_load_retry_format, memcard_caption_load_retry_format_ger, memcard_caption_load_retry_format_fra, memcard_caption_load_retry_format_spa, memcard_caption_load_retry_format_ita, memcard_caption_load_retry_format_jpn,
    memcard_caption_save_retry_format, memcard_caption_save_retry_format_ger, memcard_caption_save_retry_format_fra, memcard_caption_save_retry_format_spa, memcard_caption_save_retry_format_ita, memcard_caption_save_retry_format_jpn,
    memcard_caption_list_retry_format, memcard_caption_list_retry_format_ger, memcard_caption_list_retry_format_fra, memcard_caption_list_retry_format_spa, memcard_caption_list_retry_format_ita, memcard_caption_list_retry_format_jpn,
    memcard_caption_delete_retry_format, memcard_caption_delete_retry_format_ger, memcard_caption_delete_retry_format_fra, memcard_caption_delete_retry_format_spa, memcard_caption_delete_retry_format_ita, memcard_caption_delete_retry_format_jpn,
    memcard_caption_check_retry_format, memcard_caption_check_retry_format_ger, memcard_caption_check_retry_format_fra, memcard_caption_check_retry_format_spa, memcard_caption_check_retry_format_ita, memcard_caption_check_retry_format_jpn,
    memcard_caption_begin_retry, memcard_caption_begin_retry_ger, memcard_caption_begin_retry_fra, memcard_caption_begin_retry_spa, memcard_caption_begin_retry_ita, memcard_caption_begin_retry_jpn,
    memcard_caption_begin_retry_reset, memcard_caption_begin_retry_reset_ger, memcard_caption_begin_retry_reset_fra, memcard_caption_begin_retry_reset_spa, memcard_caption_begin_retry_reset_ita, memcard_caption_begin_retry_reset_jpn,
    memcard_caption_choice_slot, memcard_caption_choice_slot_ger, memcard_caption_choice_slot_fra, memcard_caption_choice_slot_spa, memcard_caption_choice_slot_ita, memcard_caption_choice_slot_jpn,
    memcard_caption_choice, memcard_caption_choice_ger, memcard_caption_choice_fra, memcard_caption_choice_spa, memcard_caption_choice_ita, memcard_caption_choice_jpn,
    memcard_caption_nosave_exit, memcard_caption_nosave_exit_ger, memcard_caption_nosave_exit_fra, memcard_caption_nosave_exit_spa, memcard_caption_nosave_exit_ita, memcard_caption_nosave_exit_jpn,
    memcard_caption_wrong_sector, memcard_caption_wrong_sector_ger, memcard_caption_wrong_sector_fra, memcard_caption_wrong_sector_spa, memcard_caption_wrong_sector_ita, memcard_caption_wrong_sector_jpn,
    memcard_caption_wrong_card, memcard_caption_wrong_card_ger, memcard_caption_wrong_card_fra, memcard_caption_wrong_card_spa, memcard_caption_wrong_card_ita, memcard_caption_wrong_card_jpn,
    memcard_caption_encoding_query, memcard_caption_encoding_query_ger, memcard_caption_encoding_query_fra, memcard_caption_encoding_query_spa, memcard_caption_encoding_query_ita, memcard_caption_encoding_query_jpn,
    memcard_caption_encoding, memcard_caption_format_query_ger, memcard_caption_format_query_fra, memcard_caption_format_query_spa, memcard_caption_format_query_ita, memcard_caption_format_query_jpn,
    memcard_caption_format_query2, memcard_caption_format_query2_ger, memcard_caption_format_query2_fra, memcard_caption_format_query2_spa, memcard_caption_format_query2_ita, memcard_caption_format_query2_jpn,
    memcard_caption_slot_a, memcard_caption_slot_a_ger, memcard_caption_slot_a_fra, memcard_caption_slot_a_spa, memcard_caption_slot_a_ita, memcard_caption_slot_a_jpn,
    memcard_caption_slot_b, memcard_caption_slot_b_ger, memcard_caption_slot_b_fra, memcard_caption_slot_b_spa, memcard_caption_slot_b_ita, memcard_caption_slot_b_jpn,
    memcard_caption_yes, memcard_caption_yes_ger, memcard_caption_yes_fra, memcard_caption_yes_spa, memcard_caption_yes_ita, memcard_caption_yes_jpn,
    memcard_caption_no, memcard_caption_no_ger, memcard_caption_no_fra, memcard_caption_no_spa, memcard_caption_no_ita, memcard_caption_no_jpn,
    memcard_caption_format_cancel, memcard_caption_format_cancel_ger, memcard_caption_format_cancel_fra, memcard_caption_format_cancel_spa, memcard_caption_format_cancel_ita, memcard_caption_format_cancel_jpn,
    memcard_caption_noent, memcard_caption_noent_ger, memcard_caption_noent_fra, memcard_caption_noent_spa, memcard_caption_noent_ita, memcard_caption_noent_jpn,
    memcard_caption_noent_file, memcard_caption_noent_file_ger, memcard_caption_noent_file_fra, memcard_caption_noent_file_spa, memcard_caption_noent_file_ita, memcard_caption_noent_file_jpn,
    memcard_caption_insspace, memcard_caption_insspace_ger, memcard_caption_insspace_fra, memcard_caption_insspace_spa, memcard_caption_insspace_ita, memcard_caption_insspace_jpn,
    memcard_caption_insspace_replay, memcard_caption_insspace_replay_ger, memcard_caption_insspace_replay_fra, memcard_caption_insspace_replay_spa, memcard_caption_insspace_replay_ita, memcard_caption_insspace_replay_jpn,
    memcard_caption_overwrite_query, memcard_caption_overwrite_query_ger, memcard_caption_overwrite_query_fra, memcard_caption_overwrite_query_spa, memcard_caption_overwrite_query_ita, memcard_caption_overwrite_query_jpn,
    memcard_caption_overwrite_cancel, memcard_caption_overwrite_cancel_ger, memcard_caption_overwrite_cancel_fra, memcard_caption_overwrite_cancel_spa, memcard_caption_overwrite_cancel_ita, memcard_caption_overwrite_cancel_jpn,
    memcard_caption_save_end, memcard_caption_save_end_ger, memcard_caption_save_end_fra, memcard_caption_save_end_spa, memcard_caption_save_end_ita, memcard_caption_save_end_jpn,
    memcard_caption_remain_blocks, memcard_caption_remain_blocks_ger, memcard_caption_remain_blocks_fra, memcard_caption_remain_blocks_spa, memcard_caption_remain_blocks_ita, memcard_caption_remain_blocks_jpn,
    memcard_caption_blocks, memcard_caption_blocks_ger, memcard_caption_blocks_fra, memcard_caption_blocks_spa, memcard_caption_blocks_ita, memcard_caption_blocks_jpn,
    memcard_caption_noload_exit, memcard_caption_noload_exit_ger, memcard_caption_noload_exit_fra, memcard_caption_noload_exit_spa, memcard_caption_noload_exit_ita, memcard_caption_noload_exit_jpn,
    memcard_caption_format_end, memcard_caption_format_end_ger, memcard_caption_format_end_fra, memcard_caption_format_end_spa, memcard_caption_format_end_ita, memcard_caption_format_end_jpn,
    memcard_caption_load_end, memcard_caption_load_end_ger, memcard_caption_load_end_fra, memcard_caption_load_end_spa, memcard_caption_load_end_ita, memcard_caption_load_end_jpn,
    memcard_caption_data_broken, memcard_caption_data_broken_ger, memcard_caption_data_broken_fra, memcard_caption_data_broken_spa, memcard_caption_data_broken_ita, memcard_caption_data_broken_jpn,
    memcard_caption_detach, memcard_caption_detach_ger, memcard_caption_detach_fra, memcard_caption_detach_spa, memcard_caption_detach_ita, memcard_caption_detach_jpn,
    memcard_caption_nofile, memcard_caption_nofile_ger, memcard_caption_nofile_fra, memcard_caption_nofile_spa, memcard_caption_nofile_ita, memcard_caption_nofile_jpn,
    memcard_caption_nofile_replay, memcard_caption_nolist_exit_ger, memcard_caption_nolist_exit_fra, memcard_caption_nolist_exit_spa, memcard_caption_nolist_exit_ita, memcard_caption_nolist_exit_jpn,
    memcard_caption_list_no_exist, memcard_caption_list_no_exist_ger, memcard_caption_list_no_exist_fra, memcard_caption_list_no_exist_spa, memcard_caption_list_no_exist_ita, memcard_caption_list_no_exist_jpn,
    memcard_caption_list_end, memcard_caption_list_end_ger, memcard_caption_list_end_fra, memcard_caption_list_end_spa, memcard_caption_list_end_ita, memcard_caption_list_end_jpn,
    memcard_caption_check_end, memcard_caption_check_end_ger, memcard_caption_check_end_fra, memcard_caption_check_end_spa, memcard_caption_check_end_ita, memcard_caption_check_end_jpn,
    memcard_caption_nodel_exit, memcard_caption_nodel_exit_ger, memcard_caption_nodel_exit_fra, memcard_caption_nodel_exit_spa, memcard_caption_nodel_exit_ita, memcard_caption_nodel_exit_jpn,
    memcard_caption_delete_end, memcard_caption_delete_end_ger, memcard_caption_delete_end_fra, memcard_caption_delete_end_spa, memcard_caption_delete_end_ita, memcard_caption_delete_end_jpn,
    memcard_caption_format_now, memcard_caption_format_now_ger, memcard_caption_format_now_fra, memcard_caption_format_now_spa, memcard_caption_format_now_ita, memcard_caption_format_now_jpn,
    memcard_caption_save_now, memcard_caption_save_now_ger, memcard_caption_save_now_fra, memcard_caption_save_now_spa, memcard_caption_save_now_ita, memcard_caption_save_now_jpn,
    memcard_caption_list_now, memcard_caption_list_now_ger, memcard_caption_list_now_fra, memcard_caption_list_now_spa, memcard_caption_list_now_ita, memcard_caption_list_now_jpn,
    memcard_caption_check_now, memcard_caption_check_now_ger, memcard_caption_check_now_fra, memcard_caption_check_now_spa, memcard_caption_check_now_ita, memcard_caption_check_now_jpn,
    memcard_caption_access_load, memcard_caption_access_load_ger, memcard_caption_access_load_fra, memcard_caption_access_load_spa, memcard_caption_access_load_ita, memcard_caption_access_load_jpn,
    memcard_caption_access, memcard_caption_access_ger, memcard_caption_access_fra, memcard_caption_access_spa, memcard_caption_access_ita, memcard_caption_access_jpn,
    memcard_caption_save_query, memcard_caption_save_query_ger, memcard_caption_save_query_fra, memcard_caption_save_query_spa, memcard_caption_save_query_ita, memcard_caption_save_query_jpn,
    memcard_caption_cannot_save, memcard_caption_cannot_save_ger, memcard_caption_cannot_save_fra, memcard_caption_cannot_save_spa, memcard_caption_cannot_save_ita, memcard_caption_cannot_save_jpn,
    memcard_caption_cannot_save_nocard, memcard_caption_cannot_save_nocard_ger, memcard_caption_cannot_save_nocard_fra, memcard_caption_cannot_save_nocard_spa, memcard_caption_cannot_save_nocard_ita, memcard_caption_cannot_save_nocard_jpn,
    memcard_caption_cannot_save_wrongdevice, memcard_caption_cannot_save_wrongdevice_ger, memcard_caption_cannot_save_wrongdevice_fra, memcard_caption_cannot_save_wrongdevice_spa, memcard_caption_cannot_save_wrongdevice_ita, memcard_caption_cannot_save_wrongdevice_jpn,
    memcard_caption_game_data_not_loaded_options, memcard_caption_game_data_not_loaded_options_ger, memcard_caption_game_data_not_loaded_options_fra, memcard_caption_game_data_not_loaded_options_spa, memcard_caption_game_data_not_loaded_options_ita, memcard_caption_game_data_not_loaded_options_jpn,
    memcard_caption_game_data_not_loaded, memcard_caption_game_data_not_loaded_ger, memcard_caption_game_data_not_loaded_fra, memcard_caption_game_data_not_loaded_spa, memcard_caption_game_data_not_loaded_ita, memcard_caption_game_data_not_loaded_jpn,
    memcard_caption_file, memcard_caption_file_ger, memcard_caption_file_fra, memcard_caption_file_spa, memcard_caption_file_ita, memcard_caption_file_jpn,
    memcard_caption_system, memcard_caption_system_ger, memcard_caption_system_fra, memcard_caption_system_spa, memcard_caption_system_ita, memcard_caption_system_jpn,
    memcard_caption_debug, memcard_caption_debug_ger, memcard_caption_debug_fra, memcard_caption_debug_spa, memcard_caption_debug_ita, memcard_caption_debug_jpn,
    memcard_caption_replay, memcard_caption_replay_ger, memcard_caption_replay_fra, memcard_caption_replay_spa, memcard_caption_replay_ita, memcard_caption_replay_jpn,
    memcard_caption_emblem, memcard_caption_emblem_ger, memcard_caption_emblem_fra, memcard_caption_emblem_spa, memcard_caption_emblem_ita, memcard_caption_emblem_jpn,
    memcard_caption_ghost, memcard_caption_ghost_ger, memcard_caption_ghost_fra, memcard_caption_ghost_spa, memcard_caption_ghost_ita, memcard_caption_ghost_data_jpn,
    memcard_caption_custom, memcard_caption_custom_ger, memcard_caption_custom_fra, memcard_caption_custom_spa, memcard_caption_custom_ita, memcard_caption_custom_jpn,
    memcard_caption_game, memcard_caption_game_ger, memcard_caption_game_fra, memcard_caption_game_spa, memcard_caption_game_ita, memcard_caption_of_game_jpn,
    memcard_caption_not_enough_space, memcard_caption_not_enough_space_ger, memcard_caption_not_enough_space_fra, memcard_caption_not_enough_space_spa, memcard_caption_not_enough_space_ita, memcard_caption_not_enough_space_jpn,
    memcard_caption_file_blocks, memcard_caption_file_blocks_ger, memcard_caption_file_blocks_fra, memcard_caption_file_blocks_spa, memcard_caption_file_blocks_ita, memcard_caption_file_blocks_jpn,
    memcard_caption_file_block_range, memcard_caption_file_block_range_ger, memcard_caption_file_block_range_fra, memcard_caption_file_block_range_spa, memcard_caption_file_block_range_ita, memcard_caption_file_block_range_jpn,
    memcard_caption_no_memory_card, memcard_caption_no_memory_card_ger, memcard_caption_no_memory_card_fra, memcard_caption_no_memory_card_spa, memcard_caption_no_memory_card_ita, memcard_caption_no_memory_card_jpn,
    memcard_caption_save, memcard_caption_save_ger, memcard_caption_save_fra, memcard_caption_save_spa, memcard_caption_save_ita, memcard_caption_save_jpn,
    memcard_caption_load, memcard_caption_load_ger, memcard_caption_load_fra, memcard_caption_load_spa, memcard_caption_load_ita, memcard_caption_load_jpn,
    memcard_caption_copy, memcard_caption_copy_ger, memcard_caption_copy_fra, memcard_caption_copy_spa, memcard_caption_copy_ita, memcard_caption_copy_jpn,
    memcard_caption_erase, memcard_caption_erase_ger, memcard_caption_erase_fra, memcard_caption_erase_spa, memcard_caption_erase_ita, memcard_caption_erase_jpn,
    memcard_caption_card_unusable, memcard_caption_card_unusable_ger, memcard_caption_card_unusable_fra, memcard_caption_card_unusable_spa, memcard_caption_card_unusable_ita, memcard_caption_card_unusable_jpn,
    memcard_caption_access_slot_a, memcard_caption_access_slot_a_ger, memcard_caption_access_slot_a_fra, memcard_caption_access_slot_a_spa, memcard_caption_access_slot_a_ita, memcard_caption_access_slot_a_jpn,
    memcard_caption_saving, memcard_caption_saving_ger, memcard_caption_saving_fra, memcard_caption_saving_spa, memcard_caption_saving_ita, memcard_caption_saving_jpn,
    memcard_caption_broken_files, memcard_caption_broken_files_ger, memcard_caption_broken_files_fra, memcard_caption_broken_files_spa, memcard_caption_broken_files_ita, memcard_caption_broken_files_jpn,
    memcard_caption_list_end_broken, memcard_caption_list_end_broken_ger, memcard_caption_list_end_broken_fra, memcard_caption_list_end_broken_spa, memcard_caption_list_end_broken_ita, memcard_caption_list_end_broken_jpn,
    memcard_caption_broken_files_options, memcard_caption_original_card_missing_ger, memcard_caption_original_card_missing_fra, memcard_caption_original_card_missing_spa, memcard_caption_original_card_missing_ita, memcard_caption_original_card_missing_jpn,
    memcard_caption_delete_query, memcard_caption_delete_query_ger, memcard_caption_delete_query_fra, memcard_caption_delete_query_spa, memcard_caption_delete_query_ita, memcard_caption_delete_query_jpn,
    memcard_caption_not_memory_card, memcard_caption_not_memory_card_ger, memcard_caption_not_memory_card_fra, memcard_caption_not_memory_card_spa, memcard_caption_not_memory_card_ita, memcard_caption_not_memory_card_jpn,
    memcard_caption_emblem_not_saved, memcard_caption_emblem_not_saved_ger, memcard_caption_emblem_not_saved_fra, memcard_caption_emblem_not_saved_spa, memcard_caption_emblem_not_saved_ita, memcard_caption_emblem_not_saved_jpn,
    memcard_caption_overwrite_slot_query, memcard_caption_overwrite_slot_query_ger, memcard_caption_overwrite_slot_query_fra, memcard_caption_overwrite_slot_query_spa, memcard_caption_overwrite_slot_query_ita, memcard_caption_overwrite_slot_query_jpn,
};
#else
static char *memcard_captions[VERSION_SELECT(113, 120, 113)][6] = {memcard_caption_nocard, memcard_caption_nocard_ger, memcard_caption_nocard_fra, memcard_caption_nocard_spa, memcard_caption_nocard_ita, memcard_caption_nocard_jpn, memcard_caption_wrongdevice, memcard_caption_wrongdevice_ger, memcard_caption_wrongdevice_fra, memcard_caption_wrongdevice_spa, memcard_caption_wrongdevice_ita, memcard_caption_wrongdevice_jpn, memcard_caption_fatal, memcard_caption_fatal_ger, memcard_caption_fatal_fra, memcard_caption_fatal_spa, memcard_caption_fatal_ita, memcard_caption_fatal_jpn, memcard_caption_version, memcard_caption_version_ger, memcard_caption_version_fra, memcard_caption_version_spa, memcard_caption_version_ita, memcard_caption_version_jpn, memcard_caption_load_retry, memcard_caption_load_retry_ger, memcard_caption_load_retry_fra, memcard_caption_load_retry_spa, memcard_caption_load_retry_ita, memcard_caption_load_retry_jpn, memcard_caption_save_retry, memcard_caption_save_retry_ger, memcard_caption_save_retry_fra, memcard_caption_save_retry_spa, memcard_caption_save_retry_ita, memcard_caption_save_retry_jpn, memcard_caption_list_retry, memcard_caption_list_retry_ger, memcard_caption_list_retry_fra, memcard_caption_list_retry_spa, memcard_caption_list_retry_ita, memcard_caption_list_retry_jpn, memcard_caption_delete_retry, memcard_caption_delete_retry_ger, memcard_caption_delete_retry_fra, memcard_caption_delete_retry_spa, memcard_caption_delete_retry_ita, memcard_caption_delete_retry_jpn, memcard_caption_check_retry, memcard_caption_check_retry_ger, memcard_caption_check_retry_fra, memcard_caption_check_retry_spa, memcard_caption_check_retry_ita, memcard_caption_check_retry_jpn, memcard_caption_load_retry_choice, memcard_caption_load_retry_choice_ger, memcard_caption_load_retry_choice_fra, memcard_caption_load_retry_choice_spa, memcard_caption_load_retry_choice_ita, memcard_caption_load_retry_choice_jpn, memcard_caption_save_retry_choice, memcard_caption_save_retry_choice_ger, memcard_caption_save_retry_choice_fra, memcard_caption_save_retry_choice_spa, memcard_caption_save_retry_choice_ita, memcard_caption_save_retry_choice_jpn, memcard_caption_list_retry_choice, memcard_caption_list_retry_choice_ger, memcard_caption_list_retry_choice_fra, memcard_caption_list_retry_choice_spa, memcard_caption_list_retry_choice_ita, memcard_caption_list_retry_choice_jpn, memcard_caption_delete_retry_choice, memcard_caption_delete_retry_choice_ger, memcard_caption_delete_retry_choice_fra, memcard_caption_delete_retry_choice_spa, memcard_caption_delete_retry_choice_ita, memcard_caption_delete_retry_choice_jpn, memcard_caption_check_retry_choice, memcard_caption_check_retry_choice_ger, memcard_caption_check_retry_choice_fra, memcard_caption_check_retry_choice_spa, memcard_caption_check_retry_choice_ita, memcard_caption_check_retry_choice_jpn, memcard_caption_press_a, memcard_caption_press_a_ger, memcard_caption_press_a_fra, memcard_caption_press_a_spa, memcard_caption_press_a_ita, memcard_caption_press_a_jpn, memcard_caption_delete_file, memcard_caption_delete_file_ger, memcard_caption_delete_file_fra, memcard_caption_delete_file_spa, memcard_caption_delete_file_ita, memcard_caption_delete_file_jpn, memcard_caption_load_choice, memcard_caption_load_choice_ger, memcard_caption_load_choice_fra, memcard_caption_load_choice_spa, memcard_caption_load_choice_ita, memcard_caption_load_choice_jpn, memcard_caption_save_choice, memcard_caption_save_choice_ger, memcard_caption_save_choice_fra, memcard_caption_save_choice_spa, memcard_caption_save_choice_ita, memcard_caption_save_choice_jpn, memcard_caption_list_choice, memcard_caption_list_choice_ger, memcard_caption_list_choice_fra, memcard_caption_list_choice_spa, memcard_caption_list_choice_ita, memcard_caption_list_choice_jpn, memcard_caption_delete_choice, memcard_caption_delete_choice_ger, memcard_caption_delete_choice_fra, memcard_caption_delete_choice_spa, memcard_caption_delete_choice_ita, memcard_caption_delete_choice_jpn, memcard_caption_check_choice, memcard_caption_check_choice_ger, memcard_caption_check_choice_fra, memcard_caption_check_choice_spa, memcard_caption_check_choice_ita, memcard_caption_check_choice_jpn, memcard_caption_load_retry_format, memcard_caption_load_retry_format_ger, memcard_caption_load_retry_format_fra, memcard_caption_load_retry_format_spa, memcard_caption_load_retry_format_ita, memcard_caption_load_retry_format_jpn, memcard_caption_save_retry_format, memcard_caption_save_retry_format_ger, memcard_caption_save_retry_format_fra, memcard_caption_save_retry_format_spa, memcard_caption_save_retry_format_ita, memcard_caption_save_retry_format_jpn, memcard_caption_list_retry_format, memcard_caption_list_retry_format_ger, memcard_caption_list_retry_format_fra, memcard_caption_list_retry_format_spa, memcard_caption_list_retry_format_ita, memcard_caption_list_retry_format_jpn, memcard_caption_delete_retry_format, memcard_caption_delete_retry_format_ger, memcard_caption_delete_retry_format_fra, memcard_caption_delete_retry_format_spa, memcard_caption_delete_retry_format_ita, memcard_caption_delete_retry_format_jpn, memcard_caption_check_retry_format, memcard_caption_check_retry_format_ger, memcard_caption_check_retry_format_fra, memcard_caption_check_retry_format_spa, memcard_caption_check_retry_format_ita, memcard_caption_check_retry_format_jpn, memcard_caption_begin_retry, memcard_caption_begin_retry_ger, memcard_caption_begin_retry_fra, memcard_caption_begin_retry_spa, memcard_caption_begin_retry_ita, memcard_caption_begin_retry_jpn, memcard_caption_begin_retry_reset, memcard_caption_begin_retry_reset_ger, memcard_caption_begin_retry_reset_fra, memcard_caption_begin_retry_reset_spa, memcard_caption_begin_retry_reset_ita, memcard_caption_begin_retry_reset_jpn, memcard_caption_choice_slot, memcard_caption_choice_slot_ger, memcard_caption_choice_slot_fra, memcard_caption_choice_slot_spa, memcard_caption_choice_slot_ita, memcard_caption_choice_slot_jpn, memcard_caption_choice, memcard_caption_choice_ger, memcard_caption_choice_fra, memcard_caption_choice_spa, memcard_caption_choice_ita, memcard_caption_choice_jpn, memcard_caption_nosave_exit, memcard_caption_nosave_exit_ger, memcard_caption_nosave_exit_fra, memcard_caption_nosave_exit_spa, memcard_caption_nosave_exit_ita, memcard_caption_nosave_exit_jpn, memcard_caption_wrong_sector, memcard_caption_wrong_sector_ger, memcard_caption_wrong_sector_fra, memcard_caption_wrong_sector_spa, memcard_caption_wrong_sector_ita, memcard_caption_wrong_sector_jpn, memcard_caption_wrong_card, memcard_caption_wrong_card_ger, memcard_caption_wrong_card_fra, memcard_caption_wrong_card_spa, memcard_caption_wrong_card_ita, memcard_caption_wrong_card_jpn, memcard_caption_encoding_query, memcard_caption_encoding_query_ger, memcard_caption_encoding_query_fra, memcard_caption_encoding_query_spa, memcard_caption_encoding_query_ita, memcard_caption_encoding_query_jpn, memcard_caption_encoding, memcard_caption_encoding_ger, memcard_caption_encoding_fra, memcard_caption_encoding_spa, memcard_caption_encoding_ita, memcard_caption_encoding_jpn, memcard_caption_format_query, memcard_caption_format_query_ger, memcard_caption_format_query_fra, memcard_caption_format_query_spa, memcard_caption_format_query_ita, memcard_caption_format_query_jpn, memcard_caption_format_query2, memcard_caption_format_query2_ger, memcard_caption_format_query2_fra, memcard_caption_format_query2_spa, memcard_caption_format_query2_ita, memcard_caption_format_query2_jpn, memcard_caption_slot_a, memcard_caption_slot_a_ger, memcard_caption_slot_a_fra, memcard_caption_slot_a_spa, memcard_caption_slot_a_ita, memcard_caption_slot_a_jpn, memcard_caption_slot_b, memcard_caption_slot_b_ger, memcard_caption_slot_b_fra, memcard_caption_slot_b_spa, memcard_caption_slot_b_ita, memcard_caption_slot_b_jpn, memcard_caption_yes, memcard_caption_yes_ger, memcard_caption_yes_fra, memcard_caption_yes_spa, memcard_caption_yes_ita, memcard_caption_yes_jpn, memcard_caption_no, memcard_caption_no_ger, memcard_caption_no_fra, memcard_caption_no_spa, memcard_caption_no_ita, memcard_caption_no_jpn, memcard_caption_format_cancel, memcard_caption_format_cancel_ger, memcard_caption_format_cancel_fra, memcard_caption_format_cancel_spa, memcard_caption_format_cancel_ita, memcard_caption_format_cancel_jpn, memcard_caption_noent, memcard_caption_noent_ger, memcard_caption_noent_fra, memcard_caption_noent_spa, memcard_caption_noent_ita, memcard_caption_noent_jpn, memcard_caption_noent_file, memcard_caption_noent_file_ger, memcard_caption_noent_file_fra, memcard_caption_noent_file_spa, memcard_caption_noent_file_ita, memcard_caption_noent_file_jpn, memcard_caption_insspace, memcard_caption_insspace_ger, memcard_caption_insspace_fra, memcard_caption_insspace_spa, memcard_caption_insspace_ita, memcard_caption_insspace_jpn, memcard_caption_insspace_replay, memcard_caption_insspace_replay_ger, memcard_caption_insspace_replay_fra, memcard_caption_insspace_replay_spa, memcard_caption_insspace_replay_ita, memcard_caption_insspace_replay_jpn, memcard_caption_overwrite_query, memcard_caption_overwrite_query_ger, memcard_caption_overwrite_query_fra, memcard_caption_overwrite_query_spa, memcard_caption_overwrite_query_ita, memcard_caption_overwrite_query_jpn, memcard_caption_overwrite_cancel, memcard_caption_overwrite_cancel_ger, memcard_caption_overwrite_cancel_fra, memcard_caption_overwrite_cancel_spa, memcard_caption_overwrite_cancel_ita, memcard_caption_overwrite_cancel_jpn, memcard_caption_save_end, memcard_caption_save_end_ger, memcard_caption_save_end_fra, memcard_caption_save_end_spa, memcard_caption_save_end_ita, memcard_caption_save_end_jpn, memcard_caption_remain_blocks, memcard_caption_remain_blocks_ger, memcard_caption_remain_blocks_fra, memcard_caption_remain_blocks_spa, memcard_caption_remain_blocks_ita, memcard_caption_remain_blocks_jpn, memcard_caption_blocks, memcard_caption_blocks_ger, memcard_caption_blocks_fra, memcard_caption_blocks_spa, memcard_caption_blocks_ita, memcard_caption_blocks_jpn, memcard_caption_noload_exit, memcard_caption_noload_exit_ger, memcard_caption_noload_exit_fra, memcard_caption_noload_exit_spa, memcard_caption_noload_exit_ita, memcard_caption_noload_exit_jpn, memcard_caption_format_end, memcard_caption_format_end_ger, memcard_caption_format_end_fra, memcard_caption_format_end_spa, memcard_caption_format_end_ita, memcard_caption_format_end_jpn, memcard_caption_load_end, memcard_caption_load_end_ger, memcard_caption_load_end_fra, memcard_caption_load_end_spa, memcard_caption_load_end_ita, memcard_caption_load_end_jpn, memcard_caption_data_broken, memcard_caption_data_broken_ger, memcard_caption_data_broken_fra, memcard_caption_data_broken_spa, memcard_caption_data_broken_ita, memcard_caption_data_broken_jpn, memcard_caption_detach, memcard_caption_detach_ger, memcard_caption_detach_fra, memcard_caption_detach_spa, memcard_caption_detach_ita, memcard_caption_detach_jpn, memcard_caption_nofile, memcard_caption_nofile_ger, memcard_caption_nofile_fra, memcard_caption_nofile_spa, memcard_caption_nofile_ita, memcard_caption_nofile_jpn, memcard_caption_nofile_replay, memcard_caption_nofile_replay_ger, memcard_caption_nofile_replay_fra, memcard_caption_nofile_replay_spa, memcard_caption_nofile_replay_ita, memcard_caption_nofile_replay_jpn, memcard_caption_nofile_ghost, memcard_caption_nofile_ghost_ger, memcard_caption_nofile_ghost_fra, memcard_caption_nofile_ghost_spa, memcard_caption_nofile_ghost_ita, memcard_caption_nofile_ghost_jpn, memcard_caption_nofile_emblem, memcard_caption_nofile_emblem_ger, memcard_caption_nofile_emblem_fra, memcard_caption_nofile_emblem_spa, memcard_caption_nofile_emblem_ita, memcard_caption_nofile_emblem_jpn, memcard_caption_nolist_exit, memcard_caption_nolist_exit_ger, memcard_caption_nolist_exit_fra, memcard_caption_nolist_exit_spa, memcard_caption_nolist_exit_ita, memcard_caption_nolist_exit_jpn, memcard_caption_list_no_exist, memcard_caption_list_no_exist_ger, memcard_caption_list_no_exist_fra, memcard_caption_list_no_exist_spa, memcard_caption_list_no_exist_ita, memcard_caption_list_no_exist_jpn, memcard_caption_list_end, memcard_caption_list_end_ger, memcard_caption_list_end_fra, memcard_caption_list_end_spa, memcard_caption_list_end_ita, memcard_caption_list_end_jpn, memcard_caption_check_end, memcard_caption_check_end_ger, memcard_caption_check_end_fra, memcard_caption_check_end_spa, memcard_caption_check_end_ita, memcard_caption_check_end_jpn, memcard_caption_nodel_exit, memcard_caption_nodel_exit_ger, memcard_caption_nodel_exit_fra, memcard_caption_nodel_exit_spa, memcard_caption_nodel_exit_ita, memcard_caption_nodel_exit_jpn, memcard_caption_delete_end, memcard_caption_delete_end_ger, memcard_caption_delete_end_fra, memcard_caption_delete_end_spa, memcard_caption_delete_end_ita, memcard_caption_delete_end_jpn, memcard_caption_format_now, memcard_caption_format_now_ger, memcard_caption_format_now_fra, memcard_caption_format_now_spa, memcard_caption_format_now_ita, memcard_caption_format_now_jpn, memcard_caption_save_now, memcard_caption_save_now_ger, memcard_caption_save_now_fra, memcard_caption_save_now_spa, memcard_caption_save_now_ita, memcard_caption_save_now_jpn, memcard_caption_list_now, memcard_caption_list_now_ger, memcard_caption_list_now_fra, memcard_caption_list_now_spa, memcard_caption_list_now_ita, memcard_caption_list_now_jpn, memcard_caption_check_now, memcard_caption_check_now_ger, memcard_caption_check_now_fra, memcard_caption_check_now_spa, memcard_caption_check_now_ita, memcard_caption_check_now_jpn, memcard_caption_access_load, memcard_caption_access_load_ger, memcard_caption_access_load_fra, memcard_caption_access_load_spa, memcard_caption_access_load_ita, memcard_caption_access_load_jpn, memcard_caption_access, memcard_caption_access_ger, memcard_caption_access_fra, memcard_caption_access_spa, memcard_caption_access_ita, memcard_caption_access_jpn, memcard_caption_save_query, memcard_caption_save_query_ger, memcard_caption_save_query_fra, memcard_caption_save_query_spa, memcard_caption_save_query_ita, memcard_caption_save_query_jpn, memcard_caption_cannot_save, memcard_caption_cannot_save_ger, memcard_caption_cannot_save_fra, memcard_caption_cannot_save_spa, memcard_caption_cannot_save_ita, memcard_caption_cannot_save_jpn, memcard_caption_cannot_save_nocard, memcard_caption_cannot_save_nocard_ger, memcard_caption_cannot_save_nocard_fra, memcard_caption_cannot_save_nocard_spa, memcard_caption_cannot_save_nocard_ita, memcard_caption_cannot_save_nocard_jpn, memcard_caption_cannot_save_wrongdevice, memcard_caption_cannot_save_wrongdevice_ger, memcard_caption_cannot_save_wrongdevice_fra, memcard_caption_cannot_save_wrongdevice_spa, memcard_caption_cannot_save_wrongdevice_ita, memcard_caption_cannot_save_wrongdevice_jpn, memcard_caption_game_data_not_loaded_options, memcard_caption_game_data_not_loaded_options_ger, memcard_caption_game_data_not_loaded_options_fra, memcard_caption_game_data_not_loaded_options_spa, memcard_caption_game_data_not_loaded_options_ita, memcard_caption_game_data_not_loaded_options_jpn, memcard_caption_game_data_not_loaded, memcard_caption_game_data_not_loaded_ger, memcard_caption_game_data_not_loaded_fra, memcard_caption_game_data_not_loaded_spa, memcard_caption_game_data_not_loaded_ita, memcard_caption_game_data_not_loaded_jpn, memcard_caption_file, memcard_caption_file_ger, memcard_caption_file_fra, memcard_caption_file_spa, memcard_caption_file_ita, memcard_caption_file_jpn, memcard_caption_system, memcard_caption_system_ger, memcard_caption_system_fra, memcard_caption_system_spa, memcard_caption_system_ita, memcard_caption_system_jpn, memcard_caption_debug, memcard_caption_debug_ger, memcard_caption_debug_fra, memcard_caption_debug_spa, memcard_caption_debug_ita, memcard_caption_debug_jpn, memcard_caption_replay, memcard_caption_replay_ger, memcard_caption_replay_fra, memcard_caption_replay_spa, memcard_caption_replay_ita, memcard_caption_replay_jpn, memcard_caption_emblem, memcard_caption_emblem_ger, memcard_caption_emblem_fra, memcard_caption_emblem_spa, memcard_caption_emblem_ita, memcard_caption_emblem_jpn, 
#if VERSION == VERSION_PAL
    memcard_caption_ghost, memcard_caption_ghost_ger, memcard_caption_ghost_fra, memcard_caption_ghost_spa, memcard_caption_ghost_ita, memcard_caption_ghost_jpn,
    memcard_caption_replay_data, memcard_caption_replay_data_ger, memcard_caption_replay_data_fra, memcard_caption_replay_data_spa, memcard_caption_replay_data_ita, memcard_caption_replay_data_jpn,
    memcard_caption_emblem_data, memcard_caption_emblem_data_ger, memcard_caption_emblem_data_fra, memcard_caption_emblem_data_spa, memcard_caption_emblem_data_ita, memcard_caption_emblem_data_jpn,
    memcard_caption_ghost_data, memcard_caption_ghost_data_ger, memcard_caption_ghost_data_fra, memcard_caption_ghost_data_spa, memcard_caption_ghost_data_ita, memcard_caption_ghost_data_jpn,
    memcard_caption_custom, memcard_caption_custom_ger, memcard_caption_custom_fra, memcard_caption_custom_spa, memcard_caption_custom_ita, memcard_caption_custom_jpn,
    memcard_caption_game, memcard_caption_game_ger, memcard_caption_game_fra, memcard_caption_game_spa, memcard_caption_game_ita, memcard_caption_game_jpn,
    memcard_caption_of_garage, memcard_caption_of_garage_ger, memcard_caption_of_garage_fra, memcard_caption_of_garage_spa, memcard_caption_of_garage_ita, memcard_caption_of_garage_jpn,
    memcard_caption_of_game, memcard_caption_of_game_ger, memcard_caption_of_game_fra, memcard_caption_of_game_spa, memcard_caption_of_game_ita, memcard_caption_of_game_jpn
#else
    memcard_caption_ghost, memcard_caption_ghost_ger, memcard_caption_ghost_fra, memcard_caption_ghost_spa, memcard_caption_ghost_ita, memcard_caption_ghost_data_jpn, memcard_caption_custom, memcard_caption_custom_ger, memcard_caption_custom_fra, memcard_caption_custom_spa, memcard_caption_custom_ita, memcard_caption_custom_jpn, memcard_caption_game, memcard_caption_game_ger, memcard_caption_game_fra, memcard_caption_game_spa, memcard_caption_game_ita, memcard_caption_of_game_jpn
#endif
, memcard_caption_not_enough_space, memcard_caption_not_enough_space_ger, memcard_caption_not_enough_space_fra, memcard_caption_not_enough_space_spa, memcard_caption_not_enough_space_ita, memcard_caption_not_enough_space_jpn, memcard_caption_file_blocks, memcard_caption_file_blocks_ger, memcard_caption_file_blocks_fra, memcard_caption_file_blocks_spa, memcard_caption_file_blocks_ita, memcard_caption_file_blocks_jpn, memcard_caption_file_block_range, memcard_caption_file_block_range_ger, memcard_caption_file_block_range_fra, memcard_caption_file_block_range_spa, memcard_caption_file_block_range_ita, memcard_caption_file_block_range_jpn, memcard_caption_no_memory_card, memcard_caption_no_memory_card_ger, memcard_caption_no_memory_card_fra, memcard_caption_no_memory_card_spa, memcard_caption_no_memory_card_ita, memcard_caption_no_memory_card_jpn, memcard_caption_save, memcard_caption_save_ger, memcard_caption_save_fra, memcard_caption_save_spa, memcard_caption_save_ita, memcard_caption_save_jpn, memcard_caption_load, memcard_caption_load_ger, memcard_caption_load_fra, memcard_caption_load_spa, memcard_caption_load_ita, memcard_caption_load_jpn, memcard_caption_copy, memcard_caption_copy_ger, memcard_caption_copy_fra, memcard_caption_copy_spa, memcard_caption_copy_ita, memcard_caption_copy_jpn, memcard_caption_erase, memcard_caption_erase_ger, memcard_caption_erase_fra, memcard_caption_erase_spa, memcard_caption_erase_ita, memcard_caption_erase_jpn, memcard_caption_card_unusable, memcard_caption_card_unusable_ger, memcard_caption_card_unusable_fra, memcard_caption_card_unusable_spa, memcard_caption_card_unusable_ita, memcard_caption_card_unusable_jpn, memcard_caption_access_slot_a, memcard_caption_access_slot_a_ger, memcard_caption_access_slot_a_fra, memcard_caption_access_slot_a_spa, memcard_caption_access_slot_a_ita, memcard_caption_access_slot_a_jpn, memcard_caption_saving, memcard_caption_saving_ger, memcard_caption_saving_fra, memcard_caption_saving_spa, memcard_caption_saving_ita, memcard_caption_saving_jpn, memcard_caption_broken_files, memcard_caption_broken_files_ger, memcard_caption_broken_files_fra, memcard_caption_broken_files_spa, memcard_caption_broken_files_ita, memcard_caption_broken_files_jpn, memcard_caption_list_end_broken, memcard_caption_list_end_broken_ger, memcard_caption_list_end_broken_fra, memcard_caption_list_end_broken_spa, memcard_caption_list_end_broken_ita, memcard_caption_list_end_broken_jpn, memcard_caption_broken_files_options, memcard_caption_broken_files_options_ger, memcard_caption_broken_files_options_fra, memcard_caption_broken_files_options_spa, memcard_caption_broken_files_options_ita, (char *)memcard_caption_broken_files_options_jpn, memcard_caption_list_end_broken_options, memcard_caption_list_end_broken_options_ger, memcard_caption_list_end_broken_options_fra, memcard_caption_list_end_broken_options_spa, memcard_caption_list_end_broken_options_ita, (char *)memcard_caption_list_end_broken_options_jpn, memcard_caption_original_card_missing, memcard_caption_original_card_missing_ger, memcard_caption_original_card_missing_fra, memcard_caption_original_card_missing_spa, memcard_caption_original_card_missing_ita, memcard_caption_original_card_missing_jpn, memcard_caption_delete_query, memcard_caption_delete_query_ger, memcard_caption_delete_query_fra, memcard_caption_delete_query_spa, memcard_caption_delete_query_ita, memcard_caption_delete_query_jpn, memcard_caption_not_memory_card, memcard_caption_not_memory_card_ger, memcard_caption_not_memory_card_fra, memcard_caption_not_memory_card_spa, memcard_caption_not_memory_card_ita, memcard_caption_not_memory_card_jpn, memcard_caption_emblem_not_saved, memcard_caption_emblem_not_saved_ger, memcard_caption_emblem_not_saved_fra, memcard_caption_emblem_not_saved_spa, memcard_caption_emblem_not_saved_ita, memcard_caption_emblem_not_saved_jpn, memcard_caption_overwrite_slot_query, memcard_caption_overwrite_slot_query_ger, memcard_caption_overwrite_slot_query_fra, memcard_caption_overwrite_slot_query_spa, memcard_caption_overwrite_slot_query_ita, memcard_caption_overwrite_slot_query_jpn, memcard_caption_new_create, memcard_caption_new_create_ger, memcard_caption_new_create_fra, memcard_caption_new_create_spa, memcard_caption_new_create_ita, memcard_caption_new_create_jpn, memcard_caption_new_create_do, memcard_caption_new_create_do_ger, memcard_caption_new_create_do_fra, memcard_caption_new_create_do_spa, memcard_caption_new_create_do_ita, memcard_caption_new_create_do_jpn, memcard_caption_new_create_dont, memcard_caption_new_create_dont_ger, memcard_caption_new_create_dont_fra, memcard_caption_new_create_dont_spa, memcard_caption_new_create_dont_ita, memcard_caption_new_create_dont_jpn, memcard_caption_free_space, memcard_caption_free_space_ger, memcard_caption_free_space_fra, memcard_caption_free_space_spa, memcard_caption_free_space_ita, memcard_caption_free_space_jpn, memcard_caption_free_need_space, memcard_caption_free_need_space_ger, memcard_caption_free_need_space_fra, memcard_caption_free_need_space_spa, memcard_caption_free_need_space_ita, memcard_caption_free_need_space_jpn, memcard_caption_broken_file, memcard_caption_broken_file_ger, memcard_caption_broken_file_fra, memcard_caption_broken_file_spa, memcard_caption_broken_file_ita, memcard_caption_broken_file_jpn, memcard_caption_broken_file_del, memcard_caption_broken_file_del_ger, memcard_caption_broken_file_del_fra, memcard_caption_broken_file_del_spa, memcard_caption_broken_file_del_ita, memcard_caption_broken_file_del_jpn
#if VERSION == VERSION_PAL
    , memcard_caption_access_complete, memcard_caption_access_complete_ger, memcard_caption_access_complete_fra, memcard_caption_access_complete_spa, memcard_caption_access_complete_ita, memcard_caption_access_complete_jpn,
    memcard_caption_warning, memcard_caption_warning_ger, memcard_caption_warning_fra, memcard_caption_warning_spa, memcard_caption_warning_ita, memcard_caption_warning_jpn
#endif
};
#endif
static s32 memcard_message_slide_timer = 100;
static char memcard_str_memmode_save[16] = "MEMMODE_SAVE";
static char memcard_str_memmode_save_sector[20] = "MEMMODE_SAVE_SECTOR";
static char memcard_str_memmode_load[16] = "MEMMODE_LOAD";
static char memcard_str_memmode_list[16] = "MEMMODE_LIST";
static char memcard_str_memmode_list_and_load[24] = "MEMMODE_LIST_AND_LOAD";
static char memcard_str_memmode_delete[16] = "MEMMODE_DELETE";
static char memcard_str_memmode_check[16] = "MEMMODE_CHECK";
static char *memcard_mode_names[8] = {memcard_str_memmode_save, memcard_str_memmode_save_sector, memcard_str_memmode_load, memcard_str_memmode_list, memcard_str_memmode_list_and_load, memcard_str_memmode_delete, memcard_str_memmode_check, 0};
static char memcard_str_memsub_halt[12] = "MEMSUB_HALT";
static char memcard_str_memsub_error[16] = "MEMSUB_ERROR";
static char memcard_str_memsub_nosave_exit[20] = "MEMSUB_NOSAVE_EXIT";
static char memcard_str_memsub_mount[16] = "MEMSUB_MOUNT";
static char memcard_str_memsub_check[16] = "MEMSUB_CHECK";
static char memcard_str_memsub_format_query[20] = "MEMSUB_FORMAT_QUERY";
static char memcard_str_memsub_format[16] = "MEMSUB_FORMAT";
static char memcard_str_memsub_get_serial[20] = "MEMSUB_GET_SERIAL";
static char memcard_str_memsub_delete_tmp[20] = "MEMSUB_DELETE_TMP";
static char memcard_str_memsub_check_free[20] = "MEMSUB_CHECK_FREE";
static char memcard_str_memsub_check_exist[20] = "MEMSUB_CHECK_EXIST";
static char memcard_str_memsub_overwrite_query[24] = "MEMSUB_OVERWRITE_QUERY";
static char memcard_str_memsub_delete_file[20] = "MEMSUB_DELETE_FILE";
static char memcard_str_memsub_create_tmp[20] = "MEMSUB_CREATE_TMP";
static char memcard_str_memsub_get_stat[16] = "MEMSUB_GET_STAT";
static char memcard_str_memsub_save_tmp[16] = "MEMSUB_SAVE_TMP";
static char memcard_str_memsub_set_stat[16] = "MEMSUB_SET_STAT";
static char memcard_str_memsub_delete_old[20] = "MEMSUB_DELETE_OLD";
static char memcard_str_memsub_rename[16] = "MEMSUB_RENAME";
static char memcard_str_memsub_check_free_last[24] = "MEMSUB_CHECK_FREE_LAST";
static char memcard_str_memsub_save_end[16] = "MEMSUB_SAVE_END";
static char memcard_str_memsub_noload_exit[20] = "MEMSUB_NOLOAD_EXIT";
static char memcard_str_memsub_format_end[20] = "MEMSUB_FORMAT_END";
static char memcard_str_memsub_load_file[20] = "MEMSUB_LOAD_FILE";
static char memcard_str_memsub_load_end[16] = "MEMSUB_LOAD_END";
static char memcard_str_memsub_get_list[16] = "MEMSUB_GET_LIST";
static char memcard_str_memsub_list_end[16] = "MEMSUB_LIST_END";
static char memcard_str_memsub_nolist_exit[20] = "MEMSUB_NOLIST_EXIT";
static char memcard_str_memsub_delete_name[20] = "MEMSUB_DELETE_NAME";
static char memcard_str_memsub_delete_end[20] = "MEMSUB_DELETE_END";
static char memcard_str_memsub_nodel_exit[20] = "MEMSUB_NODEL_EXIT";
static char memcard_str_memsub_nofile_checkfree[24] = "MEMSUB_NOFILE_CHECKFREE";
static char memcard_str_memsub_noload_exit_nomsg[28] = "MEMSUB_NOLOAD_EXIT_NOMSG";
static char memcard_str_memsub_get_list_middle[24] = "MEMSUB_GET_LIST_MIDDLE";
static char memcard_str_memsub_check_end[20] = "MEMSUB_CHECK_END";
static char memcard_str_memsub_get_list_nobar[24] = "MEMSUB_GET_LIST_NOBAR";
static char memcard_str_memsub_save_sector_tmp[24] = "MEMSUB_SAVE_SECTOR_TMP";
static char memcard_str_memsub_save_header_tmp[24] = "MEMSUB_SAVE_HEADER_TMP";
static char memcard_str_memsub_encoding[16] = "MEMSUB_ENCODING";
static char memcard_str_memsub_attribute[20] = "MEMSUB_ATTRIBUTE";
static char *memcard_submode_names[41] = {memcard_str_memsub_halt, memcard_str_memsub_error, memcard_str_memsub_nosave_exit, memcard_str_memsub_mount, memcard_str_memsub_check, memcard_str_memsub_format_query, memcard_str_memsub_format, memcard_str_memsub_get_serial, memcard_str_memsub_delete_tmp, memcard_str_memsub_check_free, memcard_str_memsub_check_exist, memcard_str_memsub_overwrite_query, memcard_str_memsub_delete_file, memcard_str_memsub_create_tmp, memcard_str_memsub_get_stat, memcard_str_memsub_save_tmp, memcard_str_memsub_set_stat, memcard_str_memsub_delete_old, memcard_str_memsub_rename, memcard_str_memsub_check_free_last, memcard_str_memsub_save_end, memcard_str_memsub_noload_exit, memcard_str_memsub_format_end, memcard_str_memsub_load_file, memcard_str_memsub_load_end, memcard_str_memsub_get_list, memcard_str_memsub_list_end, memcard_str_memsub_nolist_exit, memcard_str_memsub_delete_name, memcard_str_memsub_delete_end, memcard_str_memsub_nodel_exit, memcard_str_memsub_nofile_checkfree, memcard_str_memsub_noload_exit_nomsg, memcard_str_memsub_get_list_middle, memcard_str_memsub_check_end, memcard_str_memsub_get_list_nobar, memcard_str_memsub_save_sector_tmp, memcard_str_memsub_save_header_tmp, memcard_str_memsub_encoding, memcard_str_memsub_attribute, 0};
#if VERSION == VERSION_JPN
static void *memcard_mode_start_funcs[8] = {
    (void *)memcard_start_save_mode, (void *)memcard_start_save_sector_mode, (void *)memcard_start_load_mode, (void *)memcard_start_list_mode, (void *)memcard_start_list_and_load_mode, (void *)memcard_start_delete_mode,
    (void *)memcard_start_check_mode, 0,
};
#else
static void *memcard_mode_start_funcs[8] = {(void *)memcard_start_save_mode, (void *)memcard_start_save_sector_mode, (void *)memcard_start_load_mode, (void *)memcard_start_list_mode, (void *)memcard_start_list_and_load_mode, (void *)memcard_start_delete_mode, (void *)memcard_start_check_mode, 0};
#endif
#if VERSION == VERSION_JPN
static void *memcard_mode_update_funcs[8] = {
    (void *)memcard_update_save_mode, (void *)memcard_update_save_sector_mode, (void *)memcard_update_load_mode, (void *)memcard_update_list_mode, (void *)memcard_update_list_and_load_mode, (void *)memcard_update_delete_mode,
    (void *)memcard_update_check_mode, 0,
};
#else
static void *memcard_mode_update_funcs[8] = {(void *)memcard_update_save_mode, (void *)memcard_update_save_sector_mode, (void *)memcard_update_load_mode, (void *)memcard_update_list_mode, (void *)memcard_update_list_and_load_mode, (void *)memcard_update_delete_mode, (void *)memcard_update_check_mode, 0};
#endif
#if VERSION == VERSION_JPN
static void *memcard_submode_enter_funcs[41] = {
    (void *)memcard_enter_halt, (void *)memcard_enter_error, (void *)memcard_enter_nosave_exit, (void *)memcard_enter_mount, (void *)memcard_enter_check, (void *)memcard_enter_format_query,
    (void *)memcard_enter_format, (void *)memcard_enter_get_serial, (void *)memcard_enter_delete_tmp, (void *)memcard_enter_check_free, (void *)memcard_enter_check_exist, (void *)memcard_enter_overwrite_query,
    (void *)memcard_enter_delete_file, (void *)memcard_enter_create_tmp, (void *)memcard_enter_get_stat, (void *)memcard_enter_save_tmp, (void *)memcard_enter_set_stat, (void *)memcard_enter_delete_old,
    (void *)memcard_enter_rename, (void *)memcard_enter_check_free_last, (void *)memcard_enter_save_end, (void *)memcard_enter_noload_exit, (void *)memcard_enter_format_end, (void *)memcard_enter_load_file,
    (void *)memcard_enter_load_end, (void *)memcard_enter_get_list, (void *)memcard_enter_list_end, (void *)memcard_enter_nolist_exit, (void *)memcard_enter_delete_name, (void *)memcard_enter_delete_end,
    (void *)memcard_enter_nodel_exit, (void *)memcard_enter_nofile_checkfree, (void *)memcard_enter_noload_exit_nomsg, (void *)memcard_enter_get_list_middle, (void *)memcard_enter_check_end, (void *)memcard_enter_get_list_nobar,
    (void *)memcard_enter_save_sector_tmp, (void *)memcard_enter_save_header_tmp, (void *)memcard_enter_encoding, (void *)memcard_enter_attribute, 0,
};
#else
static void *memcard_submode_enter_funcs[41] = {(void *)memcard_enter_halt, (void *)memcard_enter_error, (void *)memcard_enter_nosave_exit, (void *)memcard_enter_mount, (void *)memcard_enter_check, (void *)memcard_enter_format_query, (void *)memcard_enter_format, (void *)memcard_enter_get_serial, (void *)memcard_enter_delete_tmp, (void *)memcard_enter_check_free, (void *)memcard_enter_check_exist, (void *)memcard_enter_overwrite_query, (void *)memcard_enter_delete_file, (void *)memcard_enter_create_tmp, (void *)memcard_enter_get_stat, (void *)memcard_enter_save_tmp, (void *)memcard_enter_set_stat, (void *)memcard_enter_delete_old, (void *)memcard_enter_rename, (void *)memcard_enter_check_free_last, (void *)memcard_enter_save_end, (void *)memcard_enter_noload_exit, (void *)memcard_enter_format_end, (void *)memcard_enter_load_file, (void *)memcard_enter_load_end, (void *)memcard_enter_get_list, (void *)memcard_enter_list_end, (void *)memcard_enter_nolist_exit, (void *)memcard_enter_delete_name, (void *)memcard_enter_delete_end, (void *)memcard_enter_nodel_exit, (void *)memcard_enter_nofile_checkfree, (void *)memcard_enter_noload_exit_nomsg, (void *)memcard_enter_get_list_middle, (void *)memcard_enter_check_end, (void *)memcard_enter_get_list_nobar, (void *)memcard_enter_save_sector_tmp, (void *)memcard_enter_save_header_tmp, (void *)memcard_enter_encoding, (void *)memcard_enter_attribute, 0};
#endif
#if VERSION == VERSION_JPN
static void *memcard_submode_update_funcs[41] = {
    (void *)memcard_update_halt, (void *)memcard_update_error, (void *)memcard_update_nosave_exit, (void *)memcard_update_mount, (void *)memcard_update_check, (void *)memcard_update_format_query,
    (void *)memcard_update_format, (void *)memcard_update_get_serial, (void *)memcard_update_delete_tmp, (void *)memcard_update_check_free, (void *)memcard_update_check_exist, (void *)memcard_update_overwrite_query,
    (void *)memcard_update_delete_file, (void *)memcard_update_create_tmp, (void *)memcard_update_get_stat, (void *)memcard_update_save_tmp, (void *)memcard_update_set_stat, (void *)memcard_update_delete_old,
    (void *)memcard_update_rename, (void *)memcard_update_check_free_last, (void *)memcard_update_save_end, (void *)memcard_update_noload_exit, (void *)memcard_update_format_end, (void *)memcard_update_load_file,
    (void *)memcard_update_load_end, (void *)memcard_update_get_list, (void *)memcard_update_list_end, (void *)memcard_update_nolist_exit, (void *)memcard_update_delete_name, (void *)memcard_update_delete_end,
    (void *)memcard_update_nodel_exit, (void *)memcard_update_nofile_checkfree, (void *)memcard_update_noload_exit_nomsg, (void *)memcard_update_get_list_middle, (void *)memcard_update_check_end, (void *)memcard_update_get_list_nobar,
    (void *)memcard_update_save_sector_tmp, (void *)memcard_update_save_header_tmp, (void *)memcard_update_encoding, (void *)memcard_update_attribute, 0,
};
#else
static void *memcard_submode_update_funcs[41] = {(void *)memcard_update_halt, (void *)memcard_update_error, (void *)memcard_update_nosave_exit, (void *)memcard_update_mount, (void *)memcard_update_check, (void *)memcard_update_format_query, (void *)memcard_update_format, (void *)memcard_update_get_serial, (void *)memcard_update_delete_tmp, (void *)memcard_update_check_free, (void *)memcard_update_check_exist, (void *)memcard_update_overwrite_query, (void *)memcard_update_delete_file, (void *)memcard_update_create_tmp, (void *)memcard_update_get_stat, (void *)memcard_update_save_tmp, (void *)memcard_update_set_stat, (void *)memcard_update_delete_old, (void *)memcard_update_rename, (void *)memcard_update_check_free_last, (void *)memcard_update_save_end, (void *)memcard_update_noload_exit, (void *)memcard_update_format_end, (void *)memcard_update_load_file, (void *)memcard_update_load_end, (void *)memcard_update_get_list, (void *)memcard_update_list_end, (void *)memcard_update_nolist_exit, (void *)memcard_update_delete_name, (void *)memcard_update_delete_end, (void *)memcard_update_nodel_exit, (void *)memcard_update_nofile_checkfree, (void *)memcard_update_noload_exit_nomsg, (void *)memcard_update_get_list_middle, (void *)memcard_update_check_end, (void *)memcard_update_get_list_nobar, (void *)memcard_update_save_sector_tmp, (void *)memcard_update_save_header_tmp, (void *)memcard_update_encoding, (void *)memcard_update_attribute, 0};
#endif
/* lbl_1_data_3C8E0..3CB50: jump table (compiler-generated) */
/* lbl_1_data_3CB68..3CC04: jump table (compiler-generated) */
/* lbl_1_data_3CC0C..3CDE0: jump table (compiler-generated) */
/* lbl_1_data_3CEF4..3CF18: jump table (compiler-generated) */

void memcard_init(void)
{

    int i;
    CardTask *e = memcard_slots;
    memcard_draw_count = 0;
    memcard_enabled = 1;
    for (i = 0; i < 2; i++, e++) {
        e->workArea = 0;
        e->work = 0;
        e->chan = i;
        e->mode = 0xff; e->submode_request = MEMCARD_SM_NONE; e->submode = MEMCARD_SM_NONE; e->prev_submode = MEMCARD_SM_NONE; e->retry_submode = MEMCARD_SM_NONE;
        e->detached = 0;
        e->message_row = -1;
        e->sub_message_row = -1;
        e->startBytes = 0;
        e->prev_progress = 0.0f;
        e->progress = 0.0f;
        e->flags = 0;
        e->probe_result = -3;
        e->prev_probe_result = -3;
        e->freeBlocks = -1;
        e->freeFiles = -1;
        e->game_card_serial = 0;
        e->has_game_card_serial = 0;
    }
    memcard_pending_request = memcard_slots[0];
    memcard_pending_request.chan = 2;
    memcard_pad_port = 0xff;
    memcard_last_slot = 5;
    memcard_slot_cursor = 0xff;
    memcard_last_result = 0;
    memcard_succeeded = 0;
    memcard_corrupt_file = 0;
    memcard_file_menu_wave_frames = 0;
    memcard_reset_game_data();
    memcard_race_settings = (SaveRaceSelect *)memcard_game_data.race_settings;
    memcard_message_slide_timer = 100;
    memcard_shown_message_rows[0] = -1;
    memcard_shown_message_rows[1] = -1;
}

void memcard_start_request(u8 mode, u8 slot, MemcardRequest *param) {
    CardTask *entry;
    s32 has0;
    s32 has1;
    s32 v;

    if (param->file_type == 1) {
        slot = 0;
    }
    switch (slot) {
    case 0:
    case 1:
        entry = memcard_slots;
        memcard_last_slot = slot;
        entry += slot;
        break;
    case 4:
        if (memcard_last_slot == 0 || memcard_last_slot == 1) {
            entry = memcard_slots;
            entry += memcard_last_slot;
            break;
        }
        {
            CardTask *pair = memcard_slots;
            has0 = pair[0].probe_result != -3;
            has1 = pair[1].probe_result != -3;
            if (has0 && !has1) {
                memcard_last_slot = 0;
                entry = pair;
                break;
            }
        }
        if (has1 && !has0) {
            memcard_last_slot = 1;
            entry = memcard_slots;
            entry += 1;
            break;
        }
        memcard_last_slot = 0;
        /* fallthrough */
    case 2:
    use_extra:
        memcard_slot_cursor = 2;
        entry = &memcard_pending_request;
        break;
    case 3:
        if (memcard_last_slot == 0 || memcard_last_slot == 1) {
            entry = memcard_slots;
            entry += memcard_last_slot;
            break;
        }
        goto use_extra; /* fzgx-allow: S1 case 3 shares case 2's tail; retail jumps into it rather than duplicating the block */
    }

    entry->work = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, sizeof(CardWork), (void *)((char *)((u8 *)"memcard.c")), MC_LINE(0x33C)));
    if (param->file_type == 0) {
        param->flags = 4;
    }
    entry->work->flags = param->flags;
    entry->work->file_type = param->file_type;
    entry->work->kind = &memcard_file_types[param->file_type];
    {
        CardWork *obj = entry->work;
        v = obj->kind->transfer_offset;
        if (v == -1) {
            obj->transfer_offset = 0;
        } else {
            obj->transfer_offset = v;
        }
    }
    entry->mode = mode;
    memcard_succeeded = 0;
    memcard_corrupt_file = 0;
    memcard_saving_file_name[0] = 0;

    if (mode == 6) {
        s32 i;
        entry->work->flags |= 0x20;
        entry->work->buffer = param->buffer;
        for (i = 0; i < 0x7F; i++) {
            MemcardCheckEntry *sub = &((MemcardCheckEntry *)entry->work->buffer)[i];
            if (sub->used != 0) {
                sub->kind = &memcard_file_types[sub->file];
                sub->found = 0;
            }
        }
    } else if (mode == 3 || mode == 4) {
        entry->work->flags |= 0x20;
        entry->work->file_types = param->file_types;
        entry->work->buffer = param->buffer;
        memcard_buffers_swapped = 0;
    } else if (mode == 5) {
        entry->work->flags |= 0x20;
        strcpy((void *)entry->work->fileName, (void *)entry->work->kind->name);
        strncat(entry->work->fileName, param->name, 0x1F - ((unsigned long)strlen(entry->work->fileName)));
        strcat((void *)entry->work->fileName, (void *)((char *)((u8 *)".dat")));
    } else {
        CardWork *obj = entry->work;
        u32 size = obj->kind->data_size;
        if (size == 0) {
            obj->flags |= 0x20;
            entry->work->dataSize = param->size;
            entry->work->size = (param->size + 0x405F) & ~0x1FFF;
            entry->work->transfer_size = entry->work->size;
            strcpy((void *)entry->work->fileName, (void *)entry->work->kind->name);
            strncat(entry->work->fileName, param->name, 0x1F - ((unsigned long)strlen(entry->work->fileName)));
            if (mode == 0) {
                strcpy((void *)memcard_saving_file_name, (void *)entry->work->fileName);
            }
            if (entry->work->flags & 0x1000) {
                strcpy((void *)entry->work->newName, (void *)entry->work->kind->name);
                strncat(entry->work->newName, param->new_name, 0x1F - ((unsigned long)strlen(entry->work->newName)));
            }
            entry->work->buffer = param->buffer;
        } else {
            obj->dataSize = size;
            entry->work->size = (entry->work->kind->data_size + 0x405F) & ~0x1FFF;
            if (entry->work->kind->transfer_offset != -1) {
                entry->work->transfer_size = entry->work->kind->transfer_size;
            } else {
                entry->work->transfer_size = entry->work->size;
            }
            strcpy((void *)entry->work->fileName, (void *)entry->work->kind->name);
            if (mode == 0) {
                strcpy((void *)memcard_saving_file_name, (void *)entry->work->fileName);
            }
            entry->work->buffer = alloc_from_heap(__OSCurrHeap, entry->work->size, (void *)((char *)((u8 *)"memcard.c")), MC_LINE(0x3A8));
            mem_util_set(entry->work->buffer, 0, entry->work->size);
        }
    }

    ((MemcardStartFunc *)(((u8 *)memcard_mode_start_funcs)))[mode](param, entry);
}

static inline int memcard_poll_slot_confirm(void) {
    if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
        sound_se_play_always(0xA9011100);
        return 1;
    }
    return 0;
}

static inline void memcard_request_exit_submode(CardTask *e) {
    switch (e->mode) {
    case 2:
        e->submode_request = MEMCARD_SM_NOLOAD_EXIT_NOMSG;
        break;
    case 0:
    case 1:
        e->submode_request = MEMCARD_SM_NOSAVE_EXIT;
        break;
    case 3:
    case 4:
        e->submode_request = MEMCARD_SM_NOLIST_EXIT;
        break;
    case 5:
        e->submode_request = MEMCARD_SM_NODEL_EXIT;
        break;
    }
}

static inline int memcard_wait_confirm_delay(CardTask *e) {
    if (!(e->flags & 1)) {
        e->delay_timer = 12;
        e->flags |= 1;
        return 0;
    }
    if (e->delay_timer > 0) {
        e->delay_timer--;
        return 0;
    }
    return 1;
}

static inline void memcard_reset_slot_state(CardTask *e) {
    e->submode = MEMCARD_SM_NONE;
    e->prev_submode = MEMCARD_SM_NONE;
    e->retry_submode = MEMCARD_SM_NONE;
    e->detached = 0;
    e->message_row = -1;
    e->sub_message_row = -1;
    e->startBytes = 0;
    e->prev_progress = 0.0f;
    e->progress = 0.0f;
    e->flags &= ~4;
    e->freeBlocks = -1;
    e->freeFiles = -1;
}

static inline void memcard_commit_slot_select(void) {
    CardTask *e = &memcard_slots[memcard_slot_cursor];
    CardTask *cur = &memcard_pending_request;

    e->mode = cur->mode;
    e->submode_request = cur->submode_request;
    e->submode = MEMCARD_SM_NONE;
    e->prev_submode = MEMCARD_SM_NONE;
    e->retry_submode = MEMCARD_SM_NONE;
    e->detached = 0;
    memcard_last_slot = memcard_slot_cursor;
    e->work = cur->work;
    if (memcard_slot_answer == 2) {
        e->flags |= 4;
        if (e->work != NULL) {
            e->work->flags &= ~4;
            e->work->result = -120;
        }
    }
    cur->work->flags &= ~2;
    cur->work = NULL;
    cur->mode = 0xFF;
    cur->submode_request = MEMCARD_SM_NONE;
    memcard_reset_slot_state(&memcard_pending_request);
    memcard_slot_cursor = 0xFF;
}

void memcard_update_slot_select(void) {
    u8 idx;
    int is_game_file;
    GamePad *input;

    idx = memcard_last_slot;
    is_game_file = 0;
    if (idx == 0 && memcard_slots[0].work != NULL) {
        if (((memcard_slots))[0].work->file_type == 1) {
            is_game_file = 1;
        } else {
            is_game_file = 0;
        }
    }

    if (idx == 0 && is_game_file) {
        memcard_slot_answer = 1;
        memcard_slot_cursor = 0;
    } else if (memcard_slot_answer == 0) {
        input = &pad_buttons[0];
        if (((input->repeat.buttons & 1) || (input->repeat.analog & 1)) && memcard_slot_cursor == 1) {
            sound_se_play_always(0xA9011300);
            memcard_slot_cursor = 0;
        } else if ((((input->repeat.buttons >> 1) & 1) || ((pad_buttons[0].repeat.analog >> 1) & 1)) &&
                   memcard_slot_cursor == 0) {
            sound_se_play_always(0xA9011300);
            memcard_slot_cursor = 1;
        }
        memcard_slot_answer = memcard_poll_slot_confirm();
    }

    switch (memcard_slot_answer) {
    case 2:
        memcard_request_exit_submode(&memcard_pending_request);
        memcard_slot_cursor = 0;
        /* fallthrough */
    case 1:
        if (memcard_slot_answer == 1 && !memcard_wait_confirm_delay(&memcard_pending_request)) {
            break;
        }
        memcard_commit_slot_select();
        break;
    case 0:
    default:
        break;
    }
}

static char memcard_str_fzero_gx[12] = "F-ZERO GX";
static char memcard_str_path_memcard_dir[12] = "./memcard/";
static char memcard_str_sys_bin[8] = "sys.bin";
static char memcard_str_sys_e_bin[12] = "sys_e.bin";
#if VERSION == VERSION_PAL
static char memcard_str_pal_sys_g_bin[] = "sys_g.bin";
static char memcard_str_pal_gho_e_bin[] = "gho_e.bin";
static char memcard_str_pal_gho_g_bin[] = "gho_g.bin";
static char memcard_str_pal_gar_e_bin[] = "gar_e.bin";
static char memcard_str_pal_gar_g_bin[] = "gar_g.bin";
static char memcard_str_pal_emb_e_bin[] = "emb_e.bin";
static char memcard_str_pal_emb_g_bin[] = "emb_g.bin";
static char memcard_str_pal_rep_e_bin[] = "rep_e.bin";
static char memcard_str_pal_rep_g_bin[] = "rep_g.bin";
static char memcard_str_pal_sys_f_bin[] = "sys_f.bin";
static char memcard_str_pal_gho_f_bin[] = "gho_f.bin";
static char memcard_str_pal_gar_f_bin[] = "gar_f.bin";
static char memcard_str_pal_emb_f_bin[] = "emb_f.bin";
static char memcard_str_pal_rep_f_bin[] = "rep_f.bin";
static char memcard_str_pal_sys_s_bin[] = "sys_s.bin";
static char memcard_str_pal_gho_s_bin[] = "gho_s.bin";
static char memcard_str_pal_gar_s_bin[] = "gar_s.bin";
static char memcard_str_pal_emb_s_bin[] = "emb_s.bin";
static char memcard_str_pal_rep_s_bin[] = "rep_s.bin";
static char memcard_str_pal_sys_i_bin[] = "sys_i.bin";
static char memcard_str_pal_gho_i_bin[] = "gho_i.bin";
static char memcard_str_pal_gar_i_bin[] = "gar_i.bin";
static char memcard_str_pal_emb_i_bin[] = "emb_i.bin";
static char memcard_str_pal_rep_i_bin[] = "rep_i.bin";
#endif
static char memcard_str_dvd_cannot_open[24] = "DVDOpen: cannot open.\n";
static char memcard_str_dvd_cannot_read[24] = "avDVDRead: cannot read";

#if VERSION == VERSION_PAL
/* GFZP01 only: USA inlines this header/banner loader at six sites (memcard_update_save_mode x5, memcard_update_save_sector_mode); PAL calls it and picks the localized file by language. */
static void memcard_build_file_header(CardTask *a) {
    DVDFileInfo info;
    char path[0x40];
    const MemcardFileType *kind = a->work->kind;

    a->work->buffer->type = a->work->file_type;
    a->work->buffer->version = kind->version;
    strncpy(a->work->buffer->title, (void *)((memcard_str_fzero_gx)), 0x20);
    strcpy(path, memcard_str_path_memcard_dir);
    if (main_language != LANGUAGE_JAPANESE && strcmp(kind->file, (memcard_str_sys_bin)) == 0) {
        strcat(path, memcard_str_sys_e_bin);
    } else {
        strcat(path, kind->file);
    }
    if (main_language != LANGUAGE_ENGLISH) {
        strcpy(path, memcard_str_path_memcard_dir);
    }
    if (main_language == LANGUAGE_GERMAN) {
        if (strcmp(kind->file, memcard_str_sys_e_bin) == 0) {
            strcat(path, memcard_str_pal_sys_g_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gho_e_bin) == 0) {
            strcat(path, memcard_str_pal_gho_g_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gar_e_bin) == 0) {
            strcat(path, memcard_str_pal_gar_g_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_emb_e_bin) == 0) {
            strcat(path, memcard_str_pal_emb_g_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_rep_e_bin) == 0) {
            strcat(path, memcard_str_pal_rep_g_bin);
        }
    } else if (main_language == LANGUAGE_FRENCH) {
        if (strcmp(kind->file, memcard_str_sys_e_bin) == 0) {
            strcat(path, memcard_str_pal_sys_f_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gho_e_bin) == 0) {
            strcat(path, memcard_str_pal_gho_f_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gar_e_bin) == 0) {
            strcat(path, memcard_str_pal_gar_f_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_emb_e_bin) == 0) {
            strcat(path, memcard_str_pal_emb_f_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_rep_e_bin) == 0) {
            strcat(path, memcard_str_pal_rep_f_bin);
        }
    } else if (main_language == LANGUAGE_SPANISH) {
        if (strcmp(kind->file, memcard_str_sys_e_bin) == 0) {
            strcat(path, memcard_str_pal_sys_s_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gho_e_bin) == 0) {
            strcat(path, memcard_str_pal_gho_s_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gar_e_bin) == 0) {
            strcat(path, memcard_str_pal_gar_s_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_emb_e_bin) == 0) {
            strcat(path, memcard_str_pal_emb_s_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_rep_e_bin) == 0) {
            strcat(path, memcard_str_pal_rep_s_bin);
        }
    } else if (main_language == LANGUAGE_ITALIAN) {
        if (strcmp(kind->file, memcard_str_sys_e_bin) == 0) {
            strcat(path, memcard_str_pal_sys_i_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gho_e_bin) == 0) {
            strcat(path, memcard_str_pal_gho_i_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_gar_e_bin) == 0) {
            strcat(path, memcard_str_pal_gar_i_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_emb_e_bin) == 0) {
            strcat(path, memcard_str_pal_emb_i_bin);
        }
         else if (strcmp(kind->file, memcard_str_pal_rep_e_bin) == 0) {
            strcat(path, memcard_str_pal_rep_i_bin);
        }
    }
    if (!DVDOpen(path, &info)) {
        OSPanic(("memcard.c"), MC_LINE(1290), (memcard_str_dvd_cannot_open));
    }
    if (a->work->flags & 0x20) {
        if (disc_read_sync(&info, a->work->buffer->icon, 0x800, 0x1800) == 0) {
            OSPanic(("memcard.c"), MC_LINE(1295), (memcard_str_dvd_cannot_read));
        }
    } else {
        if (disc_read_sync(&info, a->work->buffer->banner, 0x2000, 0) == 0) {
            OSPanic(("memcard.c"), MC_LINE(1299), (memcard_str_dvd_cannot_read));
        }
    }
    DVDClose(&info);
}
#endif

void memcard_enter_halt(CardTask *card_slot) {
    OSReport("%1d Wrong Submode.\nresult: %d\nsubmode:%s\n", card_slot->chan, card_slot->work->result, memcard_submode_names[card_slot->prev_submode]);
    OSPanic("memcard.c", MC_LINE(1322), "halt.\n");
}

// memcard_update_halt: empty in retail (single blr).

void memcard_update_halt(void) {
}

void memcard_enter_error(CardTask *obj)
{
switch (obj->work->result) {
case -2:
obj->message_row = 1;
break;
case -3:
obj->message_row = 0;
break;
case -6:
case -5:
obj->message_row = MC_RAW(0x20);
break;
case -0xd:
obj->message_row = MC_RAW(0x21);
break;
case -8:
switch (obj->work->kind->caption) {
case MC_RAW(0x50):
default:
obj->message_row = MC_RAW(0x2b);
break;
case MC_RAW(0x4F):
case MC_RAW(0x51):
case MC_RAW(0x52):
case MC_RAW(0x53):
#if VERSION == VERSION_PAL
case 0x59:
#else
case MC_RAW(0x54):
#endif
obj->message_row = MC_RAW(0x2a);
break;
}
break;
case -9:
switch (obj->work->kind->caption) {
case MC_RAW(0x50):
default:
obj->message_row = MC_RAW(0x2d);
break;
case MC_RAW(0x4F):
case MC_RAW(0x51):
case MC_RAW(0x52):
case MC_RAW(0x53):
#if VERSION == VERSION_PAL
case 0x59:
#else
case MC_RAW(0x54):
#endif
obj->message_row = MC_RAW(0x2c);
break;
}
break;
case -4:
obj->message_row = MC_RAW(0x38);
break;
case -0x7b:
obj->message_row = MC_RAW(0x37);
break;
case -0x7c:
obj->message_row = MC_RAW(0x36);
break;
case -0x7d:
obj->message_row = MC_RAW(0x2f);
break;
case -0x7e:
obj->message_row = MC_RAW(0x29);
break;
case -0x7f:
obj->message_row = MC_RAW(0x1f);
break;
case -0x77:
if (mode_current == MD_OPTION) {
obj->message_row = MC_RAW(0x4d);
} else {
obj->message_row = MC_RAW(0x4c);
}
break;
case -0x80:
obj->message_row = 2;
break;
case -0x7a:
obj->message_row = 3;
break;
default:
OSReport("result: %d\n", obj->work->result);
OSPanic("memcard.c", MC_LINE(0x5a3), "Wrong error occured.\n");
break;
}
switch (obj->mode) {
case 2:
switch (obj->work->flags & 0xc03) {
case 0x802:
obj->sub_message_row = 0xf;
break;
case 3:
obj->sub_message_row = 0xe;
break;
case 1:
obj->sub_message_row = 4;
break;
case 2:
obj->sub_message_row = 0xe;
break;
case 0x400:
obj->sub_message_row = 0x15;
break;
default:
obj->sub_message_row = 4;
break;
}
break;
case 0:
case 1:
switch (obj->work->flags & 0x403) {
case 3:
obj->sub_message_row = 0xe;
break;
case 1:
obj->sub_message_row = 5;
break;
case 2:
obj->sub_message_row = 0xe;
break;
case 0x400:
obj->sub_message_row = 0x16;
break;
default:
obj->sub_message_row = 5;
break;
}
break;
case 3:
case 4:
switch (obj->work->flags & 0x403) {
case 0x800:
obj->sub_message_row = 0xf;
break;
case 3:
obj->sub_message_row = 0xe;
break;
case 1:
obj->sub_message_row = 6;
break;
case 2:
obj->sub_message_row = 0xe;
break;
case 0x400:
obj->sub_message_row = 0x17;
break;
default:
obj->sub_message_row = 6;
break;
}
break;
case 5:
switch (obj->work->flags & 0x403) {
case 3:
obj->sub_message_row = 0xe;
break;
case 1:
obj->sub_message_row = 7;
break;
case 2:
obj->sub_message_row = 0xe;
break;
case 0x400:
obj->sub_message_row = 0x18;
break;
default:
obj->sub_message_row = 7;
break;
}
break;
case 6:
switch (obj->work->flags & 0x403) {
case 3:
obj->sub_message_row = 0xe;
break;
case 1:
obj->sub_message_row = 8;
break;
case 2:
obj->sub_message_row = 0xe;
break;
case 0x400:
obj->sub_message_row = 0x19;
break;
default:
obj->sub_message_row = 8;
break;
}
break;
default:
OSPanic("memcard.c", MC_LINE(0x627), "Please make caption list.\n");
break;
}
obj->flags |= 4;
obj->work->flags &= ~4;
obj->work->timeout = 0;
}

// memcard_update_error: empty in retail (single blr).

void memcard_update_error(void) {
}

void memcard_enter_nosave_exit(CardTask *data) {
    data->message_row = 30;
    data->sub_message_row = 14;
    data->flags |= 4;
}

// memcard_update_nosave_exit: empty in retail (single blr).

void memcard_update_nosave_exit(void) {
}

void memcard_detach_callback(int index) {
    memcard_slots[index].detached = 1;
}

/* VIEWS */
void memcard_enter_mount(CardTask *obj) {
    obj->workArea = alloc_from_heap(__OSCurrHeap, 0xA000,
                           (void *)"memcard.c", MC_LINE(0x657));
    obj->work->timeout = 0x12c;
    obj->detached = 0;
    CARDMountAsync(obj->chan, obj->workArea, (CARDCallback)memcard_detach_callback, 0);
}

void memcard_update_mount(CardTask *task) {
    int status;

    status = CARDGetResultCode(task->chan);
    task->work->result = status;
    if (task->work->result == -3 && task->probe_result == -2) {
        task->work->result = task->probe_result;
    }
#if VERSION == VERSION_PAL
    if (task->work->result != -1) {
        while (CARDGetSerialNo(task->chan, &task->serial) == -1) {
        }
    }
#elif VERSION == VERSION_USA
    if (task->work->result != -1 &&
        CARDGetSerialNo(task->chan, &task->serial)) {
        task->serial = 0;
    }
#endif
    if (task->work->result != -1) {
        task->work->timeout = 0;
    }
}

void memcard_enter_check(CardTask *task) {
    task->work->timeout = 300;
    CARDCheckAsync(task->chan, 0);
}

// memcard_update_check: main_rel .text:0x000AB5CC size 0x50

// Load byte from arg, call CARDGetResultCode, store result at struct offset 0x4, clear offset 0x2 if not -1.

void memcard_update_check(CardTask *task) {
    u8 byte_val = task->chan;
    int result = CARDGetResultCode(byte_val);

    CardWork *s = task->work;
    s->result = result;

    s = task->work;
    if (s->result != -1) {
        s->timeout = 0;
    }
}

void memcard_enter_format_query(CardTask *task) {
    CardWork *state = task->work;
    state->selection = 1;
    task->message_row = -1;
    task->sub_message_row = -1;
    task->flags = task->flags & 0xFE;
#if VERSION != VERSION_JPN
    task->flags = 0;
#endif
}

#define DATA_A9011300 0xA9011300

#define DATA_A9011100 0xA9011100

void memcard_update_format_query(CardTask *task) {
    CardWork *state;
    s32 value;

    if ((task->flags & 1) == 0) {
        state = task->work;
        if ((PAD_BIT(pad_buttons[0].repeat.buttons, 0) != 0 ||
             PAD_BIT(pad_buttons[0].repeat.analog, 0) != 0) &&
            state->selection == 1) {
            sound_se_play_always(DATA_A9011300);
            state->selection = 0;
        /* Volatile prevents the compiler from reusing the first status read. */
        } else if ((PAD_BIT(pad_buttons[0].repeat.buttons, 1) != 0 ||
                    PAD_BIT(pad_buttons[0].repeat.analog, 1) != 0) &&
                   state->selection == 0) {
            sound_se_play_always(DATA_A9011300);
            state->selection = 1;
        }

        if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) != 0) {
            sound_se_play_always(DATA_A9011100);
            value = 1;
        } else {
            value = 0;
        }
        state = task->work;
        state->result = value;
        state = task->work;
        if (state->result == 2) {
            state->selection = 1;
        }
    }
}

// memcard_enter_format: main_rel .text:0x000AB75C size 0x68

void memcard_enter_format(CardTask *task) {
    task->work->timeout = 0x12c;
    task->startBytes = CARDGetXferredBytes(task->chan);
    task->progress = 0.0f;
    task->flags |= 2;
    CARDFormatAsync(task->chan, 0);
}

void memcard_update_format(CardTask *task) {
    task->work->result = CARDGetResultCode(task->chan);
    task->progress = (s32)(CARDGetXferredBytes(task->chan) - task->startBytes) / 40960.0f;
    if (task->work->result != -1) {
        task->flags &= ~2;
        task->work->timeout = 0;
        task->flags &= ~16;
    }
}

// memcard_enter_get_serial: main_rel .text:0x000AB870 size 0x10

void memcard_enter_get_serial(CardTask *task) {
    task->work->timeout = 0x12c;
}

// memcard_update_get_serial: main_rel .text:0x000AB880 size 0x58

void memcard_update_get_serial(CardTask *task) {
    CardWork *s = task->work;
    int result = CARDGetSerialNo(task->chan, &s->serial);

    s = task->work;
    s->result = result;

    s = task->work;
    if (s->result != -1) {
        s->timeout = 0;
    }
}

void memcard_enter_delete_tmp(CardTask *task) {
    char data[0x40];

    strcpy(data, task->work->fileName);
    strcat(data, ".000");
    ((u16 *)task->work)[1] = 0x12c;
    CARDDeleteAsync(task->chan, data, 0);
}

// memcard_update_delete_tmp: main_rel .text:0x000AB93C size 0x50

void memcard_update_delete_tmp(CardTask *task) {
    u8 byte_val = task->chan;
    int result = CARDGetResultCode(byte_val);

    CardWork *s = task->work;
    s->result = result;

    s = task->work;
    if (s->result != -1) {
        s->timeout = 0;
    }
}

void memcard_enter_check_free(CardTask *task) {
    task->work->timeout = 300;
}

void memcard_update_check_free(CardTask *task) {
    s32 result = CARDFreeBlocks(task->chan, &task->work->freeBytes,
        &task->work->freeFiles);
    task->work->result = result;
    if (task->work->result == 0) {
        task->work->flags |= 0x80;
    }
    if (task->work->result != -1) {
        task->work->timeout = 0;
    }
}

void memcard_enter_nofile_checkfree(CardTask *task) {
    task->work->timeout = 0x12c;
}

void memcard_update_nofile_checkfree(CardTask *task) {
    s32 result = CARDFreeBlocks(task->chan, &task->work->freeBytes,
        &task->work->freeFiles);
    task->work->result = result;
    if (task->work->result == 0) {
        task->work->flags |= 0x80;
    }
    if (task->work->result != -1) {
        task->work->timeout = 0;
    }
}

void memcard_enter_check_exist(CardTask *task) {
    task->work->timeout = 0x12c;
}

void memcard_update_check_exist(CardTask *task) {
    char local[0x40];

    strcpy(local, task->work->fileName);
    strcat(local, ".dat");
    task->work->result =
        CARDOpen(task->chan, local, &task->fileInfo);
    if (task->work->result != -1) {
        task->work->timeout = 0;
    }
}

void memcard_enter_overwrite_query(CardTask *task) {
    task->work->selection = 1;
    task->message_row = -1;
    task->sub_message_row = -1;
    task->flags &= 0xfe;
}
#undef DATA_A9011300
#undef DATA_A9011100

/* VIEWS */
/* pad_buttons: .bss size 0x50, referenced by 67 functions, shape {'object': 301} */

void memcard_update_overwrite_query(CardTask *task) {
CardWork *state;
s32 value;
if ((task->flags & 1) == 0) {
state = task->work;
if (((((GamePadOverwriteQuery *)&pad_buttons[0])->repeat_buttons & 1) != 0 ||
(((GamePadOverwriteQuery *)&pad_buttons[0])->repeat_analog & 1) != 0) &&
state->selection == 1) {
sound_se_play_always(0xA9011300 );
state->selection = 0;
/* Volatile prevents the compiler from reusing the first status read. */
} else if ((((*((u16 *)&((GamePadOverwriteQuery *)&pad_buttons[0])->repeat_buttons) >> 1) & 1) != 0 ||
((((GamePadOverwriteQuery *)&pad_buttons[0])->repeat_analog >> 1) & 1) != 0) &&
state->selection == 0) {
sound_se_play_always(0xA9011300 );
state->selection = 1;
}
if (((((GamePadOverwriteQuery *)&pad_buttons[0])->pressed_buttons >> 8) & 1) != 0) {
sound_se_play_always(0xA9011100 );
value = 1;
} else {
value = 0;
}
state = task->work;
state->result = value;
state = task->work;
if (state->result == 2) {
state->selection = 1;
}
}
}

void memcard_enter_delete_file(CardTask *task) {
    CardTask *state;

    state = (CardTask *)task;
    state->work->timeout = 0x12c;
    CARDFastDeleteAsync(task->chan, task->fileInfo.fileNo, 0);
}

void memcard_update_delete_file(CardTask *task) {
    task->work->result = CARDGetResultCode(task->chan);
    if (task->work->result != -1) {
        task->work->timeout = 0;
    }
}

void memcard_enter_create_tmp(CardTask *task) {
    char local[0x40];

    strcpy(local, task->work->fileName);
    strcat(local, ".000");
    task->work->timeout = 0x12c;
    CARDCreateAsync(task->chan, local, (u32)task->work->size,
        &task->fileInfo, 0);
}

void memcard_update_create_tmp(CardTask *task) {
    task->work->result = CARDGetResultCode(task->chan);
    if (task->work->result != -1) {
        task->work->timeout = 0;
    }
}

void memcard_enter_get_stat(CardTask *task) {
    task->work->timeout = 0x12c;
}

// Read the status of the file and clear the timeout when the card has answered.

void memcard_update_get_stat(CardTask *task) {
    task->work->result =
        CARDGetStatus(task->chan, task->fileInfo.fileNo, &task->work->stat);
    if (task->work->result != -1) {
        task->work->timeout = 0;
    }
}

void memcard_enter_save_tmp(CardTask *task) {
    task->work->timeout = 300;
    task->startBytes = ((s32)CARDGetXferredBytes(task->chan));
    task->progress = 0.0f;
    task->flags |= 2;
    CARDWriteAsync(&task->fileInfo, task->work->buffer, task->work->size, 0, 0);
}

void memcard_update_save_tmp(void *card_slot) {
    CardTask *obj = (CardTask *)card_slot;
    obj->work->result = CARDGetResultCode(obj->chan);
    obj->progress = (f32)(s32)(CARDGetXferredBytes(obj->chan) - obj->startBytes) / (u32)(obj->work->size + 0x2000);
    if ((s32)obj->work->result != -1) {
        obj->flags = obj->flags & 0xFFFFFFFD;
        obj->work->timeout = 0;
    }
}

void memcard_enter_save_sector_tmp(CardTask *task) {
    char path[0x40];
    s32 value;
    u8 *data;
    s32 aligned;

    task->work->timeout = 300;
    strcpy(path, task->work->fileName);
    strcat(path, ".dat");
    value = CARDOpen(task->chan, path, &task->fileInfo);
    task->work->result = value;
    task->startBytes = CARDGetXferredBytes(task->chan);
    task->progress = 0.0f;
    task->flags |= 2;
    data = (u8 *)task->work->buffer + task->work->kind->transfer_offset;
    aligned = (task->work->kind->transfer_size + 0x1fff) & ~0x1fff;
    CARDWriteAsync(&task->fileInfo, data, aligned,
                task->work->kind->transfer_offset, 0);
}

void memcard_update_save_sector_tmp(CardTask *target) {
    f32 numerator;
    f32 denominator;
    f32 ratio;

    target->work->result = CARDGetResultCode(target->chan);

    ratio = ((target->work->kind->transfer_size + 0x1fff) & ~0x1fff);
    denominator = (((target->work->kind->transfer_size + 0x1fff) & ~0x1fff) + 0x4000);
    ratio = ratio / denominator;

    numerator = (s32)(CARDGetXferredBytes(target->chan) - target->startBytes);
    denominator = (((target->work->kind->transfer_size + 0x1fff) & ~0x1fff) + 0x2000);
    target->progress = ratio * numerator / denominator;

    if (target->work->result != -1 && target->work->result != 0) {
        target->flags = target->flags & 0xfffffffd;
        target->work->timeout = 0;
    }
}

// Set the timeout, note the bytes transferred so far and write the header of the temporary file.

void memcard_enter_save_header_tmp(CardTask *task) {
    task->work->timeout = 300;
    task->startBytes = CARDGetXferredBytes(task->chan);
    CARDWriteAsync(&task->fileInfo, task->work->buffer, 0x4000, 0, 0);
}

/* VIEWS */
void memcard_update_save_header_tmp(CardTask *target) {
    f32 fraction;
    int rounded;

    rounded = (target->work->kind->transfer_size + 0x1fff) & ~0x1fff;
    fraction = (u32)rounded;
    fraction = fraction / (u32)(rounded + 0x4000);
    target->work->result = CARDGetResultCode(target->chan);
    target->progress = fraction + (1.0f - fraction) *
        (s32)(CARDGetXferredBytes(target->chan) - target->startBytes) / 24576.0f;
    if (target->work->result != -1) {
        target->flags = target->flags & ~2;
        target->work->timeout = 0;
    }
}

void memcard_enter_set_stat(CardTask *target) {
    target->work->timeout = 300;
    CARDSetStatusAsync(target->chan, target->fileInfo.fileNo, &target->work->stat, 0);
}

void memcard_update_set_stat(CardTask *target) {
    target->work->result = CARDGetResultCode(target->chan);
    if (target->work->result != -1) {
        target->work->timeout = 0;
    }
}

void memcard_enter_delete_old(CardTask *target) {
    char data[0x40];

    strcpy(data, target->work->fileName);
    strcat(data, ".dat");
    target->work->timeout = 300;
    CARDDeleteAsync(target->chan, data, 0);
}

void memcard_update_delete_old(CardTask *target) {
    target->work->result = CARDGetResultCode(target->chan);
    if (target->work->result != -1) {
        target->work->timeout = 0;
    }
}

void memcard_enter_rename(CardTask *target) {
    char old_file_name[0x40];
    char new_file_name[0x40];

    strcpy(old_file_name, target->work->fileName);
    strcpy(new_file_name, target->work->fileName);
    strcat(old_file_name, ".000");
    strcat(new_file_name, ".dat");
    target->work->timeout = 300;
    CARDRenameAsync(target->chan, old_file_name, new_file_name, 0);
}

void memcard_update_rename(CardTask *target) {
    target->work->result = CARDGetResultCode(target->chan);
    if (target->work->result != -1) {
        target->work->timeout = 0;
    }
}

void memcard_enter_check_free_last(CardTask *target) {
    target->work->timeout = 300;
}

void memcard_update_check_free_last(CardTask *target) {
    target->work->result =
        CARDFreeBlocks(target->chan, (s32 *)&target->work->freeBytes, (s32 *)&target->work->freeFiles);
    if (target->work->result == 0) {
        target->work->flags |= 0x80;
    }
    if (target->work->result != -1) {
        target->work->timeout = 0;
    }
}

void memcard_enter_save_end(CardTask *card_slot) {
    MemcardFile *spare_buffer;
    MemcardFile *swap_buffer;
    CardWork *work;
    CardWork *status_work;
    CardWork *buffer_work;
    CardWork *swap_work;

    if (card_slot->workArea != 0) {
        do {

        } while (CARDUnmount(card_slot->chan) == -1);
        alloc_free_to_heap(__OSCurrHeap, card_slot->workArea, (const char *)("memcard.c"), MC_LINE(0x3C8));
        card_slot->detached = 0;
        card_slot->workArea = NULL;
        work = card_slot->work;
        work->serialLo = 0;
        work->serialHi = 0;
    }
    status_work = card_slot->work;
    if (status_work->flags & 0x80) {
        card_slot->freeBlocks = (s32)status_work->freeBytes / 8192;
        card_slot->freeFiles = card_slot->work->freeFiles;
    }
    buffer_work = card_slot->work;
    if (!(buffer_work->flags & 0x20)) {
        alloc_free_to_heap(__OSCurrHeap, buffer_work->buffer, (const char *)("memcard.c"), MC_LINE(0x3D4));
    }
    if (card_slot->mode == 4) {
        if (memcard_buffers_swapped != 0) {
            swap_work = card_slot->work;
            swap_buffer = swap_work->buffer;
            swap_work->buffer = swap_work->fileBuffer;
            swap_work->fileBuffer = swap_buffer;
            memcard_buffers_swapped = 0;
        }
        spare_buffer = card_slot->work->fileBuffer;
        if (spare_buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, spare_buffer, (const char *)("memcard.c"), MC_LINE(0x3DE));
            card_slot->work->fileBuffer = NULL;
        }
    }
    card_slot->message_row = MC_RAW(0x30);
    card_slot->sub_message_row = 0xE;
    card_slot->flags |= 4;
}

// memcard_update_save_end: empty in retail (single blr).

void memcard_update_save_end(void) {
}

void memcard_enter_noload_exit(CardTask *data) {
    data->message_row = MC_RAW(0x33);
    data->sub_message_row = 0xe;
    data->flags |= 4;
}

// memcard_update_noload_exit: empty in retail (single blr).

void memcard_update_noload_exit(void) {
}

void memcard_enter_noload_exit_nomsg(CardTask *self) {
    self->flags |= 4;
}

// memcard_update_noload_exit_nomsg: empty in retail (single blr).

void memcard_update_noload_exit_nomsg(void) {
}

// memcard_enter_format_end: Write struct fields at offsets 0x8, 0xa, and 0x2a (with OR).

void memcard_enter_format_end(CardTask *data) {
    data->message_row = MC_RAW(0x34);
    data->sub_message_row = 0xe;
    data->flags |= 4;
}

// memcard_update_format_end: empty in retail (single blr).

void memcard_update_format_end(void) {
}

void memcard_enter_load_file(void *task) {
    CardTask *obj = (CardTask *)task;
    obj->work->timeout = 0x12c;
    CARDReadAsync(&obj->fileInfo, obj->work->buffer, obj->work->size, 0, 0);
}

void memcard_update_load_file(void *task) {
    CardTask *obj = (CardTask *)task;
    s32 result;

    result = CARDGetResultCode(obj->chan);
    obj->work->result = result;
    if (obj->work->result != -1) {
        obj->work->timeout = 0;
    }
}

void memcard_enter_load_end(CardTask *card_slot) {
    MemcardFile *spare_buffer;
    MemcardFile *swap_buffer;
    CardWork *work;
    CardWork *status_work;
    CardWork *buffer_work;
    CardWork *swap_work;

    if (card_slot->workArea != 0) {
        do {

        } while (CARDUnmount(card_slot->chan) == -1);
        alloc_free_to_heap(__OSCurrHeap, card_slot->workArea, (const char *)("memcard.c"), MC_LINE(0x3C8));
        card_slot->detached = 0;
        card_slot->workArea = NULL;
        work = card_slot->work;
        work->serialLo = 0;
        work->serialHi = 0;
    }
    status_work = card_slot->work;
    if (status_work->flags & 0x80) {
        card_slot->freeBlocks = (s32)status_work->freeBytes / 8192;
        card_slot->freeFiles = card_slot->work->freeFiles;
    }
    buffer_work = card_slot->work;
    if (!(buffer_work->flags & 0x20)) {
        alloc_free_to_heap(__OSCurrHeap, buffer_work->buffer, (const char *)("memcard.c"), MC_LINE(0x3D4));
    }
    if (card_slot->mode == 4) {
        if (memcard_buffers_swapped != 0) {
            swap_work = card_slot->work;
            swap_buffer = swap_work->buffer;
            swap_work->buffer = swap_work->fileBuffer;
            swap_work->fileBuffer = swap_buffer;
            memcard_buffers_swapped = 0;
        }
        spare_buffer = card_slot->work->fileBuffer;
        if (spare_buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, spare_buffer, (const char *)("memcard.c"), MC_LINE(0x3DE));
            card_slot->work->fileBuffer = NULL;
        }
    }
    card_slot->message_row = MC_RAW(0x35);
    card_slot->sub_message_row = 0xE;
    card_slot->flags |= 4;
}

// memcard_update_load_end: empty in retail (single blr).

void memcard_update_load_end(void) {
}

void memcard_enter_nolist_exit(CardTask *state) {
    state->message_row = MC_RAW(0x3c);
    state->sub_message_row = 0xe;
    state->flags |= 4;
}

// memcard_update_nolist_exit: empty in retail (single blr).

void memcard_update_nolist_exit(void) {
}

uintptr_t memcard_enter_get_list(CardTask *card_slot) {
    CardWork *job;
    card_slot->file_no = 0;
    card_slot->entry_count = 0;
    card_slot->progress = 0.0f;
    card_slot->flags = (card_slot->flags | 2);
    job = card_slot->work;
    job->timeout = 300;
    return (uintptr_t)job;
}

void memcard_update_get_list(CardTask *obj) {
    s32 result;

    result = CARDGetStatus(obj->chan, obj->file_no,
                          &obj->work->stat);
    obj->work->result = result;
    obj->progress = (obj->file_no / 126.0);
    if (obj->file_no == 0x7e) {
        obj->flags = obj->flags & 0xfffffffd;
        obj->work->timeout = 0;
    }
}

/* VIEWS */
void memcard_enter_get_list_nobar(CardTask *self) {
    self->file_no = 0;
    self->entry_count = 0;
    self->work->timeout = 300;
}

void memcard_update_get_list_nobar(CardTask *state) {
    state->work->result = CARDGetStatus(state->chan, state->file_no,
        &state->work->stat);
    if (state->file_no == 0x7e) {
        state->work->timeout = 0;
    }
}

void memcard_enter_list_end(void *card_slot) {
    CardTask *obj = (CardTask *)card_slot;
    s32 intact_count;
    MemcardFile *spare_buffer;
    MemcardFile *swap_buffer;
    McFile *entry_ptr;
    u8 entry_count;
    u8 file_type;
    CardWork *unmounted_job;
    CardWork *space_job;
    CardWork *corrupt_job;
    CardWork *listed_job;
    CardWork *free_job;
    CardWork *swap_job;

    if (obj->workArea != 0) {
        do {

        } while (CARDUnmount(obj->chan) == -1);
        alloc_free_to_heap(__OSCurrHeap, obj->workArea, (const char *)("memcard.c"), MC_LINE(0x3C8));
        obj->detached = 0;
        obj->workArea = NULL;
        unmounted_job = obj->work;
        unmounted_job->serialLo = 0;
        unmounted_job->serialHi = 0;
    }
    space_job = obj->work;
    if (space_job->flags & 0x80) {
        obj->freeBlocks = ((s32)space_job->freeBytes / 8192);
        obj->freeFiles = obj->work->freeFiles;
    }
    free_job = obj->work;
    if (!(free_job->flags & 0x20)) {
        alloc_free_to_heap(__OSCurrHeap, free_job->buffer, (const char *)("memcard.c"), MC_LINE(0x3D4));
    }
    if (obj->mode == 4) {
        if (memcard_buffers_swapped != 0) {
            swap_job = obj->work;
            swap_buffer = swap_job->buffer;
            swap_job->buffer = swap_job->fileBuffer;
            swap_job->fileBuffer = swap_buffer;
            memcard_buffers_swapped = 0;
        }
        spare_buffer = obj->work->fileBuffer;
        if (spare_buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, spare_buffer, (const char *)("memcard.c"), MC_LINE(0x3DE));
            obj->work->fileBuffer = NULL;
        }
    }
#if VERSION == VERSION_JPN
    if (memcard_has_corrupt_file() != 0) {
        corrupt_job = obj->work;
        corrupt_job->flags = (corrupt_job->flags & 0xFFFFFFFB);
        if (obj->entry_count == 0) {
            obj->message_row = MC_ID(0x61);
        } else {
            obj->message_row = MC_ID(0x62);
        }
    } else {
        listed_job = obj->work;
        listed_job->flags = (listed_job->flags | 4);
        if (obj->entry_count == 0) {
            obj->message_row = 0x39;
        } else {
            obj->message_row = 0x3A;
        }
    }
#else
    intact_count = 0;
    entry_count = obj->entry_count;
    entry_ptr = (McFile *)obj->work->buffer;
    {
        s32 n = entry_count;
        s32 i;
        for (i = 0; i < n; i++) {
            if (entry_ptr->corrupt == 0) {
                intact_count += 1;
            }
            entry_ptr++;
        }
    }
    if (memcard_has_corrupt_file() != 0) {
        corrupt_job = obj->work;
        corrupt_job->flags = (corrupt_job->flags & 0xFFFFFFFB);
        if (intact_count == 0) {
            if (mode_current == MD_SEL) {
                obj->message_row = MC_ID(0x63);
            } else {
                obj->message_row = MC_ID(0x61);
            }
        } else if (mode_current == MD_SEL) {
            obj->message_row = MC_ID(0x64);
        } else {
            obj->message_row = MC_ID(0x62);
        }
    } else {
        listed_job = obj->work;
        listed_job->flags = (listed_job->flags | 4);
        if (intact_count == 0) {
            obj->message_row = 0x3D;
        } else {
            obj->message_row = 0x3E;
        }
    }
    if (obj->message_row == 0x3D) {
        file_type = obj->work->file_type;
        if (file_type == 5) {
            obj->message_row = 0x39;
        } else if (file_type == 2) {
            obj->message_row = 0x3A;
        } else if (file_type == 4) {
            obj->message_row = 0x3B;
        }
    }
#endif
    obj->sub_message_row = 0xE;
    obj->flags = (obj->flags | 4);
}

// memcard_update_list_end: empty in retail (single blr).

void memcard_update_list_end(void) {
}

/* VIEWS */
// Reset completed card work and mark the operation ready for its next state.

void memcard_enter_check_end(CardTask *obj) {
    int result;

    if (obj->workArea != 0) {
        do {
            result = CARDUnmount(obj->chan);
        } while (result == -1);

        alloc_free_to_heap(__OSCurrHeap, obj->workArea, "memcard.c", MC_LINE(0x3c8));
        obj->detached = 0;
        obj->workArea = 0;

        {
            CardWork *card_state = obj->work;

            card_state->serialLo = 0;
            card_state->serialHi = 0;
        }
    }

    if ((obj->work->flags & 0x80) != 0) {
        obj->freeBlocks = obj->work->freeBytes / 8192;
        obj->freeFiles = obj->work->freeFiles;
    }

    if ((obj->work->flags & 0x20) == 0) {
        alloc_free_to_heap(__OSCurrHeap, obj->work->buffer,
                  "memcard.c", MC_LINE(0x3d4));
    }

    if (obj->mode == 4) {
        if (memcard_buffers_swapped != 0) {
            void *previous_buffer;
            CardWork *card_state;

            card_state = obj->work;
            previous_buffer = card_state->buffer;
            card_state->buffer = card_state->fileBuffer;
            card_state->fileBuffer = previous_buffer;
            memcard_buffers_swapped = 0;
        }

        if (obj->work->fileBuffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, obj->work->fileBuffer,
                      "memcard.c", MC_LINE(0x3de));
            obj->work->fileBuffer = 0;
        }
    }

    obj->message_row = MC_RAW(0x3f);
    obj->sub_message_row = 0xe;
    obj->flags |= 4;
    obj->work->flags |= 4;
}

// memcard_update_check_end: empty in retail (single blr).

void memcard_update_check_end(void) {
}

// memcard_enter_delete_name: writes 0x12c to pointed structure, then calls CARDDeleteAsync

void memcard_enter_delete_name(CardTask* obj) {
    obj->work->timeout = 0x12c;
    CARDDeleteAsync(obj->chan, obj->work->fileName, 0);
}

void memcard_update_delete_name(CardTask* obj) {
    s32 value;
    value = CARDGetResultCode(obj->chan);
    (obj->work)->result = value;
    if ((obj->work)->result != -1) {
        obj->work->timeout = 0;
    }
}

void memcard_enter_nodel_exit(CardTask* obj) {
    obj->message_row = MC_RAW(0x40);
    obj->sub_message_row = 0xE;
    obj->flags |= 0x4;
}

// memcard_update_nodel_exit: empty in retail (single blr).

void memcard_update_nodel_exit(void) {
}

// Unmount the card, free its work area and keep the new free space.

void memcard_enter_delete_end(CardTask* obj) {
    if (obj->workArea != 0) {
        do {
            if (CARDUnmount(obj->chan) != -1) {
                alloc_free_to_heap(__OSCurrHeap, obj->workArea, "memcard.c", MC_LINE(0x3C8));
                obj->detached = 0;
                obj->workArea = 0;
                {
                    CardWork* state = obj->work;
                    state->serialLo = 0;
                    state->serialHi = 0;
                }
                break;
            }
        } while (1);
    }

    if ((obj->work->flags & 0x80) != 0) {
        obj->freeBlocks = obj->work->freeBytes / 0x2000;
        obj->freeFiles = obj->work->freeFiles;
    }
    if ((obj->work->flags & 0x20) == 0) {
        alloc_free_to_heap(__OSCurrHeap, obj->work->buffer, "memcard.c", MC_LINE(0x3D4));
    }
    if (obj->mode == 4) {
        if (memcard_buffers_swapped != 0) {
            void* swap_buffer;
            CardWork* state;
            state = obj->work;
            swap_buffer = state->buffer;
            state->buffer = state->fileBuffer;
            state->fileBuffer = swap_buffer;
            memcard_buffers_swapped = 0;
        }
        if (obj->work->fileBuffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, obj->work->fileBuffer, "memcard.c", MC_LINE(0x3DE));
            obj->work->fileBuffer = 0;
        }
    }
    obj->message_row = MC_RAW(0x41);
    obj->sub_message_row = 0xE;
    obj->flags |= 0x4;
}

// memcard_update_delete_end: empty in retail (single blr).

void memcard_update_delete_end(void) {
}

// memcard_enter_get_list_middle: empty in retail (single blr).

void memcard_enter_get_list_middle(void) {
}

void memcard_update_get_list_middle(void *card_slot) {
    CardTask *obj = (CardTask *)card_slot;
    u8 file_no;

    file_no = obj->file_no;
    if (file_no < 0x7FU) {
        obj->work->result = CARDGetStatus(obj->chan, file_no, &obj->work->stat);
    }
    obj->progress = obj->file_no / 126.0f;
    if (obj->file_no == 0x7E) {
        obj->flags = obj->flags & 0xFFFFFFFD;
        obj->work->timeout = 0;
    }
}

// Switch the font encoding and try again.

void memcard_enter_encoding(u8 *chan) {
    memcard_toggle_font_encode(*chan);
}

// memcard_update_encoding: empty in retail (single blr).

void memcard_update_encoding(void) {
}

void memcard_enter_attribute(CardTask *obj) {
    if (obj->work->file_type == 1) {
        CARDSetAttributesAsync(obj->chan, obj->fileInfo.fileNo, 0x1c, 0);
    }
}

// Read the result of the running card operation.

void memcard_update_attribute(CardTask *object) {
    object->work->result = CARDGetResultCode(object->chan);
}

// Copy comment and data into the file image.

void memcard_start_save_mode(MemcardRequest *request, CardTask *object) {
    if ((object->work->flags & 0x20) == 0) {
        if (request->comment != 0) {
            strncpy(object->work->buffer->comment,
                        request->comment, 0x20);
        }
        mem_util_copy(object->work->buffer->data,
                    request->buffer, object->work->dataSize);
    }
    object->submode_request = MEMCARD_SM_MOUNT;
}

/* VIEWS */
void memcard_update_save_mode(CardTask *a)
{
    s32 done;
    s8 timer;
#if VERSION != VERSION_PAL
    char path1[0x40];
    DVDFileInfo info1;
    char path2[0x40];
    DVDFileInfo info2;
    char path3[0x40];
    DVDFileInfo info3;
    char path4[0x40];
    DVDFileInfo info4;
    char path5[0x40];
    DVDFileInfo info5;
#endif

    if (a->submode == MEMCARD_SM_NONE) {
        return;
    }

    switch (a->submode) {
    default:
        OSReport(("submode    : %d\n"), a->submode);
        OSReport(("submode req: %d\n"), a->submode_request);
        OSPanic(("memcard.c"), MC_LINE(2653), ("submode error!!\n"));
        break;

    case MEMCARD_SM_ERROR: {
        a->work->flags &= ~0x200;
        if (a->work->flags & 0x8000) {
            a->submode_request = MEMCARD_SM_NOSAVE_EXIT;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) && (a->work->flags & 0x800)) {
            a->submode_request = MEMCARD_SM_DELETE_FILE;
            a->work->flags &= ~0x800;
            a->work->flags &= ~2;
            a->work->flags |= 0x200;
            a->flags &= ~4;
            a->message_row = -1;
            a->sub_message_row = -1;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            a->submode_request = MEMCARD_SM_NOSAVE_EXIT;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 11) && !(a->work->flags & 2)) {
            if (VERSION_SELECT(1, 1, a->prev_submode == MEMCARD_SM_MOUNT) && a->workArea != 0) {
                while (CARDUnmount(a->chan) == -1) {
                }
                alloc_free_to_heap(__OSCurrHeap, a->workArea, ("memcard.c"), MC_LINE(2681));
                a->detached = 0;
                a->workArea = 0;
                {
                    CardWork *mgr = a->work;
                    mgr->serial = 0;
                }
            }
#if VERSION == VERSION_JPN
            if (a->retry_submode != MEMCARD_SM_NONE) {
                a->submode_request = a->retry_submode;
                a->retry_submode = MEMCARD_SM_NONE;
            } else {
                a->submode_request = a->prev_submode;
            }
#else
            a->submode_request = MEMCARD_SM_MOUNT;
#endif
            a->message_row = -1;
            a->sub_message_row = -1;
            a->flags &= ~4;
            if (a->work->file_type == 1) {
                s16 mode = mode_current;
                if (mode != MD_TITLE && mode != MD_OPTION && mode != MD_SEL) {
                    a->work->flags |= 0x2000;
                    a->work->flags |= 4;
                    memcard_last_slot = 0;
                } else {
                    if (mode != MD_SEL) {
                        a->work->flags &= ~0x4000;
                        a->work->flags &= ~4;
                    } else {
                        a->work->flags |= 0x4000;
                        a->work->flags |= 4;
                    }
                    a->work->flags &= ~0x2000;
                    memcard_last_slot = 0;
                }
            } else {
                CardTask *base = &memcard_slots[0];

                if (a == base) {
                    memcard_last_slot = 0;
                } else if (a == base + 1) {
                    memcard_last_slot = 1;
                }
            }
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 10) && (a->work->flags & 0x400)) {
            a->submode_request = MEMCARD_SM_FORMAT_QUERY;
            a->work->flags &= ~0x400;
            a->work->flags |= 0x200;
            a->flags &= ~4;
            a->flags |= 0x10;
        }
        memcard_pad_pressed = 0;
        break;
    }

    case MEMCARD_SM_NOSAVE_EXIT:
        if (a->work->flags & 0x8000) {
            a->mode = 0xFE;
            break;
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            a->mode = 0xFE;
        }
        break;

    case MEMCARD_SM_MOUNT:
        if (a->probe_result == -127) {
            a->work->result = a->probe_result;
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        }
        switch (a->work->result) {
        case -128:
        case -5:
        case -3:
        case -2:
            a->submode_request = MEMCARD_SM_ERROR;
#if VERSION != VERSION_JPN
            a->retry_submode = MEMCARD_SM_MOUNT;
#endif
            break;
        case -13:
            if (a->work->flags & 0x8000) {
                a->flags |= 4;
                a->mode = 0xFE;
                break;
            }
            if (main_language == LANGUAGE_JAPANESE) {
                a->submode_request = MEMCARD_SM_FORMAT_QUERY;
                break;
            }
            a->work->flags |= 0x400;
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -6:
        case 0:
            a->submode_request = MEMCARD_SM_CHECK;
            break;
        case -1:
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_ENCODING:
        a->submode_request = MEMCARD_SM_MOUNT;
        break;

    case MEMCARD_SM_CHECK:
        switch (a->work->result) {
        case -128:
        case -5:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -6:
            if (a->work->flags & 0x8000) {
                a->flags |= 4;
                a->mode = 0xFE;
                break;
            }
            a->submode_request = MEMCARD_SM_FORMAT_QUERY;
            break;
        case -13:
            if (a->work->flags & 0x8000) {
                a->flags |= 4;
                a->mode = 0xFE;
                break;
            }
            if (main_language == LANGUAGE_JAPANESE) {
                a->submode_request = MEMCARD_SM_FORMAT_QUERY;
                break;
            }
            a->work->flags |= 0x400;
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            a->submode_request = MEMCARD_SM_GET_SERIAL;
            break;
        case -1:
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_FORMAT_QUERY:
        if (a->work->result == 0) {
            break;
        }
        if (!(a->flags & 1)) {
            a->delay_timer = 12;
            a->flags |= 1;
            done = 0;
        } else {
            timer = a->delay_timer;
            if (timer > 0) {
                a->delay_timer = timer - 1;
                done = 0;
            } else {
                done = 1;
            }
        }
        if (done == 0) {
            break;
        }
        if (a->work->result == 2 || a->work->selection == 1) {
            a->work->result = -126;
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        }
        a->submode_request = MEMCARD_SM_FORMAT;
        a->work->flags |= 0x200;
        break;

    case MEMCARD_SM_FORMAT:
        switch (a->work->result) {
        case -128:
        case -5:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->submode_request = MEMCARD_SM_GET_SERIAL;
            a->work->flags &= ~0x200;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_GET_SERIAL: {
        CardWork *m = a->work;
        switch (m->result) {
        case -128:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            if (m->file_type == 1) {
                MemcardSerialBuf *buf;
                if (a->work->flags & 0x10000) {
                    buf = (MemcardSerialBuf *)m->buffer;
                    buf->serial_0 = m->serial;
                    m = (*(CardWork * *)&a->work);
                    buf->serial_16 = m->serial >> 16;
                    m = (*(CardWork * *)&a->work);
                    buf->serial_32 = m->serial >> 32;
                    m = a->work;
                    buf->serial_48 = m->serial >> 48;
                    memcard_game_data.card_serial_0 = buf->serial_0;
                    memcard_game_data.card_serial_16 = buf->serial_16;
                    memcard_game_data.card_serial_32 = buf->serial_32;
                    memcard_game_data.card_serial_48 = buf->serial_48;
                    a->has_game_card_serial = 1;
                    a->game_card_serial = a->work->serial;
                    memcard_game_slot = a->chan;
                }
                if (a->has_game_card_serial != 0) {
                    CardWork *m = a->work;
                    if (a->game_card_serial == m->serial) {
                        a->submode_request = MEMCARD_SM_DELETE_TMP;
                    } else {
                        m->result = -119;
                        a->submode_request = MEMCARD_SM_ERROR;
                    }
                } else {
                    a->work->result = -119;
                    a->submode_request = MEMCARD_SM_ERROR;
                }
            } else {
                a->submode_request = MEMCARD_SM_DELETE_TMP;
            }
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_DELETE_TMP:
        switch (a->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            a->work->flags |= 2;
#endif
        case -128:
        case -10:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -4:
        case 0:
            a->submode_request = MEMCARD_SM_CHECK_FREE;
            break;
        case -1:
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_CHECK_FREE:
        switch (a->work->result) {
        case -128:
        case -6:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            if (a->work->flags & 0x1000) {
                char *swap_name;
                char *oldName;
                char *newName;
                newName = a->work->newName;
                oldName = a->work->fileName;
                swap_name = alloc_from_heap(__OSCurrHeap, 0x20, (void *)"memcard.c", MC_LINE(499));
                strncpy(swap_name, oldName, 0x20);
                strncpy(oldName, newName, 0x20);
                strncpy(newName, swap_name, 0x20);
                alloc_free_to_heap(__OSCurrHeap, swap_name, ("memcard.c"), MC_LINE(503));
            }
            a->submode_request = MEMCARD_SM_CHECK_EXIST;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_CHECK_EXIST:
        switch (a->work->result) {
        case -128:
        case -10:
        case -6:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case -4:
            if (a->work->freeFiles == 0) {
                a->work->result = -8;
                a->submode_request = MEMCARD_SM_ERROR;
                break;
            }
            if (a->work->freeBytes < a->work->size) {
                a->work->result = -9;
                a->submode_request = MEMCARD_SM_ERROR;
                break;
            }
            a->submode_request = MEMCARD_SM_CREATE_TMP;
            {
#if VERSION == VERSION_PAL
                memcard_build_file_header(a);
#else
                const MemcardFileType *kind = a->work->kind;
                a->work->buffer->type = a->work->file_type;
                a->work->buffer->version = kind->version;
                strncpy(a->work->buffer->title, (void *)((memcard_str_fzero_gx)), 0x20);
                strcpy((void *)path1, (void *)memcard_str_path_memcard_dir);
                if (main_language != LANGUAGE_JAPANESE && strcmp(kind->file, (memcard_str_sys_bin)) == 0) {
                    strcat((void *)path1, (void *)((memcard_str_sys_e_bin)));
                } else {
                    strcat((void *)path1, (void *)kind->file);
                }
                if (!DVDOpen(path1, &info1)) {
                    OSPanic(("memcard.c"), MC_LINE(1290), (memcard_str_dvd_cannot_open));
                }
                if (a->work->flags & 0x20) {
                    if (disc_read_sync(&info1, a->work->buffer->icon, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1295), (memcard_str_dvd_cannot_read));
                    }
                } else {
                    if (disc_read_sync(&info1, a->work->buffer->banner, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1299), (memcard_str_dvd_cannot_read));
                    }
                }
                DVDClose(&info1);
#endif
                a->work->flags |= 0x200;
            }
            break;
        case 0:
            if ((a->work->flags & 4) || (a->work->flags & 0x4000)) {
                if (a->work->freeBytes < a->work->size || a->work->freeFiles == 0) {
                    a->submode_request = MEMCARD_SM_DELETE_FILE;
                    break;
                }
                a->submode_request = MEMCARD_SM_CREATE_TMP;
                {
#if VERSION == VERSION_PAL
                    memcard_build_file_header(a);
#else
                    const MemcardFileType *kind = a->work->kind;
                    a->work->buffer->type = a->work->file_type;
                    a->work->buffer->version = kind->version;
                    strncpy(a->work->buffer->title, (void *)((memcard_str_fzero_gx)), 0x20);
                    strcpy((void *)path2, (void *)memcard_str_path_memcard_dir);
                    if (main_language != LANGUAGE_JAPANESE && strcmp(kind->file, (memcard_str_sys_bin)) == 0) {
                        strcat((void *)path2, (void *)((memcard_str_sys_e_bin)));
                    } else {
                        strcat((void *)path2, (void *)kind->file);
                    }
                    if (!DVDOpen(path2, &info2)) {
                        OSPanic(("memcard.c"), MC_LINE(1290), (memcard_str_dvd_cannot_open));
                    }
                    if (a->work->flags & 0x20) {
                        if (disc_read_sync(&info2, a->work->buffer->icon, 0x800, 0x1800) == 0) {
                            OSPanic(("memcard.c"), MC_LINE(1295), (memcard_str_dvd_cannot_read));
                        }
                    } else {
                        if (disc_read_sync(&info2, a->work->buffer->banner, 0x2000, 0) == 0) {
                            OSPanic(("memcard.c"), MC_LINE(1299), (memcard_str_dvd_cannot_read));
                        }
                    }
                    DVDClose(&info2);
#endif
                    a->work->flags |= 0x200;
                }
                break;
            }
            a->submode_request = MEMCARD_SM_OVERWRITE_QUERY;
            break;
        case -5:
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_OVERWRITE_QUERY:
        if (a->work->result == 0) {
            break;
        }
        if (!(a->flags & 1)) {
            a->delay_timer = 12;
            a->flags |= 1;
            done = 0;
        } else {
            timer = a->delay_timer;
            if (timer > 0) {
                a->delay_timer = timer - 1;
                done = 0;
            } else {
                done = 1;
            }
        }
        if (done == 0) {
            break;
        }
        if (a->work->result == 2 || a->work->selection == 1) {
            a->work->result = -125;
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        }
        if (a->work->freeBytes < a->work->size || a->work->freeFiles == 0) {
            a->submode_request = MEMCARD_SM_DELETE_FILE;
            break;
        }
        if (a->work->flags & 0x1000) {
            a->submode_request = MEMCARD_SM_CREATE_TMP;
            {
#if VERSION == VERSION_PAL
                memcard_build_file_header(a);
#else
                const MemcardFileType *kind = a->work->kind;
                a->work->buffer->type = a->work->file_type;
                a->work->buffer->version = kind->version;
                strncpy(a->work->buffer->title, (void *)((memcard_str_fzero_gx)), 0x20);
                strcpy((void *)path3, (void *)memcard_str_path_memcard_dir);
                if (main_language != LANGUAGE_JAPANESE && strcmp(kind->file, (memcard_str_sys_bin)) == 0) {
                    strcat((void *)path3, (void *)((memcard_str_sys_e_bin)));
                } else {
                    strcat((void *)path3, (void *)kind->file);
                }
                if (!DVDOpen(path3, &info3)) {
                    OSPanic(("memcard.c"), MC_LINE(1290), (memcard_str_dvd_cannot_open));
                }
                if (a->work->flags & 0x20) {
                    if (disc_read_sync(&info3, a->work->buffer->icon, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1295), (memcard_str_dvd_cannot_read));
                    }
                } else {
                    if (disc_read_sync(&info3, a->work->buffer->banner, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1299), (memcard_str_dvd_cannot_read));
                    }
                }
                DVDClose(&info3);
#endif
                a->work->flags |= 0x200;
            }
        } else {
            a->submode_request = MEMCARD_SM_CREATE_TMP;
            {
#if VERSION == VERSION_PAL
                memcard_build_file_header(a);
#else
                const MemcardFileType *kind = a->work->kind;
                a->work->buffer->type = a->work->file_type;
                a->work->buffer->version = kind->version;
                strncpy(a->work->buffer->title, (void *)((memcard_str_fzero_gx)), 0x20);
                strcpy((void *)path4, (void *)memcard_str_path_memcard_dir);
                if (main_language != LANGUAGE_JAPANESE && strcmp(kind->file, (memcard_str_sys_bin)) == 0) {
                    strcat((void *)path4, (void *)((memcard_str_sys_e_bin)));
                } else {
                    strcat((void *)path4, (void *)kind->file);
                }
                if (!DVDOpen(path4, &info4)) {
                    OSPanic(("memcard.c"), MC_LINE(1290), (memcard_str_dvd_cannot_open));
                }
                if (a->work->flags & 0x20) {
                    if (disc_read_sync(&info4, a->work->buffer->icon, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1295), (memcard_str_dvd_cannot_read));
                    }
                } else {
                    if (disc_read_sync(&info4, a->work->buffer->banner, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1299), (memcard_str_dvd_cannot_read));
                    }
                }
                DVDClose(&info4);
#endif
                a->work->flags |= 0x200;
            }
        }
        break;

    case MEMCARD_SM_DELETE_FILE:
        switch (a->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            a->work->flags |= 2;
#endif
        case -128:
        case -10:
        case -4:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->submode_request = MEMCARD_SM_CREATE_TMP;
            {
#if VERSION == VERSION_PAL
                memcard_build_file_header(a);
#else
                const MemcardFileType *kind = a->work->kind;
                a->work->buffer->type = a->work->file_type;
                a->work->buffer->version = kind->version;
                strncpy(a->work->buffer->title, (void *)((memcard_str_fzero_gx)), 0x20);
                strcpy((void *)path5, (void *)memcard_str_path_memcard_dir);
                if (main_language != LANGUAGE_JAPANESE && strcmp(kind->file, (memcard_str_sys_bin)) == 0) {
                    strcat((void *)path5, (void *)((memcard_str_sys_e_bin)));
                } else {
                    strcat((void *)path5, (void *)kind->file);
                }
                if (!DVDOpen(path5, &info5)) {
                    OSPanic(("memcard.c"), MC_LINE(1290), (memcard_str_dvd_cannot_open));
                }
                if (a->work->flags & 0x20) {
                    if (disc_read_sync(&info5, a->work->buffer->icon, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1295), (memcard_str_dvd_cannot_read));
                    }
                } else {
                    if (disc_read_sync(&info5, a->work->buffer->banner, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), MC_LINE(1299), (memcard_str_dvd_cannot_read));
                    }
                }
                DVDClose(&info5);
#endif
                a->work->flags |= 0x200;
            }
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_CREATE_TMP:
        switch (a->work->result) {
        case -128:
        case -12:
        case -9:
        case -8:
        case -7:
        case -5:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->submode_request = MEMCARD_SM_ATTRIBUTE;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_ATTRIBUTE:
        switch (a->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            a->work->flags |= 2;
#endif
        case -128:
        case -12:
        case -9:
        case -8:
        case -7:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->submode_request = MEMCARD_SM_GET_STAT;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_GET_STAT:
        switch (a->work->result) {
        case -128:
        case -10:
        case -4:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->work->stat.commentAddr = (u32)((uintptr_t)a->work->buffer->title - (uintptr_t)a->work->buffer);
            a->work->stat.bannerFormat = (a->work->stat.bannerFormat & ~3) | 2;
            a->work->stat.iconAddr = (u32)((uintptr_t)a->work->buffer->banner - (uintptr_t)a->work->buffer);
            a->work->stat.iconFormat = (a->work->stat.iconFormat & ~3) | 2;
            a->work->stat.iconSpeed = (a->work->stat.iconSpeed & ~3) | 3;
            a->work->stat.iconSpeed &= ~0xC;
            a->work->stat.bannerFormat &= ~4;
            a->work->buffer->checksum = (u16)memcard_calc_crc16(&a->work->buffer->type, a->work->size - 2);
            a->submode_request = MEMCARD_SM_SAVE_TMP;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_SAVE_TMP:
        switch (a->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            a->work->flags |= 2;
#endif
        case -128:
        case -14:
        case -11:
        case -10:
        case -4:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->submode_request = MEMCARD_SM_SET_STAT;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_SET_STAT:
        switch (a->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            a->work->flags |= 2;
#endif
        case -128:
        case -10:
        case -4:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            if (a->work->flags & 0x1000) {
                char *swap_name;
                char *oldName;
                char *newName;
                a->submode_request = MEMCARD_SM_DELETE_OLD;
                newName = a->work->newName;
                oldName = a->work->fileName;
                swap_name = alloc_from_heap(__OSCurrHeap, 0x20, (void *)"memcard.c", MC_LINE(499));
                strncpy(swap_name, oldName, 0x20);
                strncpy(oldName, newName, 0x20);
                strncpy(newName, swap_name, 0x20);
                alloc_free_to_heap(__OSCurrHeap, swap_name, ("memcard.c"), MC_LINE(503));
            } else {
                a->submode_request = MEMCARD_SM_DELETE_OLD;
            }
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_DELETE_OLD:
        switch (a->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            a->work->flags |= 2;
#endif
        case -128:
        case -10:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case -4:
        case 0:
            if (a->work->flags & 0x1000) {
                char *swap_name;
                char *oldName;
                char *newName;
                newName = a->work->newName;
                oldName = a->work->fileName;
                swap_name = alloc_from_heap(__OSCurrHeap, 0x20, (void *)"memcard.c", MC_LINE(499));
                strncpy(swap_name, oldName, 0x20);
                strncpy(oldName, newName, 0x20);
                strncpy(newName, swap_name, 0x20);
                alloc_free_to_heap(__OSCurrHeap, swap_name, ("memcard.c"), MC_LINE(503));
                a->submode_request = MEMCARD_SM_RENAME;
                a->work->flags &= ~0x200;
            } else {
                a->submode_request = MEMCARD_SM_RENAME;
            }
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_RENAME:
        switch (a->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            a->work->flags |= 2;
#endif
        case -128:
        case -12:
        case -10:
        case -7:
        case -4:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->submode_request = MEMCARD_SM_CHECK_FREE_LAST;
            a->work->flags &= ~0x200;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_CHECK_FREE_LAST:
        switch (a->work->result) {
        case -128:
        case -6:
        case -3:
            a->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            a->submode_request = MEMCARD_SM_SAVE_END;
            break;
        default:
            a->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_SAVE_END:
        if (a->work->flags & 4) {
            if (!(a->work->flags & 8)) {
                a->delay_timer = 45;
                a->work->flags |= 8;
                done = 0;
            } else {
                timer = a->delay_timer;
                if (timer > 0) {
                    a->delay_timer = timer - 1;
                    done = 0;
                } else {
                    done = 1;
                }
            }
            if (done == 0) {
                break;
            }
            memcard_last_result = a->work->result;
            alloc_free_to_heap(__OSCurrHeap, (*(CardWork * *)&a->work), ("memcard.c"), MC_LINE(1004));
            a->work = 0;
            a->mode = 0xFF;
            a->submode_request = MEMCARD_SM_NONE;
            a->submode = MEMCARD_SM_NONE;
            a->prev_submode = MEMCARD_SM_NONE;
            a->retry_submode = MEMCARD_SM_NONE;
            a->detached = 0;
            a->message_row = -1;
            a->sub_message_row = -1;
            a->startBytes = 0;
            a->prev_progress = (0.0f);
            a->progress = (0.0f);
            a->flags &= ~4;
            memcard_saving_file_name[0] = 0;
            memcard_succeeded = 1;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            memcard_last_result = a->work->result;
            alloc_free_to_heap(__OSCurrHeap, (*(CardWork * *)&a->work), ("memcard.c"), MC_LINE(1004));
            a->work = 0;
            a->mode = 0xFF;
            a->submode_request = MEMCARD_SM_NONE;
            a->submode = MEMCARD_SM_NONE;
            a->prev_submode = MEMCARD_SM_NONE;
            a->retry_submode = MEMCARD_SM_NONE;
            a->detached = 0;
            a->message_row = -1;
            a->sub_message_row = -1;
            a->startBytes = 0;
            a->prev_progress = (0.0f);
            a->progress = (0.0f);
            a->flags &= ~4;
            memcard_saving_file_name[0] = 0;
            memcard_succeeded = 1;
        }
        break;

    }

    if (a->work != 0) {
        memcard_last_result = a->work->result;
    }
}

/* VIEWS */
/* memcard_sector_copy is defined with an initialiser here, between the two functions that use it. MWCC puts an
   initialised definition in .bss at the place it stands in the file, which is what lays 7730C out before 77310
   in retail although memcard_start_save_sector_mode stores 77310 first. (An earlier version of this file had an out-of-line helper
   that did the restore copy only to be the first user of the word; the retail code of that copy is open code in
   memcard_update_save_sector_mode, as in F-Zero AX.) */
uintptr_t memcard_sector_copy = 0;

// Copy the data into the file image and begin with the read phase.

void memcard_start_save_sector_mode(MemcardRequest *request, CardTask *operation) {
    if ((operation->work->flags & 0x20) == 0) {
        if (request->comment != 0) {
            strncpy(operation->work->buffer->comment,
                        request->comment, 0x20);
        }
        mem_util_copy(operation->work->buffer->data,
                    request->buffer, operation->work->transfer_size);
    }
    operation->submode_request = MEMCARD_SM_MOUNT;
    memcard_sector_reading = 1;
    memcard_sector_copy = 0;
}

/* VIEWS */
void memcard_update_save_sector_mode(CardTask *card_slot) {
    s32 done;
    s32 res;

    if (card_slot->submode != MEMCARD_SM_NONE) {
        if (memcard_sector_reading != 0) {
            switch (card_slot->submode) {
            default:
                OSReport("submode    : %d\n", card_slot->submode);
                OSReport("submode req: %d\n", card_slot->submode_request);
                OSPanic("memcard.c", MC_LINE(3575), "submode error!!\n");
                break;

            case MEMCARD_SM_ERROR:
                card_slot->work->flags &= ~0x200;
                if (card_slot->work->flags & 0x8000) {
                    card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
                } else {
                    if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) && (card_slot->work->flags & 0x800)) {
                        card_slot->submode_request = MEMCARD_SM_DELETE_FILE;
                        card_slot->work->flags &= ~0x800;
                        card_slot->work->flags &= ~0x2;
                        card_slot->work->flags |= 0x200;
                        card_slot->flags &= ~0x4;
                        card_slot->message_row = -1;
                        card_slot->sub_message_row = -1;
                    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                        if (PAD_BIT(pad_buttons[0].pressed.buttons, 8))
                            card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
                        else
                            card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT_NOMSG;
                    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 11) && (card_slot->work->flags & 2) == 0) {
                        if (card_slot->prev_submode == MEMCARD_SM_MOUNT && card_slot->workArea != 0) {
                            do {
                                res = CARDUnmount(card_slot->chan);
                            } while (res == -1);
                            alloc_free_to_heap(__OSCurrHeap, (card_slot->workArea), "memcard.c", MC_LINE(3613));
                            card_slot->detached = 0;
                            card_slot->workArea = 0;
                            {
                                CardWork *work = card_slot->work;
                                work->serialLo = 0;
                                work->serialHi = 0;
                            }
                        }
                        if (card_slot->retry_submode != MEMCARD_SM_NONE) {
                            card_slot->submode_request = card_slot->retry_submode;
                            card_slot->retry_submode = MEMCARD_SM_NONE;
                        } else {
                            card_slot->submode_request = card_slot->prev_submode;
                        }
                        card_slot->message_row = -1;
                        card_slot->sub_message_row = -1;
                        card_slot->flags &= ~0x4;
                    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 10) && (card_slot->work->flags & 0x400)) {
                        card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                        card_slot->work->flags &= ~0x400;
                        card_slot->work->flags |= 0x200;
                        card_slot->flags &= ~0x4;
                        card_slot->flags |= 0x10;
                    }
                }
                memcard_pad_pressed = 0;
                break;

            case MEMCARD_SM_NOLOAD_EXIT:
                if (card_slot->work->flags & 0x8000)
                    card_slot->mode = 0xFE;
                else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8))
                    card_slot->mode = 0xFE;
                break;

            case MEMCARD_SM_NOLOAD_EXIT_NOMSG:
                card_slot->mode = 0xFE;
                break;

            case MEMCARD_SM_MOUNT: {
                s8 probe_result = card_slot->probe_result;
                if (probe_result == -127) {
                    card_slot->work->result = probe_result;
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                } else {
                    CardWork *work = card_slot->work;
                    switch (work->result) {
                    case -5:
#if VERSION != VERSION_JPN
                        work->flags |= 2;
#endif
                    case -128:
                    case -3:
                    case -2:
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                        break;
                    case -13:
                        if (work->flags & 0x8000) {
                            card_slot->flags |= 4;
                            card_slot->mode = 0xFE;
                        } else if (main_language == LANGUAGE_JAPANESE) {
                            card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                        } else {
                            work->flags |= 0x400;
                            card_slot->submode_request = MEMCARD_SM_ERROR;
                        }
                        break;
                    case -6:
                    case 0:
                        card_slot->submode_request = MEMCARD_SM_CHECK;
                        break;
                    case -1:
                        break;
                    default:
                        card_slot->submode_request = MEMCARD_SM_HALT;
                        break;
                    }
                }
                break;
            }

            case MEMCARD_SM_ENCODING:
                card_slot->submode_request = MEMCARD_SM_MOUNT;
                break;

            case MEMCARD_SM_CHECK: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -6:
                    if (work->flags & 0x8000) {
                        card_slot->flags |= 4;
                        card_slot->mode = 0xFE;
                    } else {
                        card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                    }
                    break;
                case -13:
                    if (work->flags & 0x8000) {
                        card_slot->flags |= 4;
                        card_slot->mode = 0xFE;
                    } else if (main_language == LANGUAGE_JAPANESE) {
                        card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                    } else {
                        work->flags |= 0x400;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    }
                    break;
                case -1:
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_GET_SERIAL;
                    break;
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_FORMAT_QUERY:
                if (card_slot->work->result == 0)
                    break;
                if ((card_slot->flags & 1) == 0) {
                    card_slot->delay_timer = 12;
                    card_slot->flags |= 1;
                    done = 0;
                } else if (card_slot->delay_timer > 0) {
                    card_slot->delay_timer -= 1;
                    done = 0;
                } else {
                    done = 1;
                }
                if (done == 0)
                    break;
                {
                    CardWork *work = card_slot->work;
                    if (work->result == 2 || work->selection == 1) {
                        work->result = -126;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    } else {
                        card_slot->submode_request = MEMCARD_SM_FORMAT;
                        card_slot->work->flags |= 0x200;
                    }
                }
                break;

            case MEMCARD_SM_FORMAT: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_FORMAT_END;
                    card_slot->work->flags &= ~0x200;
                    break;
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_FORMAT_END:
                if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                    card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
                    card_slot->work->result = -0x79;
                }
                break;

            case MEMCARD_SM_GET_SERIAL: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_CHECK_EXIST;
                    break;
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_CHECK_EXIST: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -10:
                case -6:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -4:
                    card_slot->submode_request = MEMCARD_SM_RENAME;
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_GET_STAT;
                    break;
                case -5:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                case -1:
                    break;
                }
                break;
            }

            case MEMCARD_SM_RENAME: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -12:
                case -10:
                case -7:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -4:
                    if (work->flags & 0x100)
                        card_slot->submode_request = MEMCARD_SM_NOFILE_CHECKFREE;
                    else
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_CHECK_EXIST;
                    break;
                case -6:
                case -11:
                case -9:
                case -8:
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                case -1:
                    break;
                }
                break;
            }

            case MEMCARD_SM_NOFILE_CHECKFREE: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -6:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case 0:
                    if (work->freeFiles == 0) {
                        work->result = -8;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    } else if (work->freeBytes < work->size) {
                        work->result = -9;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    } else {
                        work->result = -4;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    }
                    break;
                case -1:
                    break;
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_GET_STAT: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -10:
                case -4:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0:
                    if (memcard_sector_copy == 0) {
                        uintptr_t p = (uintptr_t)alloc_from_heap(__OSCurrHeap, work->transfer_size, "memcard.c", MC_LINE(4000));
                        memcard_sector_copy = p;
                        mem_util_copy((void *)p, card_slot->work->buffer->data, card_slot->work->transfer_size);
                    }
                    if (card_slot->work->stat.length < card_slot->work->size) {
                        memcard_last_result = card_slot->work->result;
                        card_slot->detached = 0;
                        card_slot->message_row = -1;
                        card_slot->sub_message_row = -1;
                        card_slot->startBytes = 0;
                        card_slot->prev_progress = 0.0f;
                        card_slot->progress = 0.0f;
                        memcard_succeeded = 1;
                        card_slot->submode_request = MEMCARD_SM_DELETE_TMP;
                        memcard_sector_reading = 0;
                    } else {
                        card_slot->submode_request = MEMCARD_SM_LOAD_FILE;
                    }
                    break;
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_LOAD_FILE: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -14:
                case -11:
                case -10:
                case -4:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0: {
                    u16 sum = (u32)memcard_calc_crc16(&work->buffer->type, work->size - 2);
                    CardWork *slot_work = card_slot->work;
                    if (slot_work->buffer->checksum != sum) {
                        slot_work->result = -0x7C;
                        card_slot->work->flags |= 2;
                        card_slot->work->flags |= 0x800;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    } else if (slot_work->buffer->version != slot_work->kind->version) {
                        memcard_last_result = slot_work->result;
                        card_slot->detached = 0;
                        card_slot->message_row = -1;
                        card_slot->sub_message_row = -1;
                        card_slot->startBytes = 0;
                        card_slot->prev_progress = 0.0f;
                        card_slot->progress = 0.0f;
                        memcard_succeeded = 1;
                        card_slot->submode_request = MEMCARD_SM_DELETE_TMP;
                        memcard_sector_reading = 0;
                    } else {
                        if ((slot_work->flags & 0x20) == 0) {
                            if (memcard_sector_copy != 0) {
                                mem_util_copy((u8 *)slot_work->buffer + slot_work->transfer_offset, (void *)memcard_sector_copy, slot_work->transfer_size);
                            }
                        }
                        card_slot->submode_request = MEMCARD_SM_DELETE_TMP;
                    }
                    break;
                }
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                if (card_slot->work->result != -1 && memcard_sector_copy != 0) {
                    alloc_free_to_heap(__OSCurrHeap, ((void *)memcard_sector_copy), "memcard.c", MC_LINE(4095));
                    memcard_sector_copy = 0;
                }
                break;
            }

            case MEMCARD_SM_DELETE_TMP: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -10:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -4:
                case 0:
                    card_slot->submode_request = MEMCARD_SM_CHECK_FREE;
                    break;
                case -1:
                    break;
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_DELETE_FILE: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -10:
                case -4:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0:
                    work->result = -4;
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_CHECK_FREE: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -6:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0:
                    memcard_last_result = work->result;
                    card_slot->detached = 0;
                    card_slot->message_row = -1;
                    card_slot->sub_message_row = -1;
                    card_slot->startBytes = 0;
                    card_slot->prev_progress = 0.0f;
                    card_slot->progress = 0.0f;
                    memcard_succeeded = 1;
                    card_slot->submode_request = MEMCARD_SM_DELETE_TMP;
                    memcard_sector_reading = 0;
                    break;
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }
            }
        } else {
            switch (card_slot->submode) {
            default:
                OSReport("submode    : %d\n", card_slot->submode);
                OSReport("submode req: %d\n", card_slot->submode_request);
                OSPanic("memcard.c", MC_LINE(4203), "submode error!!\n");
                break;

            case MEMCARD_SM_ERROR:
                card_slot->work->flags &= ~0x200;
                if (card_slot->work->flags & 0x8000) {
                    card_slot->submode_request = MEMCARD_SM_NOSAVE_EXIT;
                } else {
                    if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                        card_slot->submode_request = MEMCARD_SM_NOSAVE_EXIT;
                    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 11) && (card_slot->work->flags & 2) == 0) {
                        if (card_slot->prev_submode == MEMCARD_SM_MOUNT && card_slot->workArea != 0) {
                            do {
                                res = CARDUnmount(card_slot->chan);
                            } while (res == -1);
                            alloc_free_to_heap(__OSCurrHeap, (card_slot->workArea), "memcard.c", MC_LINE(4221));
                            card_slot->detached = 0;
                            card_slot->workArea = 0;
                            {
                                CardWork *work = card_slot->work;
                                work->serialLo = 0;
                                work->serialHi = 0;
                            }
                        }
                        if (card_slot->retry_submode != MEMCARD_SM_NONE) {
                            card_slot->submode_request = card_slot->retry_submode;
                            card_slot->retry_submode = MEMCARD_SM_NONE;
                        } else {
                            card_slot->submode_request = card_slot->prev_submode;
                        }
                        card_slot->message_row = -1;
                        card_slot->sub_message_row = -1;
                        card_slot->flags &= ~0x4;
                    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 10) && (card_slot->work->flags & 0x400)) {
                        card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                        card_slot->work->flags &= ~0x400;
                        card_slot->work->flags |= 0x200;
                        card_slot->flags &= ~0x4;
                        card_slot->flags |= 0x10;
                    }
                }
                memcard_pad_pressed = 0;
                break;

            case MEMCARD_SM_NOSAVE_EXIT:
                if (card_slot->work->flags & 0x8000)
                    card_slot->mode = 0xFE;
                else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8))
                    card_slot->mode = 0xFE;
                break;

            case MEMCARD_SM_DELETE_TMP: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -10:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -4:
                case 0:
                    card_slot->submode_request = MEMCARD_SM_CHECK_FREE;
                    break;
                case -1:
                    break;
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_CHECK_FREE: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -6:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0: {
#if VERSION != VERSION_PAL
                    const MemcardFileType *kind;
                    DVDFileInfo fileInfo;
                    MemcardPathBuf path;
#endif

                    if ((work->flags & 4) || (work->flags & 0x4000)) {
                        card_slot->submode_request = MEMCARD_SM_GET_STAT;
#if VERSION == VERSION_PAL
                        memcard_build_file_header(card_slot);
#else
                        kind = card_slot->work->kind;
                        card_slot->work->buffer->type = card_slot->work->file_type;
                        card_slot->work->buffer->version = kind->version;
                        strncpy(card_slot->work->buffer->title, (void *)(memcard_str_fzero_gx), 0x20);
                        strcpy((void *)((char *)path.w), (void *)(memcard_str_path_memcard_dir));
                        if (main_language != LANGUAGE_JAPANESE && strcmp((void *)((const char *)kind->file), (void *)(memcard_str_sys_bin)) == 0) {
                            strcat((void *)((char *)path.w), (void *)(memcard_str_sys_e_bin));
                        } else {
                            strcat((void *)((char *)path.w), (void *)((const char *)kind->file));
                        }
                        if (!((s32)DVDOpen((char *)path.w, &fileInfo))) {
                            OSPanic("memcard.c", MC_LINE(1290), memcard_str_dvd_cannot_open);
                        }
                        if (card_slot->work->flags & 0x20) {
                            if (!disc_read_sync(&fileInfo, card_slot->work->buffer->icon, 0x800, 0x1800)) {
                                OSPanic("memcard.c", MC_LINE(1295), memcard_str_dvd_cannot_read);
                            }
                        } else {
                            if (!disc_read_sync(&fileInfo, card_slot->work->buffer->banner, 0x2000, 0)) {
                                OSPanic("memcard.c", MC_LINE(1299), memcard_str_dvd_cannot_read);
                            }
                        }
                        DVDClose(&fileInfo);
#endif
                        card_slot->work->flags |= 0x200;
                    } else {
                        card_slot->submode_request = MEMCARD_SM_OVERWRITE_QUERY;
                    }
                    break;
                }
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_OVERWRITE_QUERY:
                if (card_slot->work->result == 0)
                    break;
                if ((card_slot->flags & 1) == 0) {
                    card_slot->delay_timer = 12;
                    card_slot->flags |= 1;
                    done = 0;
                } else if (card_slot->delay_timer > 0) {
                    card_slot->delay_timer -= 1;
                    done = 0;
                } else {
                    done = 1;
                }
                if (done == 0)
                    break;
                {
                    CardWork *work = card_slot->work;
                    if (work->result == 2 || work->selection == 1) {
                        work->result = -125;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                    } else {
                        card_slot->submode_request = MEMCARD_SM_GET_STAT;
                    }
                }
                break;

            case MEMCARD_SM_GET_STAT: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -10:
                case -4:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0: {
                    u8 *p = (u8 *)card_slot->work->buffer;
                    card_slot->work->stat.commentAddr = (u32)((uintptr_t)(p + 4) - (uintptr_t)p);
                }
                    card_slot->work->stat.bannerFormat = (card_slot->work->stat.bannerFormat & ~3) | 2;
                    card_slot->work->stat.iconAddr = (u32)((uintptr_t)card_slot->work->buffer->banner - (uintptr_t)card_slot->work->buffer);
                    card_slot->work->stat.iconFormat = (card_slot->work->stat.iconFormat & ~3) | 2;
                    card_slot->work->stat.iconSpeed = (card_slot->work->stat.iconSpeed & ~3) | 3;
                    card_slot->work->stat.iconSpeed &= ~0xC;
                    card_slot->work->stat.bannerFormat &= ~0x4;
                    card_slot->work->buffer->checksum = memcard_calc_crc16(&card_slot->work->buffer->type, card_slot->work->size - 2);
                    card_slot->submode_request = MEMCARD_SM_SAVE_SECTOR_TMP;
                    break;
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_SAVE_SECTOR_TMP: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -14:
                case -11:
                case -10:
                case -4:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_SAVE_HEADER_TMP;
                    break;
                case -9:
                case -8:
                case -7:
                case -6:
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                case -1:
                    break;
                }
                break;
            }

            case MEMCARD_SM_SAVE_HEADER_TMP: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -14:
                case -11:
                case -10:
                case -4:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_SET_STAT;
                    break;
                case -9:
                case -8:
                case -7:
                case -6:
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                case -1:
                    break;
                }
                break;
            }

            case MEMCARD_SM_SET_STAT: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -5:
#if VERSION != VERSION_JPN
                    work->flags |= 2;
#endif
                case -128:
                case -10:
                case -4:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_CHECK_FREE_LAST;
                    card_slot->work->flags &= ~0x200;
                    break;
                case -2:
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_CHECK_FREE_LAST: {
                CardWork *work = card_slot->work;
                switch (work->result) {
                case -128:
                case -6:
                case -3:
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -1:
                    break;
                case 0:
                    card_slot->submode_request = MEMCARD_SM_SAVE_END;
                    break;
                default:
                    card_slot->submode_request = MEMCARD_SM_HALT;
                    break;
                }
                break;
            }

            case MEMCARD_SM_SAVE_END:
                if (card_slot->work->flags & 4) {
                    if ((card_slot->work->flags & 8) == 0) {
                        card_slot->delay_timer = 0x2D;
                        card_slot->work->flags |= 8;
                        done = 0;
                    } else if (card_slot->delay_timer > 0) {
                        card_slot->delay_timer -= 1;
                        done = 0;
                    } else {
                        done = 1;
                    }
                    if (done == 0)
                        break;
                    memcard_last_result = card_slot->work->result;
                    alloc_free_to_heap(__OSCurrHeap, card_slot->work, "memcard.c", MC_LINE(1004));
                    card_slot->work = 0;
                    card_slot->mode = 0xFF;
                    card_slot->submode_request = MEMCARD_SM_NONE;
                    card_slot->submode = MEMCARD_SM_NONE;
                    card_slot->prev_submode = MEMCARD_SM_NONE;
                    card_slot->retry_submode = MEMCARD_SM_NONE;
                    card_slot->detached = 0;
                    card_slot->message_row = -1;
                    card_slot->sub_message_row = -1;
                    card_slot->startBytes = 0;
                    card_slot->prev_progress = 0.0f;
                    card_slot->progress = 0.0f;
                    card_slot->flags &= ~0x4;
                    memcard_saving_file_name[0] = 0;
                    memcard_succeeded = 1;
                } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                    memcard_last_result = card_slot->work->result;
                    alloc_free_to_heap(__OSCurrHeap, card_slot->work, "memcard.c", MC_LINE(1004));
                    card_slot->work = 0;
                    card_slot->mode = 0xFF;
                    card_slot->submode_request = MEMCARD_SM_NONE;
                    card_slot->submode = MEMCARD_SM_NONE;
                    card_slot->prev_submode = MEMCARD_SM_NONE;
                    card_slot->retry_submode = MEMCARD_SM_NONE;
                    card_slot->detached = 0;
                    card_slot->message_row = -1;
                    card_slot->sub_message_row = -1;
                    card_slot->startBytes = 0;
                    card_slot->prev_progress = 0.0f;
                    card_slot->progress = 0.0f;
                    card_slot->flags &= ~0x4;
                    memcard_saving_file_name[0] = 0;
                    memcard_succeeded = 1;
                }
                break;
            }
        }

        if (card_slot->work != 0)
            memcard_last_result = card_slot->work->result;
    }
}


void memcard_start_load_mode(void *request, void *card_slot) {
    CardTask *obj = (CardTask *)card_slot;
    CardWork *child = obj->work;
    if ((child->flags & 0x20) == 0) {
        child->dest = ((MemcardRequest *)request)->buffer;
    }
    obj->submode_request = MEMCARD_SM_MOUNT;
}

void memcard_update_load_mode(CardTask *card_slot) {
#if VERSION != VERSION_JPN
    u8 *slot0;
#endif

    if (card_slot->submode == MEMCARD_SM_NONE) {
        return;
    }
    switch (card_slot->submode) {
    default:
        OSReport("submode    : %d\n", card_slot->submode);
        OSReport("submode req: %d\n", card_slot->submode_request);
        OSPanic("memcard.c", MC_LINE(0x11f2), "submode error!!\n");
        break;

    case MEMCARD_SM_ERROR: {
        card_slot->work->flags &= ~0x200;
        if (mode_current_submode == SMD_CUST_EMB_MAKER && card_slot->work->file_type == 3) {
            card_slot->work->flags |= 2;
        }
        if (card_slot->work->flags & 0x8000) {
            card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) && (card_slot->work->flags & 0x800)) {
            card_slot->submode_request = MEMCARD_SM_DELETE_FILE;
            card_slot->work->flags &= ~0x800;
            card_slot->work->flags &= ~2;
            card_slot->work->flags |= 0x200;
            card_slot->flags &= ~4;
            card_slot->message_row = -1;
            card_slot->sub_message_row = -1;
        } else if (mode_current_submode == SMD_CUST_EMB_MAKER && card_slot->work->file_type == 3) {
            if (card_slot->work->result == -4) {
                card_slot->message_row = -1;
                card_slot->sub_message_row = -1;
                card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT_NOMSG;
#if VERSION != VERSION_JPN
            } else if (card_slot->work->result == -13) {
                card_slot->sub_message_row = 0x16;
                card_slot->work->flags &= ~2;
                if (PAD_BIT(pad_buttons[0].pressed.buttons, 11)) {
                    if (card_slot->prev_submode == MEMCARD_SM_MOUNT && card_slot->workArea != 0) {
                        CardWork *unmounted_work_a;
                        while (CARDUnmount(card_slot->chan) == -1) {
                        }
                        alloc_free_to_heap(__OSCurrHeap, (card_slot->workArea), "memcard.c", MC_LINE(0x121e));
                        card_slot->detached = 0;
                        card_slot->workArea = 0;
                        unmounted_work_a = card_slot->work;
                        unmounted_work_a->serialLo = 0;
                        unmounted_work_a->serialHi = 0;
                    }
                    if (card_slot->retry_submode != MEMCARD_SM_NONE) {
                        card_slot->submode_request = card_slot->retry_submode;
                        card_slot->retry_submode = MEMCARD_SM_NONE;
                    } else {
                        card_slot->submode_request = card_slot->prev_submode;
                    }
                    slot0 = (u8 *)&memcard_slots[0];
                    card_slot->message_row = -1;
                    card_slot->sub_message_row = -1;
                    card_slot->flags &= ~4;
                    if ((u8 *)card_slot == slot0) {
                        memcard_last_slot = 0;
                    } else if ((u8 *)card_slot == slot0 + sizeof(CardTask)) {
                        memcard_last_slot = 1;
                    }
                }
                if ((PAD_BIT(pad_buttons[0].pressed.buttons, 10)) && (card_slot->work->flags & 0x400)) {
                    card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                    card_slot->work->flags &= ~0x400;
                    card_slot->work->flags |= 0x200;
                    card_slot->flags &= ~4;
                    card_slot->flags |= 0x10;
                }
                if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                    card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
                }
#endif
            } else {
                card_slot->sub_message_row = 0xe;
                if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                    card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
                }
            }
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
            } else {
                card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT_NOMSG;
            }
        } else if ((PAD_BIT(pad_buttons[0].pressed.buttons, 11)) && (card_slot->work->flags & 2) == 0) {
            if (card_slot->prev_submode == MEMCARD_SM_MOUNT && card_slot->workArea != 0) {
                CardWork *unmounted_work_b;
                while (CARDUnmount(card_slot->chan) == -1) {
                }
                alloc_free_to_heap(__OSCurrHeap, (card_slot->workArea), "memcard.c", MC_LINE(0x1251));
                card_slot->detached = 0;
                card_slot->workArea = 0;
                unmounted_work_b = card_slot->work;
                unmounted_work_b->serialLo = 0;
                unmounted_work_b->serialHi = 0;
            }
            if (card_slot->retry_submode != MEMCARD_SM_NONE) {
                card_slot->submode_request = card_slot->retry_submode;
                card_slot->retry_submode = MEMCARD_SM_NONE;
            } else {
                card_slot->submode_request = card_slot->prev_submode;
            }
#if VERSION == VERSION_JPN
            card_slot->message_row = -1;
            card_slot->sub_message_row = -1;
            card_slot->flags &= ~4;
            if ((u8 *)card_slot == (u8 *)&memcard_slots[0]) {
                memcard_last_slot = 0;
            } else if ((u8 *)card_slot == (u8 *)&memcard_slots[1]) {
                memcard_last_slot = 1;
            }
#else
            slot0 = (u8 *)&memcard_slots[0];
            card_slot->message_row = -1;
            card_slot->sub_message_row = -1;
            card_slot->flags &= ~4;
            if ((u8 *)card_slot == slot0) {
                memcard_last_slot = 0;
            } else if ((u8 *)card_slot == slot0 + sizeof(CardTask)) {
                memcard_last_slot = 1;
            }
#endif
        } else if ((PAD_BIT(pad_buttons[0].pressed.buttons, 10)) && (card_slot->work->flags & 0x400)) {
            card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
            card_slot->work->flags &= ~0x400;
            card_slot->work->flags |= 0x200;
            card_slot->flags &= ~4;
            card_slot->flags |= 0x10;
        }
        memcard_pad_pressed = 0;
        break;
    }

    case MEMCARD_SM_NOLOAD_EXIT: {
        if (mode_current_submode == SMD_CUST_EMB_MAKER && card_slot->work->file_type == 3) {
#if VERSION == VERSION_JPN
            {
                card_slot->message_row = MC_ID(0x68);
                card_slot->sub_message_row = 0xe;
                card_slot->work->flags &= ~0x2000;
                card_slot->work->flags |= 2;
            }
#else
            if (card_slot->work->result == -121) {
                card_slot->mode = 0xfe;
            } else {
                card_slot->message_row = MC_ID(0x68);
                card_slot->sub_message_row = 0xe;
                card_slot->work->flags &= ~0x2000;
                card_slot->work->flags |= 2;
            }
#endif
        }
        if (card_slot->work->flags & 0x8000) {
            card_slot->mode = 0xfe;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            card_slot->mode = 0xfe;
        }
        break;
    }

    case MEMCARD_SM_NOLOAD_EXIT_NOMSG: {
        card_slot->mode = 0xfe;
        break;
    }

    case MEMCARD_SM_MOUNT: {
        s8 v = card_slot->probe_result;
        if (v == -127) {
            card_slot->work->result = v;
            card_slot->submode_request = MEMCARD_SM_ERROR;
        } else {
            CardWork *work = card_slot->work;
            switch (work->result) {
            case -5:
#if VERSION != VERSION_JPN
                work->flags |= 2;
#endif
            case -128:
            case -3:
            case -2:
                card_slot->submode_request = MEMCARD_SM_ERROR;
                break;
            case -13:
                if (work->flags & 0x8000) {
                    card_slot->flags |= 4;
                    card_slot->mode = 0xfe;
                } else if (main_language == LANGUAGE_JAPANESE) {
                    card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                } else {
                    work->flags |= 0x400;
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                }
                break;
            case -6:
            case 0:
                card_slot->submode_request = MEMCARD_SM_CHECK;
                break;
            case -1:
                break;
            default:
                card_slot->submode_request = MEMCARD_SM_HALT;
                break;
            }
        }
        break;
    }

    case MEMCARD_SM_ENCODING: {
        card_slot->submode_request = MEMCARD_SM_MOUNT;
        break;
    }

    case MEMCARD_SM_CHECK: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -5:
#if VERSION != VERSION_JPN
            work->flags |= 2;
#endif
        case -128:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case -6:
            if (work->flags & 0x8000) {
                card_slot->flags |= 4;
                card_slot->mode = 0xfe;
            } else {
                card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
            }
            break;
        case -13:
            if (work->flags & 0x8000) {
                card_slot->flags |= 4;
                card_slot->mode = 0xfe;
            } else if (main_language == LANGUAGE_JAPANESE) {
                card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
            } else {
                work->flags |= 0x400;
                card_slot->submode_request = MEMCARD_SM_ERROR;
            }
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_GET_SERIAL;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_FORMAT_QUERY: {
        if (card_slot->work->result != 0) {
            s32 flag;
            if ((card_slot->flags & 1) == 0) {
                card_slot->delay_timer = 0xc;
                card_slot->flags |= 1;
                flag = 0;
            } else if (card_slot->delay_timer > 0) {
                card_slot->delay_timer--;
                flag = 0;
            } else {
                flag = 1;
            }
            if (flag == 0) {
                break;
            }
            if (card_slot->work->result == 2 || card_slot->work->selection == 1) {
                card_slot->work->result = -126;
                card_slot->submode_request = MEMCARD_SM_ERROR;
            } else {
                card_slot->submode_request = MEMCARD_SM_FORMAT;
                card_slot->work->flags |= 0x200;
                if (mode_current_submode == SMD_CUST_EMB_MAKER && card_slot->work->file_type == 3) {
                    card_slot->work->flags &= ~0x2000;
                }
            }
        }
        break;
    }

    case MEMCARD_SM_FORMAT: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -5:
#if VERSION != VERSION_JPN
            work->flags |= 2;
#endif
        case -128:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_FORMAT_END;
            card_slot->work->flags &= ~0x200;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_FORMAT_END: {
        if (card_slot->work->flags & 4) {
            s32 flag;
            if ((card_slot->work->flags & 8) == 0) {
                card_slot->delay_timer = 0x2d;
                card_slot->work->flags |= 8;
                flag = 0;
            } else if (card_slot->delay_timer > 0) {
                card_slot->delay_timer--;
                flag = 0;
            } else {
                flag = 1;
            }
            if (flag != 0) {
                card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT_NOMSG;
            }
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT;
        }
        card_slot->work->result = -121;
        break;
    }

    case MEMCARD_SM_GET_SERIAL: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -128:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_CHECK_EXIST;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_CHECK_EXIST: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -128:
        case -10:
        case -6:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case -4:
            card_slot->submode_request = MEMCARD_SM_RENAME;
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_GET_STAT;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_RENAME: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -5:
#if VERSION != VERSION_JPN
            work->flags |= 2;
#endif
        case -128:
        case -12:
        case -10:
        case -7:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case -4:
            if (work->flags & 0x100) {
                card_slot->submode_request = MEMCARD_SM_NOFILE_CHECKFREE;
            } else {
                card_slot->submode_request = MEMCARD_SM_ERROR;
            }
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_CHECK_EXIST;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_NOFILE_CHECKFREE: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -128:
        case -6:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            work->result = -4;
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_GET_STAT: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -128:
        case -10:
        case -4:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            if (work->stat.length < work->size) {
                work->result = -122;
                memcard_last_result = -122;
                card_slot->submode_request = MEMCARD_SM_ERROR;
            } else {
                card_slot->submode_request = MEMCARD_SM_LOAD_FILE;
            }
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_LOAD_FILE: {
        switch (card_slot->work->result) {
        case -128:
        case -14:
        case -11:
        case -10:
        case -4:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0: {
            u32 res = (u16)memcard_calc_crc16(&card_slot->work->buffer->type, card_slot->work->size - 2);
            if (card_slot->work->buffer->checksum != res) {
                card_slot->work->result = -124;
                card_slot->work->flags |= 2;
                card_slot->work->flags |= 0x800;
                card_slot->submode_request = MEMCARD_SM_ERROR;
                break;
            } else if (card_slot->work->buffer->version != card_slot->work->kind->version) {
                card_slot->work->result = -122;
                card_slot->submode_request = MEMCARD_SM_ERROR;
                break;
            } else if ((card_slot->work->flags & 0x20) == 0) {
                if (card_slot->work->file_type == 1) {
                    MemcardSerialBuf *sbuf = (MemcardSerialBuf *)card_slot->work->buffer;
                    if ((s64)(s32)sbuf->serial_0
                            + ((u64)sbuf->serial_16 << 16)
                            + ((u64)sbuf->serial_32 << 32)
                            + ((u64)sbuf->serial_48 << 48)
                        != card_slot->work->serial) {
                        card_slot->work->result = -124;
                        card_slot->work->flags |= 2;
                        card_slot->work->flags |= 0x800;
                        card_slot->submode_request = MEMCARD_SM_ERROR;
                        break;
                    }
                }
                if (card_slot->work->kind->transfer_offset == -1) {
                    mem_util_copy((void *)card_slot->work->dest, card_slot->work->buffer->data, card_slot->work->dataSize);
                    if (card_slot->work->file_type == 1) {
                        mem_util_copy(card_slot->game_comment, card_slot->work->buffer->comment, 0x20);
                    }
                } else {
                    mem_util_copy((void *)card_slot->work->dest, (u8 *)card_slot->work->buffer + card_slot->work->transfer_offset, card_slot->work->transfer_size);
                    if (card_slot->work->file_type == 1) {
                        mem_util_copy(card_slot->game_comment, card_slot->work->buffer->comment, 0x20);
                    }
                }
            }
            card_slot->submode_request = MEMCARD_SM_DELETE_TMP;
            break;
        }
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_DELETE_TMP: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -5:
#if VERSION != VERSION_JPN
            work->flags |= 2;
#endif
        case -128:
        case -10:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case -4:
        case 0:
            card_slot->submode_request = MEMCARD_SM_CHECK_FREE;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_DELETE_FILE: {
        CardWork *work = card_slot->work;
        switch (work->result) {
        case -5:
#if VERSION != VERSION_JPN
            work->flags |= 2;
#endif
        case -128:
        case -10:
        case -4:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            work->result = -4;
            card_slot->submode_request = MEMCARD_SM_NOLOAD_EXIT_NOMSG;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_CHECK_FREE: {
        switch (card_slot->work->result) {
        case -128:
        case -6:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            if (card_slot->work->file_type == 1) {
                card_slot->has_game_card_serial = 1;
                card_slot->game_card_serial = card_slot->work->serial;
                memcard_game_slot = card_slot->chan;
            }
            if (card_slot->work->flags & 0x2000) {
                memcard_last_result = card_slot->work->result;
                if (card_slot->workArea != 0) {
                    CardWork *unmounted_work_c;
                    while (CARDUnmount(card_slot->chan) == -1) {
                    }
                    alloc_free_to_heap(__OSCurrHeap, (card_slot->workArea), "memcard.c", MC_LINE(0x3c8));
                    card_slot->detached = 0;
                    card_slot->workArea = 0;
                    unmounted_work_c = card_slot->work;
                    unmounted_work_c->serialLo = 0;
                    unmounted_work_c->serialHi = 0;
                }
                if (card_slot->work->flags & 0x80) {
                    card_slot->freeBlocks = card_slot->work->freeBytes / 8192;
                    card_slot->freeFiles = card_slot->work->freeFiles;
                }
                if ((card_slot->work->flags & 0x20) == 0) {
                    alloc_free_to_heap(__OSCurrHeap, card_slot->work->buffer, "memcard.c", MC_LINE(0x3d4));
                }
                if (card_slot->mode == 4) {
                    if (memcard_buffers_swapped != 0) {
                        MemcardFile *t;
                        CardWork *swap_work;
                        swap_work = card_slot->work;
                        t = swap_work->buffer;
                        swap_work->buffer = swap_work->fileBuffer;
                        swap_work->fileBuffer = t;
                        memcard_buffers_swapped = 0;
                    }
                    if (card_slot->work->fileBuffer != 0) {
                        alloc_free_to_heap(__OSCurrHeap, (card_slot->work->fileBuffer), "memcard.c", MC_LINE(0x3de));
                        card_slot->work->fileBuffer = 0;
                    }
                }
                alloc_free_to_heap(__OSCurrHeap, card_slot->work, "memcard.c", MC_LINE(0x3ec));
                card_slot->work = 0;
                card_slot->mode = 0xff;
                card_slot->submode_request = MEMCARD_SM_NONE;
                card_slot->submode = MEMCARD_SM_NONE;
                card_slot->prev_submode = MEMCARD_SM_NONE;
                card_slot->retry_submode = MEMCARD_SM_NONE;
                card_slot->detached = 0;
                card_slot->message_row = -1;
                card_slot->sub_message_row = -1;
                card_slot->startBytes = 0;
                card_slot->prev_progress = 0.0f;
                card_slot->progress = 0.0f;
                card_slot->flags &= ~4;
                memcard_saving_file_name[0] = 0;
                memcard_succeeded = 1;
            } else {
                card_slot->submode_request = MEMCARD_SM_LOAD_END;
            }
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_LOAD_END: {
        if (card_slot->work->flags & 4) {
            s32 flag;
            if ((card_slot->work->flags & 8) == 0) {
                card_slot->delay_timer = 0x2d;
                card_slot->work->flags |= 8;
                flag = 0;
            } else if (card_slot->delay_timer > 0) {
                card_slot->delay_timer--;
                flag = 0;
            } else {
                flag = 1;
            }
            if (flag != 0) {
                memcard_last_result = card_slot->work->result;
                alloc_free_to_heap(__OSCurrHeap, (card_slot->work), "memcard.c", MC_LINE(0x3ec));
                card_slot->work = 0;
                card_slot->mode = 0xff;
                card_slot->submode_request = MEMCARD_SM_NONE;
                card_slot->submode = MEMCARD_SM_NONE;
                card_slot->prev_submode = MEMCARD_SM_NONE;
                card_slot->retry_submode = MEMCARD_SM_NONE;
                card_slot->detached = 0;
                card_slot->message_row = -1;
                card_slot->sub_message_row = -1;
                card_slot->startBytes = 0;
                card_slot->prev_progress = 0.0f;
                card_slot->progress = 0.0f;
                card_slot->flags &= ~4;
                memcard_saving_file_name[0] = 0;
                memcard_succeeded = 1;
            }
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            memcard_last_result = card_slot->work->result;
            alloc_free_to_heap(__OSCurrHeap, (card_slot->work), "memcard.c", MC_LINE(0x3ec));
            card_slot->work = 0;
            card_slot->mode = 0xff;
            card_slot->submode_request = MEMCARD_SM_NONE;
            card_slot->submode = MEMCARD_SM_NONE;
            card_slot->prev_submode = MEMCARD_SM_NONE;
            card_slot->retry_submode = MEMCARD_SM_NONE;
            card_slot->detached = 0;
            card_slot->message_row = -1;
            card_slot->sub_message_row = -1;
            card_slot->startBytes = 0;
            card_slot->prev_progress = 0.0f;
            card_slot->progress = 0.0f;
            card_slot->flags &= ~4;
            memcard_saving_file_name[0] = 0;
            memcard_succeeded = 1;
        }
        break;
    }
    }
    if (card_slot->work != 0) {
        memcard_last_result = card_slot->work->result;
    }
}

void memcard_start_list_mode(MemcardRequest *request, CardTask *task) {
    task->submode_request = MEMCARD_SM_MOUNT;
}

/* VIEWS */
static inline void memcard_finish_request(CardTask *p) {
 p->work = 0;
 p->mode = 255; p->submode_request = MEMCARD_SM_NONE; p->submode = MEMCARD_SM_NONE; p->prev_submode = MEMCARD_SM_NONE; p->retry_submode = MEMCARD_SM_NONE;
 p->detached = 0; p->message_row = -1; p->sub_message_row = -1;
 p->startBytes = 0; p->prev_progress = 0.0f; p->progress = 0.0f;
 p->flags &= ~4;
 memcard_saving_file_name[0] = 0; memcard_succeeded = 1;
}

static char memcard_str_8p[4] = "8P";
void memcard_update_list_mode(void *card_slot) {
 CardTask *p = card_slot;
 u32 current_submode;
 OSReport("sl->submode : %d\n", p->submode);
 current_submode = p->submode;
 if (current_submode == MEMCARD_SM_NONE) return;
 switch (current_submode) {
 default:
 OSReport("submode    : %d\n", current_submode);
 OSReport("submode req: %d\n", p->submode_request);
 OSPanic("memcard.c", MC_LINE(0x151C), "submode error!!\n");
 break;
 case MEMCARD_SM_ERROR: {
 u32 flags;
 GamePad *input;
 p->work->flags &= ~0x200;
 flags = p->work->flags;
 if (flags & 0x8000) p->submode_request = MEMCARD_SM_NOLIST_EXIT;
 else {
 input = &pad_buttons[0];
 if (PAD_BIT(input->pressed.buttons, 8)) p->submode_request = MEMCARD_SM_NOLIST_EXIT;
 else if (PAD_BIT(input->pressed.buttons, 11) && !(flags & 2)) {
 if (p->prev_submode == MEMCARD_SM_MOUNT && p->workArea != 0) {
 do {} while (CARDUnmount(p->chan) == -1);
 alloc_free_to_heap(__OSCurrHeap, p->workArea, "memcard.c", MC_LINE(0x152E));
 p->detached = 0; p->workArea = 0;
 { CardWork *s = p->work; s->serialLo = 0; s->serialHi = 0; }
 }
 if (p->retry_submode != MEMCARD_SM_NONE) { p->submode_request = p->retry_submode; p->retry_submode = MEMCARD_SM_NONE; }
 else p->submode_request = p->prev_submode;
 p->message_row = -1; p->sub_message_row = -1; p->flags &= ~4;
 } else if (PAD_BIT(input->pressed.buttons, 10)) {
 if (p->work->flags & 0x400) {
 p->submode_request = MEMCARD_SM_FORMAT_QUERY; p->work->flags &= ~0x400; p->work->flags |= 0x200;
 p->flags &= ~4; p->flags |= 0x10;
 }
 }
 }
 memcard_pad_pressed = 0;
 break;
 }
 case MEMCARD_SM_NOLIST_EXIT:
 if (p->work->flags & 0x8000) p->mode = 254;
 else if ((pad_buttons[0].pressed.buttons >> 8) & 1) p->mode = 254;
 break;
 case MEMCARD_SM_MOUNT:
 if (p->probe_result == -127) {
 p->work->result = p->probe_result; p->submode_request = MEMCARD_SM_ERROR; break;
 }
 switch (p->work->result) {
 case -5:
#if VERSION != VERSION_JPN
 p->work->flags |= 2;
#endif
 case -128: case -3: case -2: p->submode_request = MEMCARD_SM_ERROR; break;
 case -13:
 if (p->work->flags & 0x8000) { p->flags |= 4; p->mode = 254; }
 else if (main_language == LANGUAGE_JAPANESE) p->submode_request = MEMCARD_SM_FORMAT_QUERY;
 else { p->work->flags |= 0x400; p->submode_request = MEMCARD_SM_ERROR; }
 break;
 case -1: break;
 case -6: case 0: p->submode_request = MEMCARD_SM_CHECK; break;
 default: p->submode_request = MEMCARD_SM_HALT; break;
 }
 break;
 case MEMCARD_SM_ENCODING: p->submode_request = MEMCARD_SM_MOUNT; break;
 case MEMCARD_SM_CHECK:
 switch (p->work->result) {
 case -5:
#if VERSION != VERSION_JPN
 p->work->flags |= 2;
#endif
 case -128: case -3: p->submode_request = MEMCARD_SM_ERROR; break;
 case -6:
 if (p->work->flags & 0x8000) { p->flags |= 4; p->mode = 254; }
 else p->submode_request = MEMCARD_SM_FORMAT_QUERY;
 break;
 case -13:
 if (p->work->flags & 0x8000) { p->flags |= 4; p->mode = 254; }
 else if (main_language == LANGUAGE_JAPANESE) p->submode_request = MEMCARD_SM_FORMAT_QUERY;
 else { p->work->flags |= 0x400; p->submode_request = MEMCARD_SM_ERROR; }
 break;
 case -1: break;
 case 0: p->submode_request = MEMCARD_SM_GET_SERIAL; break;
 default: p->submode_request = MEMCARD_SM_HALT; break;
 }
 break;
 case MEMCARD_SM_FORMAT_QUERY:
 if (p->work->result != 0) {
 int done;
 if (!(p->flags & 1)) { p->delay_timer = 12; p->flags |= 1; done = 0; }
 else if (p->delay_timer > 0) { p->delay_timer--; done = 0; }
 else done = 1;
 if (done) {
 if (p->work->result == 2 || p->work->selection == 1) { p->work->result = -126; p->submode_request = MEMCARD_SM_ERROR; }
 else { p->submode_request = MEMCARD_SM_FORMAT; p->work->flags |= 0x200; }
 }
 }
 break;
 case MEMCARD_SM_FORMAT:
 switch (p->work->result) {
 case -5:
#if VERSION != VERSION_JPN
 p->work->flags |= 2;
#endif
 case -128: case -3: p->submode_request = MEMCARD_SM_ERROR; break;
 case -1: break;
 case 0: p->submode_request = MEMCARD_SM_FORMAT_END; p->work->flags &= ~0x200; break;
 default: p->submode_request = MEMCARD_SM_HALT; break;
 }
 break;
 case MEMCARD_SM_FORMAT_END:
 if ((pad_buttons[0].pressed.buttons >> 8) & 1) { p->submode_request = MEMCARD_SM_NOLIST_EXIT; p->work->result = -121; }
 break;
 case MEMCARD_SM_GET_SERIAL:
 switch (p->work->result) {
 case -128: case -3: p->submode_request = MEMCARD_SM_ERROR; break;
 case -1: break;
 case 0: p->submode_request = MEMCARD_SM_GET_LIST; break;
 default: p->submode_request = MEMCARD_SM_HALT; break;
 }
 break;
 case MEMCARD_SM_GET_LIST:
 switch (p->work->result) {
 case -128: case -3: p->submode_request = MEMCARD_SM_ERROR; break;
 case -4: case -10: p->file_no++; break;
 case -1: break;
 case 0:
 if (p->work->file_types & 4) {
 const char *prefix;
 u32 size;
 u32 len;
 const char *game;
 char *end;
 game = DVDGetCurrentDiskID();
 prefix = memcard_file_types[2].name;
 len = strlen(prefix);
 end = strstr((const char *)p->work->stat.fileName, ".dat");
 if (!strncmp((char *)p->work->stat.gameName, game, 4) &&
 !strncmp((char *)p->work->stat.company, memcard_str_8p, 2) &&
 !strncmp(p->work->stat.fileName, prefix, len) && end != 0) {
 McFile *entry;
 char *start;
 entry = &((McFile *)p->work->buffer)[p->entry_count];
 start = p->work->stat.fileName + len;
 size = end - start;
 strncpy((void *)entry->name, (void *)start, size); entry->name[size] = 0;
 entry->type = 2; entry->size = p->work->stat.length; entry->time = p->work->stat.time;
 p->entry_count++;
 }
 }
 if (p->work->file_types & 0x10) {
 const char *prefix;
 u32 len;
 const char *game;
 char *end;
 game = DVDGetCurrentDiskID();
 prefix = memcard_file_types[4].name;
 len = strlen(prefix);
 end = strstr((const char *)p->work->stat.fileName, ".dat");
 if (!strncmp((char *)p->work->stat.gameName, game, 4) &&
 !strncmp((char *)p->work->stat.company, memcard_str_8p, 2) &&
 !strncmp(p->work->stat.fileName, prefix, len) && end != 0) {
 u32 size;
 McFile *entry;
 char *start;
 entry = &((McFile *)p->work->buffer)[p->entry_count];
 start = p->work->stat.fileName + len;
 size = end - start;
 strncpy((void *)entry->name, (void *)start, size); entry->name[size] = 0;
 entry->type = 4; entry->size = p->work->stat.length; entry->time = p->work->stat.time;
 p->entry_count++;
 }
 }
 if (p->work->file_types & 0x20) {
 const char *prefix;
 u32 len;
 const char *game;
 char *end;
 game = DVDGetCurrentDiskID();
 prefix = memcard_file_types[5].name;
 len = strlen(prefix);
 end = strstr((const char *)p->work->stat.fileName, ".dat");
 if (!strncmp((char *)p->work->stat.gameName, game, 4) &&
 !strncmp((char *)p->work->stat.company, memcard_str_8p, 2) &&
 !strncmp(p->work->stat.fileName, prefix, len) && end != 0) {
 u32 size;
 McFile *entry;
 char *start;
 entry = &((McFile *)p->work->buffer)[p->entry_count];
 start = p->work->stat.fileName + len;
 size = end - start;
 strncpy((void *)entry->name, (void *)start, size); entry->name[size] = 0;
 entry->type = 5; entry->size = p->work->stat.length; entry->time = p->work->stat.time;
 p->entry_count++;
 }
 }
 p->file_no++;
 break;
 default: p->submode_request = MEMCARD_SM_HALT; break;
 }
 if (p->file_no == 127 || p->submode_request != MEMCARD_SM_NONE) {
 ((McFile *)p->work->buffer)[p->entry_count].size = 0;
 if (p->submode_request == MEMCARD_SM_NONE) p->submode_request = MEMCARD_SM_LIST_END;
 }
 break;
 case MEMCARD_SM_LIST_END:
 if (p->work->flags & 4) {
 int done;
 if (!(p->work->flags & 8)) { p->delay_timer = 45; p->work->flags |= 8; done = 0; }
 else if (p->delay_timer > 0) { p->delay_timer--; done = 0; }
 else done = 1;
 if (done) {
 memcard_last_result = p->work->result;
 alloc_free_to_heap(__OSCurrHeap, p->work, "memcard.c", MC_LINE(0x3EC));
 memcard_finish_request(p);
 }
 } else if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
 memcard_last_result = p->work->result;
 alloc_free_to_heap(__OSCurrHeap, p->work, "memcard.c", MC_LINE(0x3EC));
 memcard_finish_request(p);
 }
 break;
 }
 if (p->work != 0) memcard_last_result = p->work->result;
}

static inline u32 memcard_parse_hex(u8 *s, int n) {
    int i;
    u32 c;
    u32 sum = 0;

    for (i = 0; i < n; i++, s++) {
        c = *s;
        if (c >= 'A' && c <= 'F') {
            c -= 'A' - 10;
        } else {
            c -= '0';
        }
        sum += c << ((n - 1 - i) * 4);
    }
    return sum;
}

void memcard_add_list_entry(CardTask *ctx, s32 file_type) {
    McFile *entry;
    const char *code;
    const MemcardFileType *info;
    size_t len;
    char *dat_ext;
    size_t name_len;
    char *zero_ext;
    u32 value;
    size_t n;

    code = DVDGetCurrentDiskID();
    info = &memcard_file_types[file_type];
    len = strlen(info->name);
    dat_ext = strstr((const char *)ctx->work->stat.fileName, ".dat");
    zero_ext = strstr((const char *)ctx->work->stat.fileName, ".000");
    if (strncmp((char *)ctx->work->stat.gameName, code, 4) != 0) {
        return;
    }
    if (strncmp((char *)ctx->work->stat.company, memcard_str_8p, 2) != 0) {
        return;
    }
    if (strncmp(ctx->work->stat.fileName, info->name, len) != 0) {
        return;
    }
    if (dat_ext == NULL && zero_ext == NULL) {
        return;
    }

    entry = &((McFile *)ctx->work->buffer)[ctx->entry_count];
    if (dat_ext != NULL) {
        n = dat_ext - (ctx->work->stat.fileName + len);
        strncpy((void *)entry->name, (void *)(ctx->work->stat.fileName + len), n);
        entry->name[n] = 0;
    } else {
        name_len = zero_ext - (ctx->work->stat.fileName + len);
        strncpy((void *)entry->name, (void *)(ctx->work->stat.fileName + len), name_len);
        entry->name[name_len] = 0;
    }
    entry->type = file_type;
    value = info->data_size;
    entry->size = ctx->work->stat.length;
    entry->time = ctx->work->stat.time;
    ctx->entry_count++;
    ctx->work->flags |= 0x20;
    ctx->work->flags |= 0x4;

    if (value == 0 && file_type == 4) {
        ctx->work->dataSize = memcard_parse_hex((u8 *)entry->name, 5);
    } else if (value == 0 && file_type == 5) {
        ctx->work->dataSize = memcard_parse_hex((u8 *)entry->name, 8);
    } else if (value == 0 && file_type == 2) {
        ctx->work->dataSize = 16040;
    } else {
        ctx->work->dataSize = value;
    }

    ctx->work->size = entry->size;
    sprintf(ctx->work->fileName, "%s%s", info->name, entry->name);
    if (entry->info != 0) {
        alloc_free_to_heap(__OSCurrHeap, entry->info, "memcard.c", MC_LINE(0x16f4));
        entry->info = 0;
    }
    entry->info = alloc_zeroed_from_heap(__OSCurrHeap, ctx->work->dataSize, "memcard.c", MC_LINE(0x16f7));
    if (ctx->work->fileBuffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, ctx->work->fileBuffer, "memcard.c", MC_LINE(0x16f9));
        ctx->work->fileBuffer = 0;
    }
    ctx->work->fileBuffer = alloc_zeroed_from_heap(__OSCurrHeap, ctx->work->size, "memcard.c", MC_LINE(0x16fc));
}

/* the sprintf format above (base + 0x713C) */

// memcard_start_list_and_load_mode: main_rel .text:0x000B2770 size 0xC

// Store byte 0x3 at offset 3 of the pointer argument

void memcard_start_list_and_load_mode(MemcardRequest *request, CardTask *task) {
    task->submode_request = MEMCARD_SM_MOUNT;
}

void memcard_update_list_and_load_mode(CardTask *ctx) {
    McFile *rec;
    u32 state = ctx->submode;

    if (state != 0xff) {
        switch (state) {
        default:
            OSReport("submode    : %d\n", state);
            OSReport("submode req: %d\n", ctx->submode_request);
            OSPanic("memcard.c", MC_LINE(0x1724), "submode error!!\n");
            break;
        case 1: {
            CardWork *w;
            ctx->work->flags &= 0xfffffdff;
            w = ctx->work;
            if ((w->flags & 0x8000) != 0) {
                ctx->submode_request = MEMCARD_SM_NOLIST_EXIT;
            } else {
                GamePad *pad = &pad_buttons[0];
                u32 pressed = (u16)(pad->pressed.buttons);
                if ((PAD_BIT(pressed, 8)) != 0) {
                ctx->submode_request = MEMCARD_SM_NOLIST_EXIT;
            } else if ((PAD_BIT(pressed, 11)) != 0 && (w->flags & 2) == 0) {
                if (ctx->prev_submode == MEMCARD_SM_MOUNT && ctx->workArea != 0) {
                    s32 r;
                    do {
                        r = CARDUnmount(ctx->chan);
                    } while (r == -1);
                    alloc_free_to_heap(__OSCurrHeap, ctx->workArea, "memcard.c", MC_LINE(0x1736));
                    ctx->detached = 0;
                    ctx->workArea = 0;
                    {
                        CardWork *wp = ctx->work;
                        wp->serialLo = 0;
                        wp->serialHi = 0;
                    }
                }
                if (ctx->retry_submode != MEMCARD_SM_NONE) {
                    ctx->submode_request = ctx->retry_submode;
                    ctx->retry_submode = MEMCARD_SM_NONE;
                } else {
                    ctx->submode_request = ctx->prev_submode;
                }
                ctx->message_row = -1;
                ctx->sub_message_row = -1;
                ctx->flags &= ~4;
                if ((void *)ctx == &memcard_slots[0]) {
                    memcard_last_slot = 0;
                } else if ((void *)ctx == &memcard_slots[1]) {
                    memcard_last_slot = 1;
                }
            } else if (((pad->pressed.buttons >> 10) & 1) != 0) {
                CardWork *card_work = ctx->work;
                if ((card_work->flags & 0x400) != 0) {
                    ctx->submode_request = MEMCARD_SM_FORMAT_QUERY;
                    ctx->work->flags &= 0xfffffbff;
                    ctx->work->flags |= 0x200;
                    ctx->flags &= ~4;
                    ctx->flags |= 0x10;
                }
            }
            }
            memcard_pad_pressed = 0;
            break;
        }
        case 27:
            ctx->mode = 0xfe;
            break;
        case 3: {
            s8 probe_result = ctx->probe_result;
            if (probe_result == -0x7f) {
                ctx->work->result = probe_result;
                ctx->submode_request = MEMCARD_SM_ERROR;
            } else {
                CardWork *w = ctx->work;
                switch (w->result) {
                case -5:
#if VERSION != VERSION_JPN
                    w->flags |= 2;
#endif
                case -128:
                case -3:
                case -2:
                    ctx->submode_request = MEMCARD_SM_ERROR;
                    break;
                case -13:
                    if ((w->flags & 0x8000) != 0) {
                        ctx->flags |= 4;
                        ctx->mode = 0xfe;
                    } else if (main_language == LANGUAGE_JAPANESE) {
                        ctx->submode_request = MEMCARD_SM_FORMAT_QUERY;
                    } else {
                        w->flags |= 0x400;
                        ctx->submode_request = MEMCARD_SM_ERROR;
                    }
                    break;
                case -6:
                case 0:
                    ctx->submode_request = MEMCARD_SM_CHECK;
                    break;
                case -1:
                    break;
                default:
                    ctx->submode_request = MEMCARD_SM_HALT;
                    break;
                }
            }
            break;
        }
        case 38:
            ctx->submode_request = MEMCARD_SM_MOUNT;
            break;
        case 4: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -5:
#if VERSION != VERSION_JPN
                w->flags |= 2;
#endif
            case -128:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case -6:
                if ((w->flags & 0x8000) != 0) {
                    ctx->flags |= 4;
                    ctx->mode = 0xfe;
                } else {
                    ctx->submode_request = MEMCARD_SM_FORMAT_QUERY;
                }
                break;
            case -13:
                if ((w->flags & 0x8000) != 0) {
                    ctx->flags |= 4;
                    ctx->mode = 0xfe;
                } else if (main_language == LANGUAGE_JAPANESE) {
                    ctx->submode_request = MEMCARD_SM_FORMAT_QUERY;
                } else {
                    w->flags |= 0x400;
                    ctx->submode_request = MEMCARD_SM_ERROR;
                }
                break;
            case 0:
                ctx->submode_request = MEMCARD_SM_GET_SERIAL;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 5: {
            CardWork *w = ctx->work;
            if (w->result != 0) {
                s32 flag;
                if ((ctx->flags & 1) == 0) {
                    ctx->delay_timer = 0x0c;
                    flag = 0;
                    ctx->flags |= 1;
                } else {
                    s8 c = ctx->delay_timer;
                    if (c > 0) {
                        ctx->delay_timer = c - 1;
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    w = ctx->work;
                    if (w->result == 2 || w->selection == 1) {
                        w->result = -0x7e;
                        ctx->submode_request = MEMCARD_SM_ERROR;
                    } else {
                        ctx->submode_request = MEMCARD_SM_FORMAT;
                        ctx->work->flags |= 0x200;
                    }
                }
            }
            break;
        }
        case 6: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -5:
#if VERSION != VERSION_JPN
                w->flags |= 2;
#endif
            case -128:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case 0:
                ctx->submode_request = MEMCARD_SM_FORMAT_END;
                ctx->work->flags &= 0xfffffdff;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 22: {
            CardWork *w = ctx->work;
            u32 v = w->flags;
            if ((v & 4) != 0) {
                s32 flag;
                if ((v & 8) == 0) {
                    ctx->delay_timer = 0x2d;
                    flag = 0;
                    ctx->work->flags |= 8;
                } else {
                    s8 c = ctx->delay_timer;
                    if (c > 0) {
                        ctx->delay_timer = c - 1;
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    ctx->submode_request = MEMCARD_SM_NOLIST_EXIT;
                }
            } else if (((pad_buttons[0].pressed.buttons >> 8) & 1) != 0) {
                ctx->submode_request = MEMCARD_SM_NOLIST_EXIT;
            }
            ctx->work->result = -0x79;
            break;
        }
        case 7: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -128:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case 0:
                ctx->submode_request = MEMCARD_SM_GET_LIST;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 25:
        case 33: {
            CardWork *w = ctx->work;
            w->dataSize = 0xffffffff;
            w = ctx->work;
            switch (w->result) {
            case -128:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case -10:
            case -4:
                ctx->file_no++;
                break;
            case 0:
                if (ctx->file_no < 0x7f) {
                    if ((ctx->work->file_types & 4) != 0) {
                        memcard_add_list_entry(ctx, 2);
                    }
                    if ((ctx->work->file_types & 0x10) != 0) {
                        memcard_add_list_entry(ctx, 4);
                    }
                    if ((ctx->work->file_types & 0x20) != 0) {
                        memcard_add_list_entry(ctx, 5);
                    }
                    ctx->file_no++;
                }
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            if (ctx->file_no >= 0x7f || ctx->submode_request != MEMCARD_SM_NONE) {
                w = ctx->work;
                ((McFile *)w->buffer)[ctx->entry_count].size = 0;
                if (ctx->submode_request == MEMCARD_SM_NONE) {
                    ctx->submode_request = MEMCARD_SM_CHECK_FREE_LAST;
                }
            }
            w = ctx->work;
            if (w->dataSize != 0xffffffff) {
                ctx->submode_request = MEMCARD_SM_CHECK_EXIST;
            }
            break;
        }
        case 10: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -128:
            case -10:
            case -6:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                if (ctx->work->result == -6) {
                    memcard_corrupt_file = 1;
                }
                break;
            case -4:
                ctx->submode_request = MEMCARD_SM_RENAME;
                break;
            case 0:
                ctx->submode_request = MEMCARD_SM_GET_STAT;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 18: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -5:
#if VERSION != VERSION_JPN
                w->flags |= 2;
#endif
            case -128:
            case -12:
            case -10:
            case -7:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case -4:
                if ((w->flags & 0x100) != 0) {
                    ctx->submode_request = MEMCARD_SM_NOFILE_CHECKFREE;
                } else {
                    ctx->submode_request = MEMCARD_SM_ERROR;
                }
                break;
            case 0:
                ctx->submode_request = MEMCARD_SM_CHECK_EXIST;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 31: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -128:
            case -6:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case 0:
                w->result = -4;
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 14: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -128:
            case -10:
            case -4:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case 0: {
                MemcardFile *a;
                CardWork *swap_work;
                ctx->submode_request = MEMCARD_SM_LOAD_FILE;
                swap_work = ctx->work;
                a = swap_work->buffer;
                swap_work->buffer = swap_work->fileBuffer;
                swap_work->fileBuffer = a;
                memcard_buffers_swapped = 1;
                break;
            }
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 23: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -128:
            case -14:
            case -11:
            case -10:
            case -4:
            case -3: {
                MemcardFile *a;
                CardWork *swap_work;
                ctx->submode_request = MEMCARD_SM_ERROR;
                swap_work = ctx->work;
                a = swap_work->buffer;
                swap_work->buffer = swap_work->fileBuffer;
                swap_work->fileBuffer = a;
                memcard_buffers_swapped = 0;
                break;
            }
            case 0: {
                u16 r;
                w = ctx->work;
                r = (u32)memcard_calc_crc16(&w->buffer->type, w->size - 2);
                if (ctx->work->buffer->checksum != r ||
                    (ctx->work->buffer->type == 5 &&
                     ctx->work->buffer->version != memcard_file_types[5].version)) {
                    ctx->submode_request = MEMCARD_SM_GET_LIST_MIDDLE;
rec = (McFile *)ctx->work->fileBuffer + ctx->entry_count - 1;
#if VERSION == VERSION_JPN
                    {
                        alloc_free_to_heap(__OSCurrHeap, rec->info, "memcard.c", MC_LINE(0x1933));
                        rec->info = 0;
                        if (ctx->work->buffer != 0) {
                            alloc_free_to_heap(__OSCurrHeap, ctx->work->buffer, "memcard.c", MC_LINE(0x1936));
                            ctx->work->buffer = 0;
                        }
                        mem_util_set(rec, 0, sizeof(McFile));
                        ctx->entry_count--;
                    }
#else
                    if (mode_current != MD_SEL) {
                        rec->corrupt = 1;
                    } else {
                        alloc_free_to_heap(__OSCurrHeap, rec->info, "memcard.c", MC_LINE(0x1933));
                        rec->info = 0;
                        if (ctx->work->buffer != 0) {
                            alloc_free_to_heap(__OSCurrHeap, ctx->work->buffer, "memcard.c", MC_LINE(0x1936));
                            ctx->work->buffer = 0;
                        }
                        mem_util_set(rec, 0, sizeof(McFile));
                        ctx->entry_count--;
                    }
#endif
                    memcard_corrupt_file = 1;
                } else {
#if VERSION != VERSION_JPN
((McFile *)ctx->work->fileBuffer)[ctx->entry_count - 1].corrupt = 0;
#endif
                    ctx->submode_request = MEMCARD_SM_DELETE_TMP;
                }
                {
                    MemcardFile *a;
                    CardWork *swap_work;
                    swap_work = ctx->work;
                    a = swap_work->buffer;
                    swap_work->buffer = swap_work->fileBuffer;
                    swap_work->fileBuffer = a;
                    memcard_buffers_swapped = 0;
                }
                break;
            }
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 8: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -5:
#if VERSION != VERSION_JPN
                w->flags |= 2;
#endif
            case -128:
            case -10:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case -4:
            case 0:
                ctx->submode_request = MEMCARD_SM_CHECK_FREE;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 9: {
            McReplayInfo replay_info;
            McReplayHeaderFields out;
            McGhostInfo hdr10;

            CardWork *w = ctx->work;
            switch (w->result) {
            case -128:
            case -6:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case 0: {
                MemcardGhostFile *dc;
                rec = (McFile *)w->buffer + ctx->entry_count - 1;
                ctx->submode_request = MEMCARD_SM_GET_LIST_MIDDLE;
                dc = (MemcardGhostFile *)ctx->work->fileBuffer;
                if (mode_current == MD_GAME) {
                    if (rec->type == 2) {
                        hdr10.car = dc->car;
                        hdr10.course = dc->course;
                        hdr10.time_min = dc->minutes;
                        hdr10.time_sec = dc->seconds;
                        hdr10.time_ms = dc->milliseconds;
                        hdr10.has_parts = dc->has_parts;
                        hdr10.body_part = dc->body_part;
                        hdr10.cockpit_part = dc->cockpit_part;
                        hdr10.booster_part = dc->booster_part;
                        if (dc != 0) {
                            alloc_free_to_heap(__OSCurrHeap, dc, "memcard.c", MC_LINE(0x19aa));
                            ctx->work->fileBuffer = 0;
                        }
                        if (rec->info != 0) {
                            alloc_free_to_heap(__OSCurrHeap, rec->info, "memcard.c", MC_LINE(0x19ae));
                            rec->info = 0;
                        }
                        rec->info = alloc_zeroed_from_heap(__OSCurrHeap, 0x0a, "memcard.c", MC_LINE(0x19b1));
                        mem_util_copy(rec->info, (void *)&hdr10, 0x0a);
                    } else if (rec->type == 5) {
                        if (rec->info != 0) {
                            replay_unpack_header(&dc->car, &out.course_id, &out.car, &out.human_count, &out.race_mode,
                                       &out.class_id, &out.racer_count, &out.has_records, &out.body_part);
                            replay_info.course_id = out.course_id;
                            replay_info.race_mode = out.race_mode;
                            replay_info.class_id = out.class_id;
                            replay_info.car = out.car;
                            replay_info.has_records = out.has_records;
                            replay_info.body_part = out.body_part;
                            replay_info.cockpit_part = out.cockpit_part;
                            replay_info.booster_part = out.booster_part;
                            if (ctx->work->fileBuffer != 0) {
                                alloc_free_to_heap(__OSCurrHeap, ctx->work->fileBuffer, "memcard.c", MC_LINE(0x19cb));
                                ctx->work->fileBuffer = 0;
                            }
                            alloc_free_to_heap(__OSCurrHeap, rec->info, "memcard.c", MC_LINE(0x19ce));
                            rec->info = 0;
                        }
                        rec->info = alloc_zeroed_from_heap(__OSCurrHeap, 8, "memcard.c", MC_LINE(0x19d1));
                        mem_util_copy(rec->info, (void *)&replay_info, 8);
                    }
                } else {
                    mem_util_copy(rec->info, (void *)((&dc->car)), ctx->work->dataSize);
                    if (ctx->work->fileBuffer != 0) {
                        alloc_free_to_heap(__OSCurrHeap, ctx->work->fileBuffer, "memcard.c", MC_LINE(0x19d9));
                        ctx->work->fileBuffer = 0;
                    }
                }
                break;
            }
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 19: {
            CardWork *w = ctx->work;
            switch (w->result) {
            case -128:
            case -6:
            case -3:
                ctx->submode_request = MEMCARD_SM_ERROR;
                break;
            case 0:
                ctx->submode_request = MEMCARD_SM_LIST_END;
                break;
            case -1:
                break;
            default:
                ctx->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        }
        case 26: {
            CardWork *w = ctx->work;
            u32 v = w->flags;
            if ((v & 4) != 0) {
                s32 flag;
                if ((v & 8) == 0) {
                    ctx->delay_timer = 0x2d;
                    flag = 0;
                    ctx->work->flags |= 8;
                } else {
                    s8 c = ctx->delay_timer;
                    if (c > 0) {
                        ctx->delay_timer = c - 1;
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    u32 card_result = ctx->work->result;
                    memcard_last_result = card_result;
                    alloc_free_to_heap(__OSCurrHeap, (*(CardWork * *)&ctx->work), "memcard.c", MC_LINE(0x3ec));
                    ctx->work = 0;
                    ctx->mode = 0xff;
                    ctx->submode_request = MEMCARD_SM_NONE;
                    ctx->submode = MEMCARD_SM_NONE;
                    ctx->prev_submode = MEMCARD_SM_NONE;
                    ctx->retry_submode = MEMCARD_SM_NONE;
                    ctx->detached = 0;
                    ctx->message_row = -1;
                    ctx->sub_message_row = -1;
                    ctx->startBytes = 0;
                    ctx->prev_progress = 0.0f;
                    ctx->progress = 0.0f;
                    ctx->flags &= ~4;
                    memcard_saving_file_name[0] = 0;
                    memcard_succeeded = 1;
                }
            } else if (((pad_buttons[0].pressed.buttons >> 8) & 1) != 0) {
                memcard_last_result = ctx->work->result;
                alloc_free_to_heap(__OSCurrHeap, (*(CardWork * *)&ctx->work), "memcard.c", MC_LINE(0x3ec));
                ctx->work = 0;
                ctx->mode = 0xff;
                ctx->submode_request = MEMCARD_SM_NONE;
                ctx->submode = MEMCARD_SM_NONE;
                ctx->prev_submode = MEMCARD_SM_NONE;
                ctx->retry_submode = MEMCARD_SM_NONE;
                ctx->detached = 0;
                ctx->message_row = -1;
                ctx->sub_message_row = -1;
                ctx->startBytes = 0;
                ctx->prev_progress = 0.0f;
                ctx->progress = 0.0f;
                ctx->flags &= ~4;
                memcard_saving_file_name[0] = 0;
                memcard_succeeded = 1;
            }
            break;
        }
        }
        if (ctx->work != 0) {
            memcard_last_result = ctx->work->result;
        }
    }
}


void memcard_start_delete_mode(MemcardRequest *request, CardTask *task) {
    task->submode_request = MEMCARD_SM_MOUNT;
}

/* VIEWS */
void memcard_update_delete_mode(CardTask *card_slot) {
    CardWork *state;
    u32 f;

    if (card_slot->submode == MEMCARD_SM_NONE) {
        return;
    }

    switch (card_slot->submode) {
    default:
        OSReport("submode    : %d\n", card_slot->submode);
        OSReport("submode req: %d\n", card_slot->submode_request);
        OSPanic("memcard.c", MC_LINE(0x1A40), "submode error!!\n");
        break;

    case MEMCARD_SM_ERROR: {
        state = card_slot->work;
        state->flags &= ~0x200;
        f = card_slot->work->flags;
        if (f & 0x8000) {
            card_slot->submode_request = MEMCARD_SM_NODEL_EXIT;
        } else {
            if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                card_slot->submode_request = MEMCARD_SM_NODEL_EXIT;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 11) && !(f & 2)) {
            if (card_slot->prev_submode == MEMCARD_SM_MOUNT && card_slot->workArea != 0) {
                while (CARDUnmount(card_slot->chan) == -1) {
                }
                alloc_free_to_heap(__OSCurrHeap, (void *)(card_slot->workArea), "memcard.c", MC_LINE(0x1A52));
                card_slot->detached = 0;
                card_slot->workArea = 0;
                state = card_slot->work;
                state->serialLo = 0;
                state->serialHi = 0;
            }
            if (card_slot->retry_submode != MEMCARD_SM_NONE) {
                card_slot->submode_request = card_slot->retry_submode;
                card_slot->retry_submode = MEMCARD_SM_NONE;
            } else {
                card_slot->submode_request = card_slot->prev_submode;
            }
            {
                card_slot->message_row = -1;
            card_slot->sub_message_row = -1;
            card_slot->flags &= ~4;
            if ((void *)card_slot == &memcard_slots[0]) {
                memcard_last_slot = 0;
            } else if ((void *)card_slot == &memcard_slots[1]) {
                memcard_last_slot = 1;
            }
            }
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 10) && (card_slot->work->flags & 0x400)) {
            card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
            card_slot->work->flags &= ~0x400;
            card_slot->work->flags |= 0x200;
            card_slot->flags &= ~4;
            card_slot->flags |= 0x10;
        }
        }
        memcard_pad_pressed = 0;
        break;
    }

    case MEMCARD_SM_NODEL_EXIT:
        if (card_slot->work->flags & 0x8000) {
            card_slot->mode = 0xFE;
        } else if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
            card_slot->mode = 0xFE;
        }
        break;

    case MEMCARD_SM_MOUNT:
        if (card_slot->probe_result == -0x7F) {
            card_slot->work->result = card_slot->probe_result;
            card_slot->submode_request = MEMCARD_SM_ERROR;
        } else {
            switch (card_slot->work->result) {
            case -5:
#if VERSION != VERSION_JPN
                card_slot->work->flags |= 2;
#endif
                /* fallthrough */
            case -0x80:
            case -3:
            case -2:
                card_slot->submode_request = MEMCARD_SM_ERROR;
                break;
            case -0xD:
                if (card_slot->work->flags & 0x8000) {
                    card_slot->flags |= 4;
                    card_slot->mode = 0xFE;
                } else if (main_language == LANGUAGE_JAPANESE) {
                    card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
                } else {
                    card_slot->work->flags |= 0x400;
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                }
                break;
            case -6:
            case 0:
                card_slot->submode_request = MEMCARD_SM_CHECK;
                break;
            case -1:
                break;
            default:
                card_slot->submode_request = MEMCARD_SM_HALT;
                break;
            }
        }
        break;

    case MEMCARD_SM_ENCODING:
        card_slot->submode_request = MEMCARD_SM_MOUNT;
        break;

    case MEMCARD_SM_CHECK: {
        CardWork *state = card_slot->work;
        switch (state->result) {
        case -5:
#if VERSION != VERSION_JPN
            state->flags |= 2;
#endif
            /* fallthrough */
        case -3:
        case -0x80:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case -6:
            if (state->flags & 0x8000) {
                card_slot->flags |= 4;
                card_slot->mode = 0xFE;
            } else {
                card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
            }
            break;
        case -0xD:
            f = state->flags;
            if (f & 0x8000) {
                card_slot->flags |= 4;
                card_slot->mode = 0xFE;
            } else if (main_language == LANGUAGE_JAPANESE) {
                card_slot->submode_request = MEMCARD_SM_FORMAT_QUERY;
            } else {
                state->flags = f | 0x400;
                card_slot->submode_request = MEMCARD_SM_ERROR;
            }
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_GET_SERIAL;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;
    }

    case MEMCARD_SM_FORMAT_QUERY:
        if (card_slot->work->result != 0) {
            s32 done;
            if (!(card_slot->flags & 1)) {
                done = 0;
                card_slot->delay_timer = 0xC;
                card_slot->flags |= 1;
            } else {
                s8 c = card_slot->delay_timer;
                if (c > 0) {
                    done = 0;
                    card_slot->delay_timer = c - 1;
                } else {
                    done = 1;
                }
            }
            if (done != 0) {
                if (card_slot->work->result == 2 || card_slot->work->selection == 1) {
                    card_slot->work->result = -0x7E;
                    card_slot->submode_request = MEMCARD_SM_ERROR;
                } else {
                    card_slot->submode_request = MEMCARD_SM_FORMAT;
                    card_slot->work->flags |= 0x200;
                }
            }
        }
        break;

    case MEMCARD_SM_FORMAT:
        switch (card_slot->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            card_slot->work->flags |= 2;
#endif
            /* fallthrough */
        case -3:
        case -0x80:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_GET_SERIAL;
            card_slot->work->flags &= ~0x200;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_GET_SERIAL:
        switch (card_slot->work->result) {
        case -0x80:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_DELETE_NAME;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_DELETE_NAME:
        switch (card_slot->work->result) {
        case -5:
#if VERSION != VERSION_JPN
            card_slot->work->flags |= 2;
#endif
            /* fallthrough */
        case -0x80:
        case -0xA:
        case -4:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case -1:
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_CHECK_FREE_LAST;
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_CHECK_FREE_LAST:
        switch (card_slot->work->result) {
        case -0x80:
        case -6:
        case -3:
            card_slot->submode_request = MEMCARD_SM_ERROR;
            break;
        case 0:
            card_slot->submode_request = MEMCARD_SM_DELETE_END;
            break;
        case -1:
            break;
        default:
            card_slot->submode_request = MEMCARD_SM_HALT;
            break;
        }
        break;

    case MEMCARD_SM_DELETE_END:
        if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
            memcard_last_result = card_slot->work->result;
            alloc_free_to_heap(__OSCurrHeap, card_slot->work, "memcard.c", MC_LINE(0x3EC));
            card_slot->work = NULL;
            card_slot->mode = 0xFF;
            card_slot->submode_request = MEMCARD_SM_NONE;
            card_slot->submode = MEMCARD_SM_NONE;
            card_slot->prev_submode = MEMCARD_SM_NONE;
            card_slot->retry_submode = MEMCARD_SM_NONE;
            card_slot->detached = 0;
            card_slot->message_row = -1;
            card_slot->sub_message_row = -1;
            card_slot->startBytes = 0;
            card_slot->prev_progress = 0.0f;
            card_slot->progress = 0.0f;
            card_slot->flags &= ~4;
            memcard_saving_file_name[0] = 0;
            memcard_succeeded = 1;
        }
        break;
    }

    state = card_slot->work;
    if (state != NULL) {
        memcard_last_result = state->result;
    }
}

void memcard_start_check_mode(MemcardRequest *request, CardTask *task) {
    task->submode_request = MEMCARD_SM_MOUNT;
}

void memcard_update_check_mode(void *card_slot)
{
    CardTask *s = card_slot;
    u8 *end;
    u32 suffix_len;
    MemcardCheckEntry *entry;
    const char *game;
    u32 len;
    s32 scratch_flag;
    u32 i;
    for (;;) {
        if (s->submode == MEMCARD_SM_NONE)
            return;
        switch (s->submode) {
        default:
            OSReport("submode    : %d\n", s->submode);
            OSReport("submode req: %d\n", s->submode_request);
            OSPanic("memcard.c", MC_LINE(0x1bbe), "submode error!!\n");
            break;
        case MEMCARD_SM_ERROR:
            s->work->flags &= ~0x200;
            if ((scratch_flag = s->work->flags) & 0x8000) {
                s->submode_request = MEMCARD_SM_NOLIST_EXIT;
            } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                s->submode_request = MEMCARD_SM_NOLIST_EXIT;
            } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 11) && !(scratch_flag & 2)) {
                if (s->prev_submode == MEMCARD_SM_MOUNT && s->workArea != 0) {
                    while (CARDUnmount(s->chan) == -1) {}
                    alloc_free_to_heap(__OSCurrHeap, s->workArea, "memcard.c", MC_LINE(0x1bd0));
                    s->detached = 0;
                    s->workArea = 0;
                    { CardWork *w = s->work; w->serialLo = 0; w->serialHi = 0; }
                }
                if (s->retry_submode != MEMCARD_SM_NONE) {
                    s->submode_request = s->retry_submode;
                    s->retry_submode = MEMCARD_SM_NONE;
                } else {
                    s->submode_request = s->prev_submode;
                }
                s->message_row = -1;
                s->sub_message_row = -1;
                s->flags &= ~4;
            } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 10) && (s->work->flags & 0x400)) {
                s->submode_request = MEMCARD_SM_FORMAT_QUERY;
                s->work->flags &= ~0x400;
                s->work->flags |= 0x200;
                s->flags &= ~4;
                s->flags |= 0x10;
            }
            memcard_pad_pressed = 0;
            break;
        case MEMCARD_SM_NOLIST_EXIT:
            if (s->work->flags & 0x8000) {
                s->mode = 254;
            } else if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
                s->mode = 254;
            }
            break;
        case MEMCARD_SM_MOUNT:
            if (s->probe_result == -127) {
                s->work->result = s->probe_result;
                s->submode_request = MEMCARD_SM_ERROR;
                break;
            }
            switch (s->work->result) {
            case -1: break;
            case -5:
#if VERSION != VERSION_JPN
                s->work->flags |= 2;
#endif
            case -128: case -3: case -2:
                s->submode_request = MEMCARD_SM_ERROR;
                break;
            case -13:
                if (s->work->flags & 0x8000) {
                    s->flags |= 4;
                    s->mode = 254;
                } else if (main_language == LANGUAGE_JAPANESE) {
                    s->submode_request = MEMCARD_SM_FORMAT_QUERY;
                } else {
                    s->work->flags |= 0x400;
                    s->submode_request = MEMCARD_SM_ERROR;
                }
                break;
            case 0: case -6:
                s->submode_request = MEMCARD_SM_CHECK;
                break;
            default:
                s->submode_request = MEMCARD_SM_HALT;
                break;
            }
            break;
        case MEMCARD_SM_ENCODING:
            s->submode_request = MEMCARD_SM_MOUNT;
            break;
        case MEMCARD_SM_CHECK:
            switch (s->work->result) {
            case -1: break;
            case -5:
#if VERSION != VERSION_JPN
            s->work->flags |= 2;
#endif
            case -128: case -3:
                s->submode_request = MEMCARD_SM_ERROR;
                break;
            case -6:
                if (s->work->flags & 0x8000) {
                    s->flags |= 4;
                    s->mode = 254;
                } else {
                    s->submode_request = MEMCARD_SM_FORMAT_QUERY;
                }
                break;
            case -13:
                if (s->work->flags & 0x8000) {
                    s->flags |= 4;
                    s->mode = 254;
                } else if (main_language == LANGUAGE_JAPANESE) {
                    s->submode_request = MEMCARD_SM_FORMAT_QUERY;
                } else {
                    s->work->flags |= 0x400;
                    s->submode_request = MEMCARD_SM_ERROR;
                }
                break;
            case 0: s->submode_request = MEMCARD_SM_GET_SERIAL; break;
            default: s->submode_request = MEMCARD_SM_HALT; break;
            }
            break;
        case MEMCARD_SM_FORMAT_QUERY:
            if (s->work->result != 0) {
                if (!(s->flags & 1)) {
                    s->delay_timer = 12;
                    s->flags |= 1;
                    scratch_flag = 0;
                } else if (s->delay_timer > 0) {
                    s->delay_timer--;
                    scratch_flag = 0;
                } else {
                    scratch_flag = 1;
                }
                if (scratch_flag) {
                    if (s->work->result == 2 || s->work->selection == 1) {
                        s->work->result = -126;
                        s->submode_request = MEMCARD_SM_ERROR;
                    } else {
                        s->submode_request = MEMCARD_SM_FORMAT;
                        s->work->flags |= 0x200;
                    }
                }
            }
            break;
        case MEMCARD_SM_FORMAT:
            switch (s->work->result) {
            case -1: break;
            case -5:
#if VERSION != VERSION_JPN
            s->work->flags |= 2;
#endif
            case -128: case -3: s->submode_request = MEMCARD_SM_ERROR; break;
            case 0:
                s->submode_request = MEMCARD_SM_FORMAT_END;
                s->work->flags &= ~0x200;
                break;
            default: s->submode_request = MEMCARD_SM_HALT; break;
            }
            break;
        case MEMCARD_SM_FORMAT_END:
            if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
                s->submode_request = MEMCARD_SM_NOLIST_EXIT;
                s->work->result = -121;
            }
            break;
        case MEMCARD_SM_GET_SERIAL:
            switch (s->work->result) {
            case -1: break;
            case -128: case -3: s->submode_request = MEMCARD_SM_ERROR; break;
            case 0: s->submode_request = MEMCARD_SM_GET_LIST_NOBAR; break;
            default: s->submode_request = MEMCARD_SM_HALT; break;
            }
            break;
        case MEMCARD_SM_GET_LIST_NOBAR:
            switch (s->work->result) {
            case -1: break;
            case -128: case -3: s->submode_request = MEMCARD_SM_ERROR; break;
            case -4: case -10: s->file_no++; break;
            case 0:
                game = DVDGetCurrentDiskID();
                end = ((u8 *)strstr((const char *)((u8 *)&s->work->stat), ".dat"));
                if (strncmp((char *)s->work->stat.gameName, game, 4) == 0 &&
                    strncmp((char *)s->work->stat.company, memcard_str_8p, 2) == 0) {
                    for (i = 0; i < 127; i++) {
                        entry = &((MemcardCheckEntry *)s->work->buffer)[i];
                        if (entry != 0 && entry->used != 0) {
                            len = ((u32)strlen(entry->kind->name));
                            suffix_len = end - ((u8 *)s->work + 0x20 + len);
                            if (strncmp((char *)&s->work->stat, entry->kind->name, len) == 0) {
                                if (entry->name[0] == 0) {
                                    entry->found = 1;
                                } else if (strncmp((char *)entry->name, (char *)s->work + 0x20 + len, suffix_len) == 0) {
                                    entry->found = 1;
                                }
                            }
                        }
                    }
                }
                scratch_flag = 1;
                for (i = 0; i < 127; i++) {
                    entry = &((MemcardCheckEntry *)s->work->buffer)[i];
                    if (entry->used != 0 && entry->found == 0) {
                        scratch_flag = 0;
                    }
                }
                s->file_no++;
                if (scratch_flag) {
                    s->file_no = 127;
                    s->submode_request = MEMCARD_SM_NONE;
                }
                break;
            default: s->submode_request = MEMCARD_SM_HALT; break;
            }
            if (s->submode_request != MEMCARD_SM_ERROR) {
                if (s->file_no == 127 || s->submode_request != MEMCARD_SM_NONE) {
                    if (s->submode_request == MEMCARD_SM_NONE)
                        s->submode_request = MEMCARD_SM_CHECK_END;
                } else if (s->submode == MEMCARD_SM_GET_LIST_NOBAR && s->work->result == 0) {
                    s->work->result = CARDGetStatus(s->chan, s->file_no, (CARDStat *)&s->work->stat);
                    if (s->file_no == 126)
                        s->work->timeout = 0;
                    continue;
                }
            }
            break;
        case MEMCARD_SM_CHECK_END:
            if (s->work->flags & 4) {
                if (!(s->work->flags & 8)) {
                    s->delay_timer = 45;
                    s->work->flags |= 8;
                    scratch_flag = 0;
                } else if (s->delay_timer > 0) {
                    s->delay_timer--;
                    scratch_flag = 0;
                } else {
                    scratch_flag = 1;
                }
                if (scratch_flag) {
                    memcard_last_result = s->work->result;
                    alloc_free_to_heap(__OSCurrHeap, s->work, "memcard.c", MC_LINE(0x3ec));
                    s->work = 0;
                    s->mode = 255;
                    s->submode_request = MEMCARD_SM_NONE;
                    s->submode = MEMCARD_SM_NONE;
                    s->prev_submode = MEMCARD_SM_NONE;
                    s->retry_submode = MEMCARD_SM_NONE;
                    s->detached = 0;
                    s->message_row = -1;
                    s->sub_message_row = -1;
                    s->startBytes = 0;
                    s->prev_progress = 0.0f;
                    s->progress = 0.0f;
                    s->flags &= ~4;
                    memcard_saving_file_name[0] = 0;
                    memcard_succeeded = 1;
                }
            } else if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
                memcard_last_result = s->work->result;
                alloc_free_to_heap(__OSCurrHeap, s->work, "memcard.c", MC_LINE(0x3ec));
                s->work = 0;
                s->mode = 255;
                s->submode_request = MEMCARD_SM_NONE;
                s->submode = MEMCARD_SM_NONE;
                s->prev_submode = MEMCARD_SM_NONE;
                s->retry_submode = MEMCARD_SM_NONE;
                s->detached = 0;
                s->message_row = -1;
                s->sub_message_row = -1;
                s->startBytes = 0;
                s->prev_progress = 0.0f;
                s->progress = 0.0f;
                s->flags &= ~4;
                memcard_saving_file_name[0] = 0;
                memcard_succeeded = 1;
            }
            break;
        }
        break;
    }
    if (s->work != 0)
        memcard_last_result = s->work->result;
}

typedef void (*MemcardChannelFunc)(CardTask *);

#define MC_ALL_PADS pad_any_buttons /* every port's buttons ORed */

static inline void memcard_close_request(CardTask *c) {
    s32 r;
    if (c->workArea != 0) {
        CardWork *d;
        do {
            r = CARDUnmount(c->chan);
        } while (r == -1);
        alloc_free_to_heap(__OSCurrHeap, c->workArea, "memcard.c", MC_LINE(968));
        c->detached = 0;
        c->workArea = 0;
        d = c->work;
        d->serialLo = 0;
        d->serialHi = 0;
    }
    if ((c->work->flags & 0x80) != 0) {
        c->freeBlocks = c->work->freeBytes / 8192;
        c->freeFiles = c->work->freeFiles;
    }
    if ((c->work->flags & 0x20) == 0) {
        alloc_free_to_heap(__OSCurrHeap, c->work->buffer, "memcard.c", MC_LINE(980));
    }
    if (c->mode == 4) {
        if (memcard_buffers_swapped != 0) {
            CardWork *d = c->work;
            MemcardFile *t;
            t = d->buffer;
            d->buffer = d->fileBuffer;
            d->fileBuffer = t;
            memcard_buffers_swapped = 0;
        }
        if (c->work->fileBuffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, c->work->fileBuffer, "memcard.c", MC_LINE(990));
            c->work->fileBuffer = 0;
        }
    }
    alloc_free_to_heap(__OSCurrHeap, c->work, "memcard.c", MC_LINE(1004));
    c->work = 0;
    c->mode = 255;
    c->submode_request = MEMCARD_SM_NONE;
    c->submode = MEMCARD_SM_NONE;
    c->prev_submode = MEMCARD_SM_NONE;
    c->retry_submode = MEMCARD_SM_NONE;
    c->detached = 0;
    c->message_row = -1;
    c->sub_message_row = -1;
    c->startBytes = 0;
    c->prev_progress = 0.0f;
    c->progress = 0.0f;
    c->flags &= ~4;
    memcard_saving_file_name[0] = 0;
}

void memcard_update(void) {
    s32 state;
    s32 i;
    CardTask *card;
    u32 slot;
    CardTask *c;
    s32 sectorSize;
    s32 ready0;
    s32 ready1;
    u32 stick;

    card = memcard_slots;
    for (i = 0; i < 2; i++, card++) {
        card->probe_result = CARDProbeEx(i, 0, &sectorSize);
        if (card->probe_result == 0 && sectorSize != 0x2000) {
            card->probe_result = -127;
        }
        if (card->prev_probe_result != card->probe_result) {
            if (card->prev_probe_result == 0) {
                card->freeBlocks = -1;
                card->freeFiles = -1;
            }
            card->prev_probe_result = card->probe_result;
        }
    }

    /* is a card in slot A / slot B usable (ready or busy)? */
    state = memcard_slots[0].probe_result;
    if (state == 0 || state == -1) {
        ready0 = 1;
    } else {
        ready0 = 0;
    }
    state = memcard_slots[1].probe_result;
    if (state == 0 || state == -1) {
        ready1 = 1;
    } else {
        ready1 = 0;
    }
    if (ready0 == 0 && memcard_last_slot == 0) {
        memcard_last_slot = 5;
    }
    if (ready1 == 0 && memcard_last_slot == 1) {
        memcard_last_slot = 5;
    }

    /* low nibble: d-pad or stick direction, high nibble: A B X Y */
    memcard_pad_pressed = 0;
    if (memcard_pad_port == 255) {
        memcard_pad_pressed = PPC_RLWIMI(memcard_pad_pressed, MC_ALL_PADS.pressed.buttons, 0, 28, 31);
        memcard_pad_pressed = PPC_RLWIMI(memcard_pad_pressed, MC_ALL_PADS.pressed.buttons, 28, 24, 27);
        stick = MC_ALL_PADS.pressed.analog & 0xF;
    } else {
        memcard_pad_pressed = PPC_RLWIMI(memcard_pad_pressed, pad_buttons[memcard_pad_port].pressed.buttons, 0, 28, 31);
        memcard_pad_pressed = PPC_RLWIMI(memcard_pad_pressed, pad_buttons[memcard_pad_port].pressed.buttons, 28, 24, 27);
        stick = pad_buttons[memcard_pad_port].pressed.analog & 0xF;
    }
    if (stick != 0) {
        memcard_pad_pressed = PPC_RLWIMI(memcard_pad_pressed, stick, 0, 28, 31);
    }

    if (memcard_slot_cursor != 255) {
        if (memcard_slot_cursor == 2) {
            if (memcard_last_slot == 0 || memcard_last_slot == 1) {
                memcard_slot_cursor = memcard_last_slot;
            } else {
                memcard_slot_cursor = 0;
            }
            memcard_slot_answer = 0;
            memcard_pending_request.flags &= ~1;
        }
        memcard_update_slot_select();
        if (memcard_slot_cursor != 255) {
            return;
        }
    }

    c = memcard_slots;
    for (slot = 0; slot < 2; slot++, c++) {
        if (c->mode == 255) {
            continue;
        }
        ((MemcardChannelFunc)memcard_mode_update_funcs[c->mode])(c);
        if (c->mode == 254) {
            memcard_close_request(c);
            continue;
        }
        if (c->detached != 0) {
            c->detached = 0;
            if (c->workArea != 0) {
                s32 result;
                do {
                    result = CARDUnmount(c->chan);
                } while (result == -1);
                alloc_free_to_heap(__OSCurrHeap, c->workArea, "memcard.c", MC_LINE(7643));
                c->workArea = 0;
            }
            c->flags &= ~2;
            if (c->submode == MEMCARD_SM_ERROR && !(c->work->flags & 2) && !(c->work->flags & 0x800)) {
                c->retry_submode = MEMCARD_SM_MOUNT;
            } else {
                c->work->result = -123;
                c->submode_request = MEMCARD_SM_ERROR;
                c->retry_submode = MEMCARD_SM_MOUNT;
            }
            c->work->flags &= ~0x400;
            c->work->flags &= ~0x800;
            if (c->mode == 4) {
                if (memcard_buffers_swapped != 0) {
                    MemcardFile *t;
                    CardWork *d = c->work;
                    t = d->buffer;
                    d->buffer = d->fileBuffer;
                    d->fileBuffer = t;
                    memcard_buffers_swapped = 0;
                }
                if (c->work->fileBuffer != 0) {
                    alloc_free_to_heap(__OSCurrHeap, c->work->fileBuffer, "memcard.c", MC_LINE(7670));
                    c->work->fileBuffer = 0;
                }
                memcard_clear_file_list(slot);
            }
        }
        if (c->work != 0 && c->work->timeout != 0) {
            if (c->prev_progress == c->progress) {
                c->work->timeout--;
            }
            c->prev_progress = c->progress;
            if (c->work->timeout == 0) {
                c->work->result = -5;
                c->submode_request = MEMCARD_SM_ERROR;
                c->flags &= ~2;
            }
        }
        if (c->submode_request != MEMCARD_SM_NONE) {
            c->prev_submode = c->submode;
            c->submode = c->submode_request;
            c->submode_request = MEMCARD_SM_NONE;
            ((MemcardChannelFunc)memcard_submode_enter_funcs[c->submode])(c);
        }
        if (c->submode != MEMCARD_SM_NONE) {
            ((MemcardChannelFunc)memcard_submode_update_funcs[c->submode])(c);
        }
        if (c->mode == 254) {
            memcard_close_request(c);
        }
    }
}


void memcard_replace_text(char *destination, void *text, const char *placeholder, const char *replacement) {
    char buffer[0x400];
    char *match;
    unsigned int placeholder_length;
    unsigned int prefix_length;

    strcpy((void *)buffer, (void *)text);
    match = strstr((const char *)buffer, (const char *)placeholder);
    if (match == 0) {
        strcpy((void *)destination, (void *)buffer);
    } else {
        placeholder_length = ((unsigned int)strlen((void *)placeholder));
        if (match != buffer) {
            prefix_length = (unsigned int)(match - buffer);
            strncpy((void *)destination, (void *)buffer, prefix_length);
            destination[prefix_length] = 0;
        } else {
            destination[0] = 0;
        }
        strcat((void *)destination, (void *)replacement);
        strcat((void *)destination, (void *)(match + placeholder_length));
    }
}

/* a message table row: one string per language */

/* FILE-SCOPE */
/* a black-to-white pulse (color_pulse_at_frame), fast or slow; defined here so its colours land at .rodata 0x4CD4,
 * where memcard_draw_slot_select and memcard_draw_format_query read the same pairs */

static GXColor memcard_pulse_black_white(s32 fast) {
    if (fast) {
        GXColor from = {0x00, 0x00, 0x00, 0x00};
        GXColor to = {0xFF, 0xFF, 0xFF, 0x00};
        return color_pulse_at_frame(from, to, 10.0f, memcard_draw_count);
    } else {
        GXColor from = {0x00, 0x00, 0x00, 0x00};
        GXColor to = {0xFF, 0xFF, 0xFF, 0x00};
        return color_pulse_at_frame(from, to, 1.0f, memcard_draw_count);
    }
}

void memcard_draw_slot_select(void) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;
    GXColor pulse;

    color = color_pulse_at_frame(from, to, 1.0f, memcard_draw_count);
    font_reset();
    font_set_type(0x2A);
    font_set_align(9);
    font_set_z(0.0010000000474974513f);
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    font_disable_shadow();
    font_set_scale(0.800000011920929f, 0.800000011920929f);
    font_set_spacing(-1.0f, 8.0f);
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(0x80000000);
#if VERSION != VERSION_JPN
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
#endif
    }
    font_set_pos(320.0f, 152.0f);
    font_print((void *)memcard_captions[MC_RAW(28)][main_language]);
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    pulse = memcard_pulse_black_white(PPC_RLWNM(memcard_pending_request.flags, 0, 31, 31));
    font_set_pos(288.0f, 280.0f);
    font_set_align(10);
    if (memcard_slot_cursor == 0) {
        font_begin_highlight_bounds();
        font_set_color(pulse);
        font_printf("%s", memcard_captions[MC_RAW(37)][main_language]);
        font_draw_highlight(color, VERSION_SELECT(0.10500000417232513f, 0.10500000417232513f, 0.095f), 10.0f);
    } else {
        {
            GXColor grey = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey);
        }
        {
            GXColor black = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black);
        }
        font_printf("%s", memcard_captions[MC_RAW(37)][main_language]);
    }
    font_set_pos(352.0f, 280.0f);
    font_set_align(8);
    if (memcard_slot_cursor == 0) {
        {
            GXColor grey = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey);
        }
        {
            GXColor black = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black);
        }
        font_printf("%s", memcard_captions[MC_RAW(38)][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color(pulse);
        font_printf("%s", memcard_captions[MC_RAW(38)][main_language]);
        font_draw_highlight(color, VERSION_SELECT(0.10500000417232513f, 0.10500000417232513f, 0.095f), 10.0f);
    }
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    {
        GXColor black = {0x00, 0x00, 0x00, 0x00};
        font_set_add_color(black);
    }
    font_set_align(9);
    font_enable_shadow();
    font_set_pos(320.0f, 350.0f);
    font_set_alpha(0.009999999776482582f);
    font_print((void *)("A"));
    font_reset();
}


/* VIEWS */
/* a message table row: one string per language */

/* FILE-SCOPE */
/* a black-to-white pulse (color_pulse_at_frame), fast or slow; defined here so its colours land at .rodata 0x4CD4,
 * where memcard_draw_slot_select and memcard_draw_format_query read the same pairs */

void memcard_draw_format_query(void) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;
    GXColor pulse;
    CardTask *card;
    char buf[0x400];

    color = color_pulse_at_frame(from, to, 1.0f, memcard_draw_count);
    /* memcard_slots holds two 0xA0-byte records; the first is used if its submode is 5 (format query), else the second */
    card = memcard_slots[0].submode == MEMCARD_SM_FORMAT_QUERY ? &memcard_slots[0] : &memcard_slots[1];
    font_reset();
    font_set_type(0x2A);
    font_set_align(9);
    font_set_z(0.001f);
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    font_disable_shadow();
    font_set_scale(0.8f, 0.8f);
    font_set_spacing(-1.0f, 8.0f);
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(0x80000000);
#if VERSION != VERSION_JPN
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
#endif
    }
    font_set_pos(320.0f, 198.0f);
    memcard_replace_text((void *)buf, (void *)memcard_captions[MC_RAW(35)][main_language], (void *)("SLOT"),
               (void *)(card->chan == 0 ? memcard_captions[MC_RAW(37)][main_language]
                                : memcard_captions[MC_RAW(38)][main_language]));
#if VERSION != VERSION_JPN
    memcard_replace_text((void *)buf, (void *)buf, (void *)("SLOT"),
               (void *)(card->chan == 0 ? memcard_captions[MC_RAW(37)][main_language]
                                : memcard_captions[MC_RAW(38)][main_language]));
#endif
    font_print((void *)buf);
    pulse = memcard_pulse_black_white(card->flags);
    font_set_pos(288.0f, 298.0f);
    font_set_align(10);
    if (card->work->selection == 0) {
        font_begin_highlight_bounds();
        font_set_color(pulse);
        font_printf("%s", memcard_captions[MC_RAW(39)][main_language]);
        font_draw_highlight(color, 0.095f, 10.0f);
    } else {
        {
            GXColor grey = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey);
        }
        {
            GXColor black = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black);
        }
        font_printf("%s", memcard_captions[MC_RAW(39)][main_language]);
    }
    font_set_pos(352.0f, 298.0f);
    font_set_align(8);
    if (card->work->selection == 0) {
        {
            GXColor grey = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey);
        }
        {
            GXColor black = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black);
        }
        font_printf("%s", memcard_captions[MC_RAW(40)][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color(pulse);
        font_printf("%s", memcard_captions[MC_RAW(40)][main_language]);
        font_draw_highlight(color, 0.095f, 10.0f);
    }
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    {
        GXColor black = {0x00, 0x00, 0x00, 0x00};
        font_set_add_color(black);
    }
    font_set_align(9);
    font_enable_shadow();
    font_set_pos(320.0f, 350.0f);
    font_set_alpha(0.01f);
    font_print((void *)("A"));
    font_reset();
}


/* VIEWS */
/* a message table row: one string per language */

/* FILE-SCOPE */
/* a black-to-white pulse (color_pulse_at_frame), fast or slow; defined here so its colours land at .rodata 0x4CD4,
 * where memcard_draw_slot_select and memcard_draw_format_query read the same pairs */

void memcard_draw_overwrite_query(void) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;
    GXColor pulse;
    CardTask *card;
    char buf[0x400];

    color = color_pulse_at_frame(from, to, 1.0f, memcard_draw_count);
    /* memcard_slots holds two 0xA0-byte records; the second is used unless the first's unk_4 is 11 */
    card = memcard_slots[0].submode == MEMCARD_SM_OVERWRITE_QUERY ? &memcard_slots[0] : &memcard_slots[1];
    font_reset();
    font_set_type(0x2A);
    font_set_align(9);
    font_set_z(0.001f);
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    font_disable_shadow();
    font_set_scale(0.8f, 0.8f);
    font_set_spacing(-1.0f, 8.0f);
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(0x80000000);
#if VERSION != VERSION_JPN
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
#endif
    }
    font_set_pos(320.0f, 192.0f);
    if (card->work->file_type == 4) {
        memcard_replace_text((void *)buf, (void *)memcard_captions[MC_ID(105)][main_language], (void *)("SLOT"),
                   (void *)(card->chan == 0 ? memcard_captions[MC_RAW(37)][main_language]
                                    : memcard_captions[MC_RAW(38)][main_language]));
#if VERSION != VERSION_JPN
        memcard_replace_text((void *)buf, (void *)buf, (void *)("SLOT"),
                   (void *)(card->chan == 0 ? memcard_captions[MC_RAW(37)][main_language]
                                    : memcard_captions[MC_RAW(38)][main_language]));
#endif
    } else {
        memcard_replace_text((void *)buf, (void *)memcard_captions[MC_RAW(46)][main_language], (void *)("SLOT"),
                   (void *)(card->chan == 0 ? memcard_captions[MC_RAW(37)][main_language]
                                    : memcard_captions[MC_RAW(38)][main_language]));
#if VERSION != VERSION_JPN
        memcard_replace_text((void *)buf, (void *)buf, (void *)("SLOT"),
                   (void *)(card->chan == 0 ? memcard_captions[MC_RAW(37)][main_language]
                                    : memcard_captions[MC_RAW(38)][main_language]));
#endif
    }
    memcard_replace_text((void *)buf, (void *)buf, (void *)("FILE"),
               (void *)(memcard_captions[card->work->kind->caption][main_language]));
    font_print((void *)buf);
    pulse = memcard_pulse_black_white(card->flags);
    font_set_pos(288.0f, 280.0f);
    font_set_align(10);
    if (card->work->selection == 0) {
        font_begin_highlight_bounds();
        font_set_color(pulse);
        font_printf("%s", memcard_captions[MC_RAW(39)][main_language]);
        font_draw_highlight(color, 0.095f, 10.0f);
    } else {
        {
            GXColor grey = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey);
        }
        {
            GXColor black = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black);
        }
        font_printf("%s", memcard_captions[MC_RAW(39)][main_language]);
    }
    font_set_pos(352.0f, 280.0f);
    font_set_align(8);
    if (card->work->selection == 0) {
        {
            GXColor grey = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey);
        }
        {
            GXColor black = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black);
        }
        font_printf("%s", memcard_captions[MC_RAW(40)][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color(pulse);
        font_printf("%s", memcard_captions[MC_RAW(40)][main_language]);
        font_draw_highlight(color, 0.095f, 10.0f);
    }
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    {
        GXColor black = {0x00, 0x00, 0x00, 0x00};
        font_set_add_color(black);
    }
    font_set_align(9);
    font_enable_shadow();
    font_set_pos(320.0f, 350.0f);
    font_set_alpha(0.01f);
    font_print((void *)("A"));
    font_reset();
}


void memcard_skew_callback(const FontDrawPacket *packet, FontVertex *vertex) {
    f32 value = vertex[0].x;
    f32 increment = packet->vertex_callback_param;
    value += increment;
    vertex[0].x = value;
    value = vertex[1].x;
    value += increment;
    vertex[1].x = value;
}

/* VIEWS */

/* a message table row: one string per language */

/* FILE-SCOPE */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void memcard_draw_access_progress(void) {
    CardTask *slot;
    f32 center_x = 320.0f;
    s32 msg;
    f32 progress;
    f32 phase1;
    f32 phase2;
    f32 phase3;
    FontDrawPacket packet;

    slot = (memcard_slots[0].flags & 2) ? &memcard_slots[0] : &memcard_slots[1];
    if (slot->mode == 4) {
        msg = MC_RAW(0x44);
    } else if (slot->mode == 6) {
        msg = MC_RAW(0x45);
    } else {
        switch (slot->submode) {
        case MEMCARD_SM_FORMAT:
            msg = MC_RAW(0x42);
            break;
        case MEMCARD_SM_SAVE_TMP:
        case MEMCARD_SM_SAVE_SECTOR_TMP:
        case MEMCARD_SM_SAVE_HEADER_TMP:
            msg = MC_RAW(0x43);
            break;
        case MEMCARD_SM_GET_LIST:
            msg = MC_RAW(0x44);
            break;
        default:
            msg = MC_RAW(0x43);
            break;
        }
    }
    font_reset();
    font_set_type(0x2A);
    font_set_align(9);
    font_set_z(1e-7f);
    font_disable_shadow();
    font_set_scale(0.8f, 0.8f);
    font_set_spacing(-1.0f, 8.0f);
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(0x80000000);
#if VERSION != VERSION_JPN
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
#endif
    }
    progress = slot->progress;
    if (slot->mode == 0 || slot->mode == 1) {
        progress = 1.8 * progress;
        progress = CLAMP(progress, 0.0, 1.0);
    }
    if (slot->mode == 4) {
        progress = 1.3 * progress;
        progress = CLAMP(progress, 0.0, 1.0);
    }
    phase1 = CLAMP(progress / 0.5, 0.0, 1.0);
    phase2 = CLAMP((progress - 0.5) / 0.2, 0.0, 1.0);
    phase3 = CLAMP((progress - 0.7) / 0.3, 0.0, 1.0);
    if (phase1 < 0.5f) {
        memcard_progress_sounds = 0;
    }
    if (phase1 >= 1.0f && !(memcard_progress_sounds & 1)) {
        sound_se_play_always(0xA9010300);
        memcard_progress_sounds |= 1;
    }
    if (phase2 >= 1.0f && !(memcard_progress_sounds & 2)) {
        sound_se_play_always(0xA9010300);
        memcard_progress_sounds |= 2;
    }
    if (phase3 >= 1.0f && !(memcard_progress_sounds & 4)) {
        sound_se_play_always(0xA9010300);
        memcard_progress_sounds |= 4;
    }
    if (phase3 < 1.0f) {
        if ((game_total_frame_count & 63) < 48) {
            font_reset();
            font_disable_shadow();
            font_set_type(5);
            font_enable_flags(0x80000000);
            font_set_vertex_callback(memcard_skew_callback);
            font_set_vertex_callback_param(4.0f);
            font_set_space_scale(0.5f);
            font_set_align(9);
            font_set_pos(center_x, 225.0f);
            font_set_z(0.09f);
            {
                GXColor color = {0xF0, 0xF0, 0xF0, 0x00};
                font_set_color(color);
            }
            font_printf(memcard_captions[msg][main_language]);
        }
        memcard_access_fade_timer = 0;
    } else {
        f32 alpha;
        if (++memcard_access_fade_timer == 10) {
            sound_se_play_always(0xA9010B00);
        }
        alpha = CLAMP(memcard_access_fade_timer / 10.0f, 0.0f, 1.0f);
        font_reset();
        font_disable_shadow();
        font_set_type(5);
        font_enable_flags(0x80000000);
        font_set_vertex_callback(memcard_skew_callback);
        font_set_vertex_callback_param(4.0f);
        font_set_space_scale(0.5f);
        font_set_align(9);
        font_set_pos(center_x, 225.0f);
        alpha *= alpha;
        font_set_alpha(alpha);
        font_set_z(0.09f);
        {
            GXColor color = {0x90, 0x90, 0xFF, 0x00};
            font_set_color(color);
        }
        font_set_scale(1.0f, alpha);
#if VERSION == VERSION_PAL
        font_printf(memcard_captions[MC_RAW(118)][main_language]);
#else
        font_printf("ACCESS COMPLETE");
#endif
        font_set_scale(1.0f, 1.0f);
    }

    /* phase 1 */
    font_reset();
    font_disable_shadow();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback(memcard_skew_callback);
    font_set_vertex_callback_param(4.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_scale(0.7f, 0.7f);
    font_set_z(0.09f);
    {
        GXColor color = {0xFF, 0xFF, 0x60, 0x00};
        font_set_color(color);
    }
    font_set_pos(center_x - 125.0 - 45.0, 310.0f);
    font_printf("PHASE1");
    packet = sprite_default_packet;
    packet.image = 11;
    packet.x = center_x;
    packet.y = 310.0f;
    packet.flags = 10;
    packet.z = 0.09f;
    sprite_draw_nine_slice((void *)&packet, 258.0f, 17.0f, 8.0f, 8.0f);
    packet = sprite_default_packet;
    packet.image = 16;
    packet.x = center_x - 125.0;
    packet.y = 310.0f;
    packet.flags = 9;
    packet.scale_x = 15.625f * phase1;
    packet.scale_y = 0.5625f;
    packet.z = 0.09f;
    SprToBuf(&packet);
    font_reset();
    font_disable_shadow();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback(memcard_skew_callback);
    font_set_vertex_callback_param(4.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    {
        GXColor color = {0xFF, 0xFF, 0x60, 0x00};
        font_set_color(color);
    }
    font_set_pos(center_x + 125.0 + 40.0, 310.0f);
    if (phase1 == 0.0f) {
        {
            GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(color);
        }
        font_printf("WAIT");
    } else if (phase1 < 1.0f) {
        {
            GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(color);
        }
        font_printf("NOW");
    } else {
        {
            GXColor color = {0xFF, 0xA0, 0xA0, 0x00};
            font_set_color(color);
        }
        font_printf("OK");
    }

    /* phase 2 */
    font_reset();
    font_disable_shadow();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback(memcard_skew_callback);
    font_set_vertex_callback_param(4.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_scale(0.7f, 0.7f);
    font_set_z(0.09f);
    {
        GXColor color = {0xFF, 0xFF, 0x60, 0x00};
        font_set_color(color);
    }
    font_set_pos(center_x - 125.0 - 45.0, 340.0f);
    font_printf("PHASE2");
    packet = sprite_default_packet;
    packet.image = 11;
    packet.x = center_x;
    packet.y = 340.0f;
    packet.flags = 10;
    packet.z = 0.09f;
    sprite_draw_nine_slice((void *)&packet, 258.0f, 17.0f, 8.0f, 8.0f);
    packet = sprite_default_packet;
    packet.image = 16;
    packet.x = center_x - 125.0;
    packet.y = 340.0f;
    packet.flags = 9;
    packet.scale_x = 15.625f * phase2;
    packet.scale_y = 0.5625f;
    packet.z = 0.09f;
    SprToBuf(&packet);
    font_reset();
    font_disable_shadow();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback(memcard_skew_callback);
    font_set_vertex_callback_param(4.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    {
        GXColor color = {0xFF, 0xFF, 0x60, 0x00};
        font_set_color(color);
    }
    font_set_pos(center_x + 125.0 + 40.0, 340.0f);
    if (phase2 == 0.0f) {
        {
            GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(color);
        }
        font_printf("WAIT");
    } else if (phase2 < 1.0f) {
        {
            GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(color);
        }
        font_printf("NOW");
    } else {
        {
            GXColor color = {0xFF, 0xA0, 0xA0, 0x00};
            font_set_color(color);
        }
        font_printf("OK");
    }

    /* phase 3 */
    font_reset();
    font_disable_shadow();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback(memcard_skew_callback);
    font_set_vertex_callback_param(4.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_scale(0.7f, 0.7f);
    font_set_z(0.09f);
    {
        GXColor color = {0xFF, 0xFF, 0x60, 0x00};
        font_set_color(color);
    }
    font_set_pos(center_x - 125.0 - 45.0, 370.0f);
    font_printf("PHASE3");
    packet = sprite_default_packet;
    packet.image = 11;
    packet.x = center_x;
    packet.y = 370.0f;
    packet.flags = 10;
    packet.z = 0.09f;
    sprite_draw_nine_slice((void *)&packet, 258.0f, 17.0f, 8.0f, 8.0f);
    packet = sprite_default_packet;
    packet.image = 16;
    packet.x = center_x - 125.0;
    packet.y = 370.0f;
    packet.flags = 9;
    packet.scale_x = 15.625f * phase3;
    packet.scale_y = 0.5625f;
    packet.z = 0.09f;
    SprToBuf(&packet);
    font_reset();
    font_disable_shadow();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback(memcard_skew_callback);
    font_set_vertex_callback_param(4.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    font_set_pos(center_x + 125.0 + 40.0, 370.0f);
    if (phase3 == 0.0f) {
        {
            GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(color);
        }
        font_printf("WAIT");
    } else if (phase3 < 1.0f) {
        {
            GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(color);
        }
        font_printf("NOW");
    } else {
        {
            GXColor color = {0xFF, 0xA0, 0xA0, 0x00};
            font_set_color(color);
        }
        font_printf("OK");
    }
    font_set_scale(10.416667f, 1.0f);
    font_set_pos(center_x, 380.0f);
    font_set_alpha(0.01f);
    font_printf("A");
}


#undef CLAMP

/* VIEWS */
#define memcard_pending_request (*(u8 (*)[0xA1])&memcard_pending_request)
/* FILE-SCOPE */ typedef char *MemcardCaptionRow[6];

/* Tint colour for the overlay text: pool colour with full alpha. */

static inline GXColor memcard_make_opaque_color(u32 rgb) {
GXColor c;
*(u32 *)&c = rgb;
c.a = 0xff;
return c;
}

#define draw_tint(rgb, scale) do { GXColor tint; *(u32 *)&tint = (rgb); tint.a = 0xff; font_draw_window(tint, (scale)); } while (0)

#define SLOT_TEXT_A (((MemcardSlotCaptions *)((char **)memcard_captions + main_language))->slot_a)

#define SLOT_TEXT_B (((MemcardSlotCaptions *)((char **)memcard_captions + main_language))->slot_b)

static inline const char *memcard_get_slot_a_caption(void) {
    return (const char *)memcard_captions[MC_RAW(0x25)][main_language];
}

static inline const char *memcard_get_slot_b_caption(void) {
    return (const char *)memcard_captions[MC_RAW(0x26)][main_language];
}

#undef SLOT_TEXT_A

#undef SLOT_TEXT_B

#define SLOT_TEXT_A memcard_get_slot_a_caption()

#define SLOT_TEXT_B memcard_get_slot_b_caption()

#undef draw_tint

#define draw_tint(rgb, scale) font_draw_window(memcard_make_opaque_color(rgb), scale)

/* Nonzero when an inserted card can show its message (memcard_draw checks it before each text block). */
static inline s32 memcard_is_request_running(CardTask *cards) {
    s32 running = 0;
    u8 busy = memcard_get_busy_slots();
    if (busy & 1) { if (memcard_slots[0].mode == 2) { if (!(cards[0].flags & 8) && !(cards[0].flags & 4)) { running |= 1; } } else if (!(cards[0].flags & 4)) { running |= 1; } }
    if (busy & 2) { if (memcard_slots[1].mode == 2) { if (!(cards[1].flags & 8) && !(cards[1].flags & 4)) { running |= 1; } } else if (!(cards[1].flags & 4)) { running |= 1; } }
    return running;
}
void memcard_draw(void) {
static const GXColor slot_select_white = {0xFF, 0xFF, 0xFF, 0x00}; /* .rodata 4E70 */
static const GXColor busy_text_white = {0xFF, 0xFF, 0xFF, 0x00}; /* .rodata 4E74 */
static const GXColor format_query_white = {0xFF, 0xFF, 0xFF, 0x00}; /* .rodata 4E78 */
static const GXColor overwrite_query_white = {0xFF, 0xFF, 0xFF, 0x00}; /* .rodata 4E7C */
static const GXColor access_progress_white = {0xFF, 0xFF, 0xFF, 0x00}; /* .rodata 4E80 */
static const GXColor card_mask_text_white = {0xFF, 0xFF, 0xFF, 0x00}; /* .rodata 4E84 */
static const GXColor final_window_white = {0xFF, 0xFF, 0xFF, 0x00}; /* .rodata 4E88 */

char buf[0x400];
char line[0x400];
char free_num_text[0x10];
char required_num_text[0x10];
s32 ids[2];
s32 subs[2];
s32 names[2];
GXColor color;
u32 cardmask;
s32 nameidx;
u32 busy;
u32 bits;
s32 title;
s32 flag;
f32 t;
u8 idx;
s32 running;
u32 status0, status1;
if (mode_current == MD_STORY) {
if (memcard_get_busy_slots() != 0) {
sprite_draw_buffer();
}
}
memcard_draw_count ++;
font_begin_text_bounds();
font_set_furigana_markup(1);
font_set_furigana_offset_y(1.5f );
idx = memcard_last_slot ;
if (idx != 5 && memcard_slots [idx].work != 0) {
u32 flags = memcard_slots [idx].work->flags;
if (flags & 0x2000) {
u8 st = memcard_slots [idx].submode;
if (st != 1 && st != 5 && st != 2) {
sprite_set_offset(0, 0);
sprite_set_alpha_scale(1.0f );
return;
}
}
if ((flags & 0x8000) && memcard_slots [idx].submode == MEMCARD_SM_ERROR) {
sprite_set_offset(0, 0);
sprite_set_alpha_scale(1.0f );
return;
}
}
if (memcard_slot_cursor != 0xff && memcard_slot_cursor != 2) {
if ((memcard_slot_select_slide_timer) <= 10) { if ((memcard_slot_select_slide_timer) == 0) { sound_se_play_always(0xA9010600); } t = (f32)(memcard_slot_select_slide_timer) / 10.0f; sprite_set_offset((s32)(320.0f * (1.0f - t) * (1.0f - t)), 0); sprite_set_alpha_scale(t * t); } else { sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f); } (memcard_slot_select_slide_timer)++ ;
memcard_draw_slot_select();
color = slot_select_white ;
color.a = 0xff;
font_draw_window(color, 40.0f );
sprite_set_offset(0, 0);
sprite_set_alpha_scale(1.0f );
return;
}
memcard_slot_select_slide_timer = 0;
running = memcard_is_request_running(memcard_slots);
if (running != 0) {
font_reset(); font_set_type(0x2a); font_set_align(9); font_set_color((busy_text_white)); font_set_z(0.0000001f); font_disable_shadow(); font_set_scale(0.8f, 0.8f); font_set_spacing(-1.0f, 8.0f); if (main_language != LANGUAGE_JAPANESE) { font_enable_flags(0x80000000);
#if VERSION != VERSION_JPN
font_set_space_scale(0.5f); font_set_spacing(-1.0f, 4.0f);
#endif
} ;
flag = 0;
nameidx = MC_RAW(0x4f);
busy = memcard_get_busy_slots();
if (busy & 1) {
if (memcard_slots [0].mode == 2) {
switch (memcard_slots [0].submode) {
case MEMCARD_SM_FORMAT_QUERY:
case MEMCARD_SM_FORMAT:
case MEMCARD_SM_FORMAT_END:
break;
default:
flag = 1;
break;
}
}
if (memcard_slots [0].work != 0) {
nameidx = memcard_slots [0].work->kind->caption;
}
} else if (busy & 2) {
if (memcard_slots [1].mode == 2) {
switch (memcard_slots [0].submode) {
case MEMCARD_SM_FORMAT_QUERY:
case MEMCARD_SM_FORMAT:
case MEMCARD_SM_FORMAT_END:
break;
default:
flag = 1;
break;
}
}
if (memcard_slots [1].work != 0) {
nameidx = memcard_slots [1].work->kind->caption;
}
}
title = MC_RAW(0x47);
if (flag) {
title = MC_RAW(0x46);
}
busy = memcard_get_busy_slots();
if (busy & 1) {
if (memcard_slots [0].work->file_type == 4 && memcard_slots [0].mode == 0 && memcard_slots [0].submode == MEMCARD_SM_OVERWRITE_QUERY) {
title = -1;
}
} else if (busy & 2) {
if (memcard_slots [1].work->file_type == 4 && memcard_slots [1].mode == 0 && memcard_slots [1].submode == MEMCARD_SM_OVERWRITE_QUERY) {
title = -1;
}
}
if (title != -1) {
memcard_replace_text((void *)buf, (void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [title][main_language]), (void *)((char *)(((u8 *)"FILE"))), (void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [nameidx][main_language]));
#if VERSION != VERSION_JPN
if (busy & 1) {
memcard_replace_text((void *)buf, (void *)buf, (void *)((char *)(((u8 *)"SLOT"))), (void *)SLOT_TEXT_A);
} else if (busy & 2) {
memcard_replace_text((void *)buf, (void *)buf, (void *)((char *)(((u8 *)"SLOT"))), (void *)SLOT_TEXT_B);
}
#endif
} else {
buf[0] = 0;
}
}
if ((status0 = memcard_slots[0].submode) == MEMCARD_SM_FORMAT_QUERY || (status1 = memcard_slots[1].submode) == MEMCARD_SM_FORMAT_QUERY) {
if ((memcard_format_query_slide_timer) <= 10) { if ((memcard_format_query_slide_timer) == 0) { sound_se_play_always(0xA9010600); } t = (f32)(memcard_format_query_slide_timer) / 10.0f; sprite_set_offset((s32)(320.0f * (1.0f - t) * (1.0f - t)), 0); sprite_set_alpha_scale(t * t); } else { sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f); } (memcard_format_query_slide_timer)++ ;
running = memcard_is_request_running(memcard_slots);
if (running != 0) {
font_set_pos(320.0f , 120.0f );
font_print((void *)buf);
}
memcard_draw_format_query(); color = format_query_white; color.a = 0xff; font_draw_window(color, 40.0f); sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f) ;
return;
}
memcard_format_query_slide_timer = 0;
if (status0 == MEMCARD_SM_OVERWRITE_QUERY || status1 == MEMCARD_SM_OVERWRITE_QUERY) {
if ((memcard_overwrite_query_slide_timer) <= 10) { if ((memcard_overwrite_query_slide_timer) == 0) { sound_se_play_always(0xA9010600); } t = (f32)(memcard_overwrite_query_slide_timer) / 10.0f; sprite_set_offset((s32)(320.0f * (1.0f - t) * (1.0f - t)), 0); sprite_set_alpha_scale(t * t); } else { sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f); } (memcard_overwrite_query_slide_timer)++ ;
running = memcard_is_request_running(memcard_slots);
if (running != 0) {
CardTask *cur = (memcard_slots[0].submode == MEMCARD_SM_OVERWRITE_QUERY) ? &memcard_slots [0] : &memcard_slots [1];
if (cur->work->file_type == 4) {
font_set_pos(320.0f , 120.0f );
font_set_alpha(0.0001f );
font_print((void *)((char *)(((u8 *)"A"))));
font_set_alpha(1.0f );
font_set_pos(320.0f , 180.0f );
font_print((void *)buf);
} else {
font_set_pos(320.0f , 120.0f );
font_print((void *)buf);
}
}
memcard_draw_overwrite_query(); color = overwrite_query_white; color.a = 0xff; font_draw_window(color, 40.0f); sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f) ;
return;
}
memcard_overwrite_query_slide_timer = 0;
if ((memcard_slots[0].flags | memcard_slots[1].flags) & 2) {
if ((memcard_access_slide_timer[0]) <= 10) { if ((memcard_access_slide_timer[0]) == 0) { sound_se_play_always(0xA9010600); } t = (f32)(memcard_access_slide_timer[0]) / 10.0f; sprite_set_offset((s32)(320.0f * (1.0f - t) * (1.0f - t)), 0); sprite_set_alpha_scale(t * t); } else { sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f); } (memcard_access_slide_timer[0])++ ;
running = memcard_is_request_running(memcard_slots);
if (running != 0) {
font_set_pos(320.0f , 120.0f );
font_print((void *)buf);
}
memcard_draw_access_progress(); color = access_progress_white; color.a = 0xff; font_draw_window(color, 40.0f); sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f) ;
return;
}
memcard_access_slide_timer[0] = 0;
cardmask = 0;
bits = 0;
ids[0] = -1;
ids[1] = -1;
if (memcard_slots[0].message_row != -1) {
CardWork *w = memcard_slots[0].work;
cardmask |= 1;
ids[0] = memcard_slots[0].message_row;
subs[0] = memcard_slots[0].sub_message_row;
names[0] = w->kind->caption;
bits |= w->flags;
}
if (memcard_slots [1].message_row != -1) {
CardWork *w = memcard_slots [1].work;
cardmask |= 2;
ids[1] = memcard_slots [1].message_row;
subs[1] = memcard_slots [1].sub_message_row;
names[1] = w->kind->caption;
bits |= w->flags;
}
if (memcard_shown_message_rows [0] != ids[0]) {
memcard_message_slide_timer = 0;
}
if (memcard_shown_message_rows [1] != ids[1]) {
memcard_message_slide_timer = 0;
}
memcard_shown_message_rows [0] = ids[0];
memcard_shown_message_rows [1] = ids[1];
if ((memcard_message_slide_timer) <= 10) { if ((memcard_message_slide_timer) == 0) { sound_se_play_always(0xA9010600); } t = (f32)(memcard_message_slide_timer) / 10.0f; sprite_set_offset((s32)(320.0f * (1.0f - t) * (1.0f - t)), 0); sprite_set_alpha_scale(t * t); } else { sprite_set_offset(0, 0); sprite_set_alpha_scale(1.0f); } (memcard_message_slide_timer)++ ;
running = memcard_is_request_running(memcard_slots);
if (running != 0) {
font_set_pos(320.0f , 120.0f );
font_print((void *)buf);
}
if (cardmask != 0) {
font_reset(); font_set_type(0x2a); font_set_align(9); font_set_color((card_mask_text_white)); font_set_z(0.0000001f); font_disable_shadow(); font_set_scale(0.8f, 0.8f); font_set_spacing(-1.0f, 8.0f); if (main_language != LANGUAGE_JAPANESE) { font_enable_flags(0x80000000);
#if VERSION != VERSION_JPN
font_set_space_scale(0.5f); font_set_spacing(-1.0f, 4.0f);
#endif
} ;
if (cardmask < 3) {
if (ids[cardmask - 1] == MC_RAW(0x2a) || ids[cardmask - 1] == MC_RAW(0x2c)) {
font_set_scale(0.7f , 0.7f );
}
memcard_replace_text((void *)line, (void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [ids[cardmask - 1]][main_language]), (void *)((char *)(((u8 *)"SLOT"))),
(void *)((cardmask - 1 == 0) ? SLOT_TEXT_A : SLOT_TEXT_B));
#if VERSION != VERSION_JPN
memcard_replace_text((void *)line, (void *)line, (void *)((char *)(((u8 *)"SLOT"))),
(void *)((cardmask - 1 == 0) ? SLOT_TEXT_A : SLOT_TEXT_B));
#endif
memcard_replace_text((void *)line, (void *)line, (void *)((char *)(((u8 *)"FILE"))), (void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [names[cardmask - 1]][main_language]));
if (memcard_slots [cardmask - 1].work != 0) {
sprintf((void *)free_num_text, (void *)((char *)(((u8 *)"%d"))), memcard_slots [cardmask - 1].work->freeBytes / 0x2000);
memcard_replace_text((void *)line, (void *)line, (void *)((char *)(((u8 *)"FREE"))), (void *)free_num_text);
} else {
sprintf((void *)free_num_text, (void *)((char *)(((u8 *)"%d"))), memcard_slots [cardmask - 1].freeBlocks);
memcard_replace_text((void *)line, (void *)line, (void *)((char *)(((u8 *)"FREE"))), (void *)free_num_text);
}
if (memcard_slots [cardmask - 1].work != 0) {
sprintf((void *)required_num_text, (void *)((char *)(((u8 *)"%d"))), memcard_slots [cardmask - 1].work->size >> 13);
memcard_replace_text((void *)line, (void *)line, (void *)((char *)(((u8 *)"REQUIRED"))), (void *)required_num_text);
}
if (bits & 4) {
font_set_pos(320.0f , 240.0f );
font_print((void *)line);
} else if (ids[cardmask - 1] == MC_RAW(0x2a) || ids[cardmask - 1] == MC_RAW(0x2c)) {
font_set_pos(320.0f , 220.0f );
font_print((void *)line);
font_set_pos(320.0f , 370.0f );
if (subs[cardmask - 1] != -1) {
font_print((void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [subs[cardmask - 1]][main_language]));
}
} else {
font_get_line_count(line);
font_set_pos(320.0f , 190.0f );
font_print((void *)line);
font_set_pos(320.0f , 340.0f );
if (subs[cardmask - 1] != -1) {
font_print((void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [subs[cardmask - 1]][main_language]));
}
}
} else {
CardWork *w;
font_set_pos(320.0f , 120.0f );
font_print((void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [ids[0]][main_language]));
w = memcard_slots [cardmask - 1].work;
if (!(w->flags & 4)) {
font_set_pos(320.0f , 200.0f );
if (subs[0] != -1) {
font_print((void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [subs[0]][main_language]));
}
}
font_set_pos(320.0f , 280.0f );
font_print((void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [ids[1]][main_language]));
w = memcard_slots [cardmask - 1].work;
if (!(w->flags & 4)) {
font_set_pos(320.0f , 360.0f );
if (subs[1] != -1) {
font_print((void *)(((MemcardCaptionRow *)(((u8 *)memcard_captions))) [subs[1]][main_language]));
}
}
}
font_reset();
}
color = final_window_white; color.a = 0xff; font_draw_window(color, 40.0f);
font_set_furigana_markup(0);
font_set_furigana_offset_y(0.0f );
sprite_set_offset(0, 0);
sprite_set_alpha_scale(1.0f );
}

u8 memcard_get_busy_slots(void) {
    u8 result = 0;

    if (memcard_slots[0].mode != 0xff) {
        result |= 1;
    }
    if (memcard_slots[1].mode != 0xff) {
        result |= 2;
    }
    if (memcard_pending_request[2] != 0xff) {
        result |= 4;
    }

    return result;
}

u32 memcard_get_result(void) {
    return memcard_last_result;
}
#undef memcard_pending_request

/* VIEWS */
s32 memcard_get_probe_result(u32 chan) {
    u32 index = chan & 0xff;
    switch (index) {
    case 0:
    case 1:
        return memcard_slots[index].probe_result;
    default:
        break;
    }

    if (memcard_last_slot == 5) {
        return 0;
    }
    return memcard_slots[memcard_last_slot].probe_result;
}

/* VIEWS */
s32 memcard_has_succeeded(void) {
    return memcard_succeeded;
}

void memcard_make_file_comment(s32 file_type, char *comment) {
    const MemcardFileType *kind;
    char *sep;
    s32 year;

    if (file_type != 1) {
        kind = &memcard_file_types[file_type];
        if (main_language == LANGUAGE_JAPANESE) {
            sep = "";
        } else {
            sep = " ";
        }
        sprintf(comment, "%s%s%s", memcard_captions[kind->caption][main_language], sep,
                memcard_captions[MC_RAW(78)][main_language]);
    } else {
        OSCalendarTime ct;
        u8 buf[0x20];

        strncpy(comment, memcard_slots[(s8)memcard_game_slot].game_comment, 0x20);
        OSTicksToCalendarTime(OSGetTime(), &ct);
        year = ((CalDateView *)&ct)->year % 100;
        sprintf((char *)buf, "%02d/%02d/%02d ",
                year, ((CalDateView *)&ct)->mon + 1,
                ((CalDateView *)&ct)->mday);
        strncpy(comment, (const char *)buf, 8);
    }
}

// Set the comment line that the game file gets.

/* Unknown retail object: 4 unread zero bytes of .data after memcard_make_file_comment's strings */
static u8 memcard_unread_zeros[4] = {0};

void memcard_set_game_comment(void *comment) {
    strncpy(memcard_slots[0].game_comment, comment, 0x20);
}

// Return whether a slot is writing to its card (flag 0x200).

int memcard_is_writing(void) {
    int result = 0;
    CardWork *object = memcard_slots[0].work;

    if (object != 0 && (object->flags & 0x200) != 0) {
        result = 1;
    }

    object = memcard_slots[1].work;
    if (object != 0 && (object->flags & 0x200) != 0) {
        result = 1;
    }

    return result;
}

// Return whether the indexed memory-card entry is not in the unavailable state.

int memcard_is_card_inserted(int index) {
    return memcard_slots[index].probe_result != -3;
}

s32 memcard_is_card_available(s32 index) {
    s32 result = 0;

    if (memcard_slots[index].probe_result != -1 && memcard_slots[index].probe_result != -3) {
        result = 1;
    }
    return result;
}

/* VIEWS */
// memcard_has_corrupt_file: Load and return first byte from memcard_corrupt_file

s32 memcard_has_corrupt_file(void) {
    return memcard_corrupt_file;
}

/* VIEWS */
u32 memcard_has_error(void) {
    return memcard_last_result != 0;
}

// Forget on which card the game file is.

void memcard_forget_game_card(void) {
    memcard_slots[0].has_game_card_serial = 0;
    memcard_slots[1].has_game_card_serial = 0;
    memcard_slots[0].game_card_serial = 0;
    memcard_slots[1].game_card_serial = 0;
    memcard_game_slot = -1;
}

int memcard_get_game_card_serial(s64 *serial) {
    s8 index = memcard_game_slot;
    CardTask *entry;

    if (index == -1) {
        *serial = 0;
        return 0;
    }
    entry = &memcard_slots[index];
    if (entry->has_game_card_serial == 0) {
        *serial = 0;
        return 0;
    }
    *serial = entry->game_card_serial;
    return 1;
}

u32 memcard_get_save_timestamp(void) {
    return memcard_race_settings->timestamp;
}

// Switch the font encoding of the card library between ANSI and Shift-JIS.

void memcard_toggle_font_encode(u8 unused) {
    u16 value = __CARDGetFontEncode();
    value = (value ^ 1);
    __CARDSetFontEncode(value);
}

// Loads a memory-card slot, retrying transient operations and cleaning up failures.

int memcard_mount_and_check(s32 index) {
    int status;
    CardTask *card;

    card = &memcard_slots[index];
    card->workArea = (alloc_from_heap(__OSCurrHeap, 0xA000, (void *)"memcard.c", MC_LINE(0x256D)));
    do {
        status = CARDMount(index, card->workArea, 0);
    } while (status == -1);
    if (status != 0 && status != -6) {
        if (card->workArea != 0) {
            alloc_free_to_heap(__OSCurrHeap, card->workArea, "memcard.c", MC_LINE(0x2573));
            card->workArea = 0;
        }
        return status;
    }
    do {
        status = CARDCheck(index);
    } while (status == -1);
    return status;
}

// Wait for the card operation to finish, then release its temporary result.

void memcard_unmount(s32 index) {
    CardTask *entry = &memcard_slots[index];

    for (;;) {
        if (CARDUnmount(index) != -1) {
            break;
        }
    }

    if (entry->workArea != 0) {
        alloc_free_to_heap(__OSCurrHeap, entry->workArea,
                  "memcard.c", MC_LINE(0x258c));
        entry->workArea = 0;
    }
}

/* VIEWS */
static inline s32 memcard_open_file(s32 card, void *file_name, void *file_info) {
    s32 result;

    do {
        result = CARDOpen(card, (const char *)file_name, (CARDFileInfo *)file_info);
    } while (result == -1);
    return result;
}

static inline s32 memcard_close_file(void *file_info) {
    s32 result;

    do {
        result = CARDClose((CARDFileInfo *)file_info);
    } while (result == -1);
    return result;
}

u32 memcard_find_existing_files(s32 card) {
    u8 dat_name[0x40];
    u8 probe_name[0x40];
    const char *type_name;
    u32 flags;
    u8 *entry;

    entry = (u8 *)&memcard_slots[card];
    type_name = memcard_file_types[1].name;
    flags = 0;

    strcpy((char *)dat_name, type_name);
    strcat((char *)dat_name, ".dat");
    if (memcard_open_file(card, dat_name, entry + 0x10) == 0) {
        memcard_close_file(entry + 0x10);
        flags |= 2;
    } else {
        strcpy((char *)probe_name, type_name);
        strcat((char *)probe_name, ".000");
        if (memcard_open_file(card, probe_name, entry + 0x10) == 0) {
            memcard_close_file(entry + 0x10);
            flags |= 2;
        } else {
            flags &= ~2;
        }
    }

    type_name = memcard_file_types[3].name;
    strcpy((char *)dat_name, type_name);
    strcat((char *)dat_name, ".dat");
    if (memcard_open_file(card, dat_name, entry + 0x10) == 0) {
        memcard_close_file(entry + 0x10);
        flags |= 8;
    } else {
        strcpy((char *)probe_name, type_name);
        strcat((char *)probe_name, ".000");
        if (memcard_open_file(card, probe_name, entry + 0x10) == 0) {
            memcard_close_file(entry + 0x10);
            flags |= 8;
        } else {
            flags &= ~8;
        }
    }
    return flags;
}

/* VIEWS */
static inline s32 memcard_calc_file_blocks(CardTask *c, s32 i)
{
    s32 free_blocks = c->freeBlocks;
    s32 n = (memcard_file_types[i].data_size + 0x405F) & ~0x1FFF;
    n /= 0x2000;
    if (memcard_file_types[i].data_size == 0) {
        if (memcard_file_types[i].index == 4) {
            n = 3;
        } else if (memcard_file_types[i].index == 5) {
            n = 13;
        } else if (memcard_file_types[i].index == 2) {
            n = 3;
        }
    }
    if (c->freeFiles <= 0) {
        return -n;
    }
    if (free_blocks - n >= 0) {
        return n;
    }
    return -n;
}

u8 memcard_read_space_info(s32 chan)
{
    CardTask *c;
    s32 result;

    memcard_space_warning_frame = 0;
    memcard_space_warning_opening = 1;
    memcard_space_slot = chan;
    if (!memcard_is_card_available(chan)) {
        return 0;
    }
    c = &memcard_slots[chan];
    if (memcard_mount_and_check(chan) != 0) {
        memcard_unmount(chan);
        return 0;
    }
    while ((result = CARDFreeBlocks(chan, (s32 *)&c->freeBlocks, (s32 *)&c->freeFiles)) == -1) {
    }
    if (result != 0) {
        c->freeBlocks = -1;
        c->freeFiles = -1;
    } else {
        c->freeBlocks /= 0x2000;
    }
    memcard_existing_files[chan] = memcard_find_existing_files(chan);
    memcard_needed_blocks[chan][1] = memcard_calc_file_blocks(c, 1);
    memcard_needed_blocks[chan][3] = memcard_calc_file_blocks(c, 3);
    memcard_needed_blocks[chan][2] = memcard_calc_file_blocks(c, 2);
    memcard_needed_blocks[chan][4] = memcard_calc_file_blocks(c, 4);
    memcard_needed_blocks[chan][5] = memcard_calc_file_blocks(c, 5);
    memcard_unmount(chan);
    if (mode_current_submode == SMD_CUST_EMB_MAKER) {
        if ((memcard_needed_blocks[chan][4] < 0 && !(memcard_existing_files[chan] & 0x10)) || c->freeFiles <= 0) {
            return 1;
        }
        return 0;
    }
    if ((memcard_needed_blocks[chan][1] < 0 && !(memcard_existing_files[chan] & 0x2)) ||
        (memcard_needed_blocks[chan][3] < 0 && !(memcard_existing_files[chan] & 0x8)) ||
        (memcard_needed_blocks[chan][2] < 0 && !(memcard_existing_files[chan] & 0x4)) ||
        (memcard_needed_blocks[chan][4] < 0 && !(memcard_existing_files[chan] & 0x10)) ||
        (memcard_needed_blocks[chan][5] < 0 && !(memcard_existing_files[chan] & 0x20)) ||
        c->freeFiles <= 0) {
        return 1;
    }
    return 0;
}

/* the slot of the card in use (0 or 1; 5 is none).
 * REVIEW NOTE: inferred accessor, like the real getters of the bytes next to it (memcard_get_result, memcard_has_succeeded,
 * memcard_has_corrupt_file). Reading memcard_last_slot into chan directly gives the same instructions in other registers. */
static inline s32 memcard_get_last_slot(void) {
    return memcard_last_slot;
}

int memcard_read_last_slot_space_info(void) {
    CardTask *c;
    s32 result;
    s32 chan;

    memcard_space_warning_frame = 0;
    memcard_space_warning_opening = 1;
    if (!memcard_is_card_available(0) && !memcard_is_card_available(1)) {
        return 0;
    }
    chan = memcard_get_last_slot();
    if ((u32)chan > 1) {
        return 0;
    }
    c = &memcard_slots[chan];
    if (memcard_mount_and_check(chan) != 0) {
        memcard_unmount(chan);
        return 0;
    }
    while ((result = CARDFreeBlocks(chan, (s32 *)&c->freeBlocks, (s32 *)&c->freeFiles)) == -1) {
    }
    if (result != 0) {
        c->freeBlocks = -1;
        c->freeFiles = -1;
    } else {
        c->freeBlocks /= 0x2000;
    }
    memcard_existing_files[chan] = memcard_find_existing_files(chan);
    memcard_needed_blocks[chan][1] = memcard_calc_file_blocks(c, 1);
    memcard_needed_blocks[chan][3] = memcard_calc_file_blocks(c, 3);
    memcard_needed_blocks[chan][2] = memcard_calc_file_blocks(c, 2);
    memcard_needed_blocks[chan][4] = memcard_calc_file_blocks(c, 4);
    memcard_needed_blocks[chan][5] = memcard_calc_file_blocks(c, 5);
    memcard_unmount(chan);
    if (mode_current_submode == SMD_CUST_EMB_MAKER) {
        if ((memcard_needed_blocks[chan][4] < 0 && !(memcard_existing_files[chan] & 0x10)) || c->freeFiles <= 0) {
            return 1;
        }
        return 0;
    }
    if ((memcard_needed_blocks[chan][1] < 0 && !(memcard_existing_files[chan] & 0x2)) ||
        (memcard_needed_blocks[chan][3] < 0 && !(memcard_existing_files[chan] & 0x8)) ||
        (memcard_needed_blocks[chan][2] < 0 && !(memcard_existing_files[chan] & 0x4)) ||
        (memcard_needed_blocks[chan][4] < 0 && !(memcard_existing_files[chan] & 0x10)) ||
        (memcard_needed_blocks[chan][5] < 0 && !(memcard_existing_files[chan] & 0x20)) ||
        c->freeFiles <= 0) {
        return 1;
    }
    return 0;
}


/* VIEWS */
void memcard_get_space_info(s32 file_type, u8 *out_exists, s32 *out_free_blocks, s32 *out_free_files) {
    *out_exists = (1 << file_type) & memcard_existing_files[memcard_space_slot];
    *out_free_blocks = memcard_slots[memcard_space_slot].freeBlocks;
    *out_free_files = memcard_slots[memcard_space_slot].freeFiles;
}

/* VIEWS */
/* Overlay for the per-slot flag words inside memcard_buffers_swapped. */

s32 memcard_draw_space_warning(s32 index)
{
    static const GXColor header_color = {0xFF, 0x40, 0x20, 0x00};
    static const GXColor fade_color = {0xFF, 0xFF, 0xFF, 0x00};

    s32 y;
    s32 slide;
    GXColor fade;
    f32 t;
    f32 alpha;
    GXColor color;
    s32 count;
    s32 old;
    t = memcard_space_warning_frame / 15.0f;
    alpha = t * t;
    if (memcard_space_warning_opening) {
        slide = (320.0f * (1.0f - alpha));
    } else {
        slide = (320.0f * -(1.0f - alpha));
    }
    font_begin_text_bounds();
    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
    }
#endif
    font_disable_shadow();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback(memcard_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos((slide + 320), 100.0f);
    font_set_z(0.09f);
    color = header_color;
    font_set_color(&color);
    font_set_scale(1.1111111640930176f , 1.1111111640930176f);
    if ((game_total_frame_count & 63) < 48) {
        font_set_alpha(alpha);
    } else {
        font_set_alpha(0.01f * alpha);
    }
#if VERSION == VERSION_PAL
    font_printf(memcard_captions[MC_RAW(119)][main_language]);
#else
    font_printf("WARNING");
#endif
    font_reset();
#if VERSION == VERSION_JPN
    font_enable_shadow();
#endif
    font_set_spacing(0.0f , 8.0f);
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
        font_set_spacing(0.0f , 3.0f);
    }
#endif
#if VERSION == VERSION_USA
    font_enable_shadow();
#endif
    font_set_scale(VERSION_SELECT(0.7f, 0.6f, 0.7f), VERSION_SELECT(0.7f, 0.6f, 0.7f));
    font_set_align(9);
    font_set_alpha(alpha);
    font_set_pos((slide + 320), 185.0f);
    if (index == 0) {
        font_printf(memcard_captions[MC_ID(86)][main_language],
                   memcard_captions[MC_RAW(37)][main_language]);
    } else {
        font_printf(memcard_captions[MC_ID(86)][main_language],
                   memcard_captions[MC_RAW(38)][main_language]);
    }
    count = 0;
    if (memcard_needed_blocks[index][1] < 0 && !(memcard_existing_files[index] & 2)) count = 1;
    if (memcard_needed_blocks[index][3] < 0 && !(memcard_existing_files[index] & 8)) count++;
    if (memcard_needed_blocks[index][2] < 0 && !(memcard_existing_files[index] & 4)) count++;
    if (memcard_needed_blocks[index][4] < 0 && !(memcard_existing_files[index] & 16)) count++;
    if (memcard_needed_blocks[index][5] < 0 && !(memcard_existing_files[index] & 32)) count++;
    y = 330 - (count - 1) * 25 / 2;
    font_set_align(8);
    font_set_scale(VERSION_SELECT(0.7f, 0.6f, 0.7f), VERSION_SELECT(0.7f, 0.6f, 0.7f));
    if (memcard_needed_blocks[index][1] < 0 && !((memcard_existing_files[index]) & 2) && mode_current_submode != SMD_CUST_EMB_MAKER) {
        font_set_pos((slide + VERSION_SELECT(130, 100, 130)), y);
#if VERSION == VERSION_PAL
        font_printf_fit_width(160.0f, memcard_captions[MC_RAW(88)][main_language]);
#else
        font_printf(memcard_captions[MC_RAW(85)][main_language]);
#endif
#if VERSION == VERSION_JPN
        font_set_pos((slide + 255), y);
        font_printf(memcard_captions[83][main_language], PPC_ABS(memcard_needed_blocks[index][1]));
#else
        font_set_pos((slide + VERSION_SELECT(255, 285, 255)), y);
        font_printf(memcard_captions[MC_ID(87)][main_language]);
        font_set_pos((slide + VERSION_SELECT(360, 390, 360)), y);
        font_printf("/bcffa0a0/      \202S/bcffffff/");
#endif
        y += 25;
    }
    if (memcard_needed_blocks[index][3] < 0 && !((memcard_existing_files[index]) & 8) && mode_current_submode != SMD_CUST_EMB_MAKER) {
        font_set_pos((slide + VERSION_SELECT(130, 100, 130)), y);
#if VERSION == VERSION_PAL
        font_printf_fit_width(160.0f, memcard_captions[MC_RAW(87)][main_language]);
#else
        font_printf(memcard_captions[MC_RAW(84)][main_language]);
#endif
#if VERSION == VERSION_JPN
        font_set_pos((slide + 255), y);
        font_printf(memcard_captions[83][main_language], PPC_ABS(memcard_needed_blocks[index][3]));
#else
        font_set_pos((slide + VERSION_SELECT(255, 285, 255)), y);
        font_printf(memcard_captions[MC_ID(87)][main_language]);
        font_set_pos((slide + VERSION_SELECT(360, 390, 360)), y);
        font_printf("/bcffa0a0/    \202P\202W/bcffffff/");
#endif
        y += 25;
    }
    if (memcard_needed_blocks[index][2] < 0 && !((memcard_existing_files[index]) & 4) && mode_current_submode != SMD_CUST_EMB_MAKER) {
        font_set_pos((slide + VERSION_SELECT(130, 100, 130)), y);
#if VERSION == VERSION_PAL
        font_printf_fit_width(160.0f, memcard_captions[MC_RAW(86)][main_language]);
#else
        font_printf(memcard_captions[MC_RAW(83)][main_language]);
#endif
#if VERSION == VERSION_JPN
        font_set_pos((slide + 255), y);
        font_printf(memcard_captions[83][main_language], PPC_ABS(memcard_needed_blocks[index][2]));
#else
        font_set_pos((slide + VERSION_SELECT(255, 285, 255)), y);
        font_printf(memcard_captions[MC_ID(87)][main_language]);
        font_set_pos((slide + VERSION_SELECT(360, 390, 360)), y);
        font_printf("/bcffa0a0/      \202R/bcffffff/");
#endif
        y += 25;
    }
    if (memcard_needed_blocks[index][4] < 0 && !((memcard_existing_files[index]) & 16)) {
        font_set_pos((slide + VERSION_SELECT(130, 100, 130)), y);
#if VERSION == VERSION_PAL
        font_printf_fit_width(160.0f, memcard_captions[MC_RAW(85)][main_language]);
#else
        font_printf(memcard_captions[MC_RAW(82)][main_language]);
#endif
#if VERSION == VERSION_JPN
        font_set_pos((slide + 255), y);
        font_printf(memcard_captions[83][main_language], PPC_ABS(memcard_needed_blocks[index][4]));
#else
        font_set_pos((slide + VERSION_SELECT(255, 285, 255)), y);
        font_printf(memcard_captions[MC_ID(87)][main_language]);
        font_set_pos((slide + VERSION_SELECT(360, 390, 360)), y);
        font_printf("/bcffa0a0/      \202R/bcffffff/");
#endif
        y += 25;
    }
    if (memcard_needed_blocks[index][5] < 0 && !((memcard_existing_files[index]) & 32) && mode_current_submode != SMD_CUST_EMB_MAKER) {
        font_set_pos((slide + VERSION_SELECT(130, 100, 130)), y);
#if VERSION == VERSION_PAL
        font_printf_fit_width(160.0f, memcard_captions[MC_RAW(84)][main_language]);
#else
        font_printf(memcard_captions[MC_RAW(81)][main_language]);
#endif
#if VERSION == VERSION_JPN
        font_set_pos((slide + 255), y);
        font_printf(memcard_captions[84][main_language], PPC_ABS(memcard_needed_blocks[index][5]));
#else
        font_set_pos((slide + VERSION_SELECT(255, 285, 255)), y);
        font_printf(memcard_captions[MC_ID(87)][main_language]);
        font_set_pos((slide + VERSION_SELECT(360, 390, 360)), y);
#if VERSION == VERSION_PAL
        if (main_language == LANGUAGE_ITALIAN) {
            font_printf_fit_width(80.0f, "/bcffa0a0/da \202R a \202P\202R/bcffffff/");
        } else {
            font_printf("/bcffa0a0/\202R\201`\202P\202R/bcffffff/");
        }
#else
        font_printf("/bcffa0a0/\202R\201`\202P\202R/bcffffff/");
#endif
#endif
    }
    fade = fade_color;
    fade.a = 255.0f * alpha;
    font_draw_window(fade, 40.0f);
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
    if (memcard_space_warning_opening) {
        old = memcard_space_warning_frame;
        memcard_space_warning_frame = old + 1;
        if (old >= 15) memcard_space_warning_frame = 15;
        if (((pad_buttons[0].pressed.buttons >> 8) & 1) && memcard_space_warning_frame >= 15)
            memcard_space_warning_opening = 0;
    } else {
        old = memcard_space_warning_frame;
        memcard_space_warning_frame = old - 1;
        if (old < 0) return 1;
    }
    return 0;
}
#undef memcard_needed_blocks

void memcard_draw_error(s32 idx, u8 mode, s32 type, u32 result) {
    CardWork *work;

    memcard_slots[idx].work = (void *)alloc_zeroed_from_heap(__OSCurrHeap, sizeof(CardWork), "memcard.c", MC_LINE(0x2744));
    memcard_slots[idx].mode = mode;
    memcard_slots[idx].work->result = result;
    memcard_slots[idx].work->file_type = type;
    memcard_slots[idx].work->kind = (MemcardFileType *)&memcard_file_types[type];
    memcard_slots[idx].work->buffer = (void *)alloc_zeroed_from_heap(__OSCurrHeap, 0xF0, "memcard.c", MC_LINE(0x2749));
    memcard_slots[idx].work->flags = 4;
    memcard_enter_error(&memcard_slots[idx]);
    memcard_slots[idx].sub_message_row = -1;
    memcard_draw();

    if (memcard_slots[idx].workArea != 0) {
        while (CARDUnmount(memcard_slots[idx].chan) == -1) {
        }
        alloc_free_to_heap(__OSCurrHeap, memcard_slots[idx].workArea, "memcard.c", MC_LINE(0x3C8));
        memcard_slots[idx].detached = 0;
        memcard_slots[idx].workArea = 0;
        work = memcard_slots[idx].work;
        work->serialLo = 0;
        work->serialHi = 0;
    }
    if (memcard_slots[idx].work->flags & 0x80) {
        memcard_slots[idx].freeBlocks = memcard_slots[idx].work->freeBytes / 8192;
        memcard_slots[idx].freeFiles = memcard_slots[idx].work->freeFiles;
    }
    if (!(memcard_slots[idx].work->flags & 0x20)) {
        alloc_free_to_heap(__OSCurrHeap, memcard_slots[idx].work->buffer, "memcard.c", MC_LINE(0x3D4));
    }
    if (memcard_slots[idx].mode == 4) {
        if (memcard_buffers_swapped != 0) {
            void *swap_buffer;
            CardWork *w = memcard_slots[idx].work;
            swap_buffer = w->buffer;
            w->buffer = w->fileBuffer;
            w->fileBuffer = swap_buffer;
            memcard_buffers_swapped = 0;
        }
        if (memcard_slots[idx].work->fileBuffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, memcard_slots[idx].work->fileBuffer, "memcard.c", MC_LINE(0x3DE));
            memcard_slots[idx].work->fileBuffer = 0;
        }
    }
    alloc_free_to_heap(__OSCurrHeap, memcard_slots[idx].work, "memcard.c", MC_LINE(0x3EC));
    memcard_slots[idx].work = 0;
    memcard_slots[idx].mode = 0xFF;
    memcard_slots[idx].submode_request = MEMCARD_SM_NONE;
    memcard_slots[idx].submode = MEMCARD_SM_NONE;
    memcard_slots[idx].prev_submode = MEMCARD_SM_NONE;
    memcard_slots[idx].retry_submode = MEMCARD_SM_NONE;
    memcard_slots[idx].detached = 0;
    memcard_slots[idx].message_row = -1;
    memcard_slots[idx].sub_message_row = -1;
    memcard_slots[idx].startBytes = 0;
    memcard_slots[idx].prev_progress = 0.0f;
    memcard_slots[idx].progress = 0.0f;
    memcard_saving_file_name[0] = 0;
    memcard_slots[idx].flags &= ~4;

    if (memcard_slots[idx].work != 0) {
        alloc_free_to_heap(__OSCurrHeap, memcard_slots[idx].work, "memcard.c", MC_LINE(0x2750));
        memcard_slots[idx].work = 0;
    }
}

/* VIEWS */
void memcard_init_file_lists(void) {
    memcard_clear_file_list(0);
    memcard_clear_file_list(1);
}

void memcard_free_file_lists(void) {
    memcard_clear_file_list(0);
    memcard_clear_file_list(1);
}

// Free the info of every entry of one slot and empty the list.

void memcard_clear_file_list(s32 index) {
    s32 i;

    for (i = 0; i < 127; i++) {
        if (memcard_files[index][i].info != 0) {
            alloc_free_to_heap(__OSCurrHeap, memcard_files[index][i].info, "memcard.c", MC_LINE(0x2776));
        }
        memcard_files[index][i].type = 0;
        memcard_files[index][i].name[0] = 0;
        memcard_files[index][i].size = 0;
        memcard_files[index][i].time = 0;
        memcard_files[index][i].info = 0;
    }
}

void memcard_request_file_list(s32 index, s32 flags) {
    MemcardRequest request;
#if VERSION != VERSION_JPN
    s32 count;
#endif

    if (memcard_is_card_available(index)) {
#if VERSION != VERSION_JPN
        count = 0;
        if (flags & 0x10) {
            count = 1;
        }
        if (flags & 0x20) {
            count++;
        }
        if (flags & 4) {
            count++;
        }
#endif
        mem_util_set(&request, 0, sizeof(MemcardRequest));
        mem_util_set(&memcard_files[index][0], 0, sizeof(McFile));
        request.buffer = &memcard_files[index][0];
        request.file_types = flags;
#if VERSION != VERSION_JPN
        if (count == 1) {
            if (flags & 0x10) {
                request.file_type = 4;
            } else if (flags & 4) {
                request.file_type = 2;
            } else if (flags & 0x20) {
                request.file_type = 5;
            }
        }
#endif
        memcard_start_request(4, index, &request);
    }
}

/* VIEWS */
#define FILE_STR ((const char *)"memcard.c")

#if VERSION == VERSION_PAL
/* retries CARDGetSerialNo while the card is busy; the PAL mount paths read the serial through it */
static inline void memcard_read_serial(s32 chan, u64 *serial) {
    s32 result;
    do {
        result = CARDGetSerialNo(chan, serial);
    } while (result == -1);
}

#endif

/* expanded in place: both slots share the caller's serial pointer */

#define MEMCARD_STORE_SLOT_SERIAL(chan) do { \
    if (memcard_mount_and_check(chan) == 0) { \
        serial = &memcard_slots[chan].serial; \
        if (CARDGetSerialNo(chan, (u64 *)serial) != 0) { \
            *serial = 0; \
        } \
        ((u64 *)memcard_menu_slot_serials)[chan] = *serial; \
    } else { \
        ((u64 *)memcard_menu_slot_serials)[chan] = 0; \
    } \
    memcard_unmount(chan); \
} while (0)

void memcard_init_file_menu(MemcardFileMenu *menu) {
    u64 *serial;
    mem_util_set((void *)menu, 0, sizeof(*menu));
    menu->state = 3;
    menu->mark_card = -1;
    menu->mark_index = -1;
    memcard_menu_buffer = 0;
    load_queue_file(((const char **)memcard_emblem_file_paths)[main_language], 1);
    load_queue_file(((const char **)memcard_ghost_file_paths)[main_language], 1);
    load_queue_file(((const char **)memcard_replay_file_paths)[main_language], 1);
    menu->sort = 0xFF;
    menu->sort_request = 0;
#if VERSION == VERSION_PAL
    {
        s32 result;
        memcard_slots[0].workArea = alloc_from_heap(__OSCurrHeap, 0xA000, FILE_STR, 10251);
        do {
            result = CARDMount(0, memcard_slots[0].workArea, 0);
        } while (result == -1);
        serial = &memcard_slots[0].serial;
        memcard_read_serial(0, serial);
        do {
            result = CARDUnmount(0);
        } while (result == -1);
        alloc_free_to_heap(__OSCurrHeap, memcard_slots[0].workArea, FILE_STR, 10255);
        memcard_slots[0].workArea = 0;
        ((u64 *)memcard_menu_slot_serials)[0] = *serial;
        memcard_slots[1].workArea = alloc_from_heap(__OSCurrHeap, 0xA000, FILE_STR, 10268);
        do {
            result = CARDMount(1, memcard_slots[1].workArea, 0);
        } while (result == -1);
        serial = &memcard_slots[1].serial;
        memcard_read_serial(1, serial);
        do {
            result = CARDUnmount(1);
        } while (result == -1);
        alloc_free_to_heap(__OSCurrHeap, memcard_slots[1].workArea, FILE_STR, 10272);
        memcard_slots[1].workArea = 0;
        ((u64 *)memcard_menu_slot_serials)[1] = *serial;
    }
#elif VERSION == VERSION_USA
    MEMCARD_STORE_SLOT_SERIAL(0);
    MEMCARD_STORE_SLOT_SERIAL(1);
#endif
}
#undef FILE_STR
#undef MEMCARD_STORE_SLOT_SERIAL

/* VIEWS */


static inline s8 memcard_get_slot_probe_result(s32 chan) {
return memcard_slots[chan].probe_result;
}

#if VERSION == VERSION_PAL
static inline void memcard_mount_and_read_serial(u64_L **serialp, s32 chan, s32 line_a, s32 line_b) {
s32 result;
u64_L *s;
memcard_slots[chan].workArea = alloc_from_heap(__OSCurrHeap, 0xA000, "memcard.c", line_a);
do { result = CARDMount(chan, memcard_slots[chan].workArea, 0); } while (result == -1);
s = (u64_L *)((u8 *)memcard_slots + (0x98 + chan * sizeof(CardTask)));
memcard_read_serial(chan, (u64 *)s);
do { result = CARDUnmount(chan); } while (result == -1);
alloc_free_to_heap(__OSCurrHeap, memcard_slots[chan].workArea, "memcard.c", line_b);
memcard_slots[chan].workArea = 0;
memcard_menu_slot_serials[chan] = *s;
memcard_unmount(chan);
}
#elif VERSION == VERSION_USA
static inline void memcard_mount_and_read_serial(u64_L **serialp, s32 chan) {
s32 result = memcard_mount_and_check(chan);
if (result == 0) {
*serialp = (u64_L *)((u8 *)memcard_slots + (0x98 + chan * sizeof(CardTask)));
if (((s32)CARDGetSerialNo(chan, (u64 *)((void *)(*serialp)))) != 0) **serialp = 0;
memcard_menu_slot_serials[chan] = **serialp;
} else memcard_menu_slot_serials[chan] = 0;
memcard_unmount(chan);
}
#endif

s32 memcard_update_file_menu(MemcardFileMenu *menu) {
MemcardFileMenu *st = menu;
u32 i;
u32 pressed;
s32 rank;
struct { u8 a, b, c; u8 pad[9]; } out20;
u8 header_cars[4], header_has_records[4], header_course_id[4];
u8 header_racer_count, header_human_count, header_race_mode, header_class_id;
s16 n;
u64_L *serial;
#if VERSION == VERSION_PAL
if (memcard_get_busy_slots()) {
if ((s8)memcard_slots[0].probe_result == -3) {
memcard_clear_file_list(0);
st->listed_cards &= ~1;
st->result[0] = 0;
st->card_present[0] = 0;
st->prev_card_present[0] = 0;
memcard_menu_slot_serials[0] = 0;
}
}
if (memcard_get_busy_slots()) {
if ((s8)memcard_slots[1].probe_result == -3) {
memcard_clear_file_list(1);
st->listed_cards &= ~2;
st->result[1] = 0;
st->card_present[1] = 0;
st->prev_card_present[1] = 0;
memcard_menu_slot_serials[1] = 0;
}
}
#else
if (memcard_get_busy_slots()) {
if ((s8)memcard_slots[st->card].probe_result == -3) {
if (st->card == 0) st->card_present[0] = 0;
else st->card_present[1] = 0;
}
}
#endif
if (memcard_get_busy_slots()) return 2;
#if VERSION != VERSION_JPN
if (memcard_is_card_available(0) && memcard_slots[0].serial != memcard_menu_slot_serials[0]) {
memcard_menu_slot_serials[0] = memcard_slots[0].serial;
memcard_clear_file_list(0);
st->listed_cards &= ~1;
st->result[0] = 0;
st->card_present[0] = 0;
st->prev_card_present[0] = 0;
st->state = 3;
st->hidden &= ~1;
return 2;
}
#endif
#if VERSION != VERSION_JPN
if (memcard_is_card_available(1) && memcard_slots[1].serial != memcard_menu_slot_serials[1]) {
memcard_menu_slot_serials[1] = memcard_slots[1].serial;
memcard_clear_file_list(1);
st->listed_cards &= ~2;
st->result[1] = 0;
st->card_present[1] = 0;
st->prev_card_present[1] = 0;
st->state = 3;
st->hidden &= ~1;
return 2;
}
#endif
if (memcard_is_card_available(st->card) &&
memcard_slots[st->card].freeBlocks == -1 &&
memcard_slots[st->card].freeFiles == -1) memcard_read_space_info(st->card);
if (st->hidden & 1) {
if (memcard_has_succeeded() && (st->hidden & 1)) {
if (st->card == 0) st->card_present[0] = 1;
else st->card_present[1] = 1;
}
st->result[st->card] = memcard_last_result;
if (memcard_last_result == -123) {
memcard_clear_file_list(st->card);
st->listed_cards &= ~(1 << st->card);
if (st->card == 0) st->card_present[0] = 0;
if (st->card == 1) st->card_present[1] = 0;
st->hidden &= ~1;
return 2;
}
}
#if VERSION == VERSION_PAL
if (!memcard_has_succeeded() && (st->hidden & 1)) {
if (st->listed_cards & (1 << st->card)) {
memcard_clear_file_list(st->card);
st->listed_cards &= ~(1 << st->card);
st->hidden &= ~1;
if (memcard_last_result == -121) {
if (st->card == 0) { st->prev_card_present[0] = 0; st->card_present[0] = 0; }
else { st->prev_card_present[1] = 0; st->card_present[1] = 0; }
}
return 2;
}
st->hidden &= ~1;
}
#else
if (!memcard_has_succeeded() && (st->hidden & 1) &&
(st->listed_cards & (1 << st->card))) {
memcard_clear_file_list(st->card);
st->listed_cards &= ~(1 << st->card);
st->hidden &= ~1;
if (memcard_last_result == -121) {
if (st->card == 0) { st->prev_card_present[0] = 0; st->card_present[0] = 0; }
else { st->prev_card_present[1] = 0; st->card_present[1] = 0; }
}
return 2;
}
#endif
if ((s8)st->state != 1 && (s8)st->state != 2) {
st->prev_card_present[0] = st->card_present[0];
if (memcard_is_card_available(0)) st->card_present[0] = 1;
else st->card_present[0] = 0;
if (st->prev_card_present[0] != 0 || st->card_present[0] != 0) {
if (st->prev_card_present[0] == 0 && st->card_present[0] == 1) {
memcard_clear_file_list(0);
#if VERSION == VERSION_PAL
memcard_mount_and_read_serial(&serial, 0, 10470, 10474);
#elif VERSION == VERSION_USA
memcard_mount_and_read_serial(&serial, 0) ;
#endif
memcard_request_file_list(0, st->flags);
st->listed_cards |= 1;
st->card = 0;
st->sort = 255;
st->sort_request = 0;
st->state = 1;
st->hidden |= 1;
return 2;
} else if (st->prev_card_present[0] == 1 && st->card_present[0] == 0) {
memcard_clear_file_list(0);
st->listed_cards &= ~1;
st->result[0] = 0;
st->prev_card_present[0] = 0;
if (st->card == 0) st->state = 4;
return 2;
} else if (st->prev_card_present[0] == 1 && st->card_present[0] == 1) st->hidden &= ~1;
}
} else if (st->card_present[0] == 1 && memcard_get_slot_probe_result(0) == -3) {
memcard_clear_file_list(0);
st->listed_cards &= ~1;
st->result[0] = 0;
st->card_present[0] = 0;
st->prev_card_present[0] = 0;
st->state = 3;
st->hidden &= ~1;
return 2;
}
if ((s8)st->state != 1 && (s8)st->state != 2) {
st->prev_card_present[1] = st->card_present[1];
if (memcard_is_card_available(1)) st->card_present[1] = 1;
else st->card_present[1] = 0;
if (st->prev_card_present[1] != 0 || st->card_present[1] != 0) {
if (st->prev_card_present[1] == 0 && st->card_present[1] == 1) {
memcard_clear_file_list(1);
#if VERSION == VERSION_PAL
memcard_mount_and_read_serial(&serial, 1, 10536, 10540);
#elif VERSION == VERSION_USA
memcard_mount_and_read_serial(&serial, 1) ;
#endif
memcard_request_file_list(1, st->flags);
st->listed_cards |= 2;
st->card = 1;
st->sort = 255;
st->sort_request = 0;
st->state = 1;
st->hidden |= 1;
return 2;
} else if (st->prev_card_present[1] == 1 && st->card_present[1] == 0) {
memcard_clear_file_list(1);
st->listed_cards &= ~2;
st->result[1] = 0;
st->prev_card_present[1] = 0;
if (st->card == 1) st->state = 4;
return 2;
} else if (st->prev_card_present[1] == 1 && st->card_present[1] == 1) st->hidden &= ~1;
}
} else if (st->card_present[1] == 1 && memcard_get_slot_probe_result(1) == -3) {
memcard_clear_file_list(1);
st->listed_cards &= ~2;
st->result[1] = 0;
st->card_present[1] = 0;
st->prev_card_present[1] = 0;
st->state = 3;
st->hidden &= ~1;
return 2;
}
switch ((s8)st->state) {
case 1:
if (((s32)memcard_read_last_slot_space_info()) && mode_current != MD_REPLAY && (mode_current != MD_CUSTOMIZE || !(st->options & 2))) {
memcard_file_menu_space_warning = 0;
st->state = 2;
} else st->state = 3;
break;
case 2:
if (memcard_file_menu_space_warning != 0) st->state = 3;
break;
case 3:
{
s32 j;
for (j = 0; j < 127; j++) {
if (memcard_files[0][j].type == 5) {
if (mode_current == MD_GAME)
mem_util_copy(&memcard_file_keys[0][j], memcard_files[0][j].info, 8);
else {
replay_unpack_header((void *)memcard_files[0][j].info, (void *)header_course_id, (void *)header_cars, (void *)&header_human_count, (void *)&header_race_mode, (void *)&header_class_id, (void *)&header_racer_count, (void *)header_has_records, (void *)&out20);
memcard_file_keys[0][j].course = header_course_id[0];
memcard_file_keys[0][j].race_mode = header_race_mode;
memcard_file_keys[0][j].difficulty = header_class_id;
memcard_file_keys[0][j].car_type = header_cars[0];
memcard_file_keys[0][j].is_custom = header_has_records[0];
memcard_file_keys[0][j].body_id = out20.a;
memcard_file_keys[0][j].cockpit_id = out20.b;
memcard_file_keys[0][j].booster_id = out20.c;
}
}
}
for (j = 0; j < 127; j++) {
if (memcard_files[1][j].type == 5) {
if (mode_current == MD_GAME)
mem_util_copy(&memcard_file_keys[1][j], memcard_files[1][j].info, 8);
else {
replay_unpack_header((void *)memcard_files[1][j].info, (void *)header_course_id, (void *)header_cars, (void *)&header_human_count, (void *)&header_race_mode, (void *)&header_class_id, (void *)&header_racer_count, (void *)header_has_records, (void *)&out20);
memcard_file_keys[1][j].course = header_course_id[0];
memcard_file_keys[1][j].race_mode = header_race_mode;
memcard_file_keys[1][j].difficulty = header_class_id;
memcard_file_keys[1][j].car_type = header_cars[0];
memcard_file_keys[1][j].is_custom = header_has_records[0];
memcard_file_keys[1][j].body_id = out20.a;
memcard_file_keys[1][j].cockpit_id = out20.b;
memcard_file_keys[1][j].booster_id = out20.c;
}
}
}
}
st->state = 4;
break;
case 4:
st->count[0] = 0;
st->count[1] = 0;
for (i = 0; i < 127; i++) {
if (memcard_files[0][i].size) st->count[0]++;
if (memcard_files[1][i].size) st->count[1]++;
}
st->count[0]++;
st->count[1]++;
if (((pad_buttons[0].repeat.buttons >> 3) & 1) || ((pad_buttons[0].repeat.analog >> 3) & 1)) { st->cursor--; sound_se_play_always(0xA9011300); }
if (((pad_buttons[0].repeat.buttons >> 2) & 1) || ((pad_buttons[0].repeat.analog >> 2) & 1)) { st->cursor++; sound_se_play_always(0xA9011300); }
if ((pad_buttons[0].repeat.buttons & 1) || (pad_buttons[0].repeat.analog & 1)) { st->card = 0; sound_se_play_always(0xA9011300); }
if (((pad_buttons[0].repeat.buttons >> 1) & 1) || ((pad_buttons[0].repeat.analog >> 1) & 1)) { st->card = 1; sound_se_play_always(0xA9011300); }
n = st->count[st->card];
st->cursor = (st->cursor + n) % n;
pressed = pad_buttons[0].pressed.buttons;
if (PAD_BIT(pressed, 9)) { sound_se_play_always(0xA9011000); return 1; }
if ((st->listed_cards & (1 << st->card)) && PAD_BIT(pressed, 8)) {
if (st->count[st->card] - 1 != st->cursor || (st->options & 1)) {
sound_se_play_always(0xA9011100);
st->state = 6;
}
}
break;
case 6: {
u32 pressed;
pressed = 0;
for (i = 0; i < 4; i++) if ((s8)st->options & (1 << i)) pressed++;
if (pressed == 1) {
st->mark_card = st->card;
st->mark_index = st->cursor;
st->action = st->options;
if (st->options & 0x10) st->state = 5;
else return 0;
break;
}
if (((pad_buttons[0].repeat.buttons >> 3) & 1) || ((pad_buttons[0].repeat.analog >> 3) & 1)) { st->option_cursor--; sound_se_play_always(0xA9011300); }
if (((pad_buttons[0].repeat.buttons >> 2) & 1) || ((pad_buttons[0].repeat.analog >> 2) & 1)) { st->option_cursor++; sound_se_play_always(0xA9011300); }
if (st->option_cursor < 0) st->option_cursor = 0;
if (st->option_cursor > pressed - 1) st->option_cursor = pressed - 1;
rank = 0;
for (i = 0; i < 4; i++) {
if ((s8)st->options & (1 << i)) {
if (rank == st->option_cursor) st->action = 1 << i;
rank++;
}
}
if (mode_current == MD_GAME && (st->flags & 0x20) && st->action == 1 &&
st->count[st->card] - 1 != st->cursor) st->action = 8;
if (st->count[st->card] - 1 == st->cursor) st->action = 1;
#if VERSION != VERSION_JPN
if (MC_CORRUPT(memcard_files[st->card][st->cursor]) != 0 &&
st->cursor < st->count[st->card] - 1) st->action = 8;
#endif
if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
sound_se_play_always(0xA9011100);
st->mark_card = st->card;
st->mark_index = st->cursor;
if (st->action == 4) st->state = 5;
else if (st->action == 8) {
st->state = 7;
memcard_delete_cursor = 1;
} else return 0;
} else if ((pad_buttons[0].pressed.buttons >> 9) & 1) {
sound_se_play_always(0xA9011000);
st->state = 4;
}
break;
}
case 7:
if ((pad_buttons[0].repeat.buttons & 1) || (pad_buttons[0].repeat.analog & 1)) { memcard_delete_cursor = 0; sound_se_play_always(0xA9011300); }
if (((pad_buttons[0].repeat.buttons >> 1) & 1) || ((pad_buttons[0].repeat.analog >> 1) & 1)) { memcard_delete_cursor = 1; sound_se_play_always(0xA9011300); }
if ((pad_buttons[0].pressed.buttons >> 9) & 1) *(u8 *)(&memcard_delete_cursor) = 1;
if (((pad_buttons[0].pressed.buttons >> 8) & 1) || ((pad_buttons[0].pressed.buttons >> 9) & 1)) {
if (memcard_delete_cursor == 0) { sound_se_play_always(0xA9011100); return 0; }
sound_se_play_always(0xA9011000);
st->state = 6;
}
break;
case 5:
if ((pad_buttons[0].repeat.buttons & 1) || (pad_buttons[0].repeat.analog & 1)) { st->card = 0; sound_se_play_always(0xA9011300); }
if (((pad_buttons[0].repeat.buttons >> 1) & 1) || ((pad_buttons[0].repeat.analog >> 1) & 1)) { st->card = 1; sound_se_play_always(0xA9011300); }
st->cursor = st->count[st->card] - 1;
if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
if (st->card != st->mark_card || st->cursor != st->mark_index) { sound_se_play_always(0xA9011100); return 0; }
} else if ((pad_buttons[0].pressed.buttons >> 9) & 1) {
sound_se_play_always(0xA9011000);
st->card = st->mark_card;
st->cursor = st->mark_index;
st->mark_card = -1;
st->mark_index = -1;
st->state = 4;
}
break;
case 8:
if (((pad_buttons[0].repeat.buttons >> 3) & 1) || ((pad_buttons[0].repeat.analog >> 3) & 1)) st->option_cursor--;
if (((pad_buttons[0].repeat.buttons >> 2) & 1) || ((pad_buttons[0].repeat.analog >> 2) & 1)) st->option_cursor++;
if (st->option_cursor < 0) st->option_cursor = 0;
if (st->option_cursor > 1) st->option_cursor = 1;
break;
}
return 2;
}


/* VIEWS */
/* one save file in a card's directory listing */

// Sorts both cards' directory listings: type 2 files first, then type 4, then the rest;

// the type 2, 4 and 5 groups are each ordered by time.

void memcard_sort_files_by_type(void *unused) {
    s32 i;
    s32 j;
    s32 count;
    s32 start;
    s32 n;
    s32 card;
    McFile *files;
    McFileKey *keys;
    McFile file1;
    McFile file5;
    McFile file4;
    McFile file3;
    McFile file2;
    McFileKey key1;
    McFileKey key5;
    McFileKey key4;
    McFileKey key3;
    McFileKey key2;

    for (card = 0; card < 2; card++) {
        files = memcard_files[card];
        keys = memcard_file_keys[card];

        count = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].size != 0) {
                count++;
            }
        }

        /* type 2 files to the front */
        for (i = 0; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (files[i].type != 2 && files[j].type == 2) {
                    file1 = files[i];
                    files[i] = files[j];
                    files[j] = file1;
                    key1 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key1;
                }
            }
        }

        /* type 4 files right after them */
        start = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 2) {
                start++;
            }
        }
        for (i = start; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (files[i].type != 4 && files[j].type == 4) {
                    file2 = files[i];
                    files[i] = files[j];
                    files[j] = file2;
                    key2 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key2;
                }
            }
        }

        /* each group by time */
        start = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 2) {
                start++;
            }
        }
        for (i = 0; i < start - 1; i++) {
            for (j = i + 1; j < start; j++) {
                if (files[i].time > files[j].time) {
                    file3 = files[i];
                    files[i] = files[j];
                    files[j] = file3;
                    key3 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key3;
                }
            }
        }

        n = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 4) {
                n++;
            }
        }
        for (i = start; i < start + n - 1; i++) {
            for (j = i + 1; j < start + n; j++) {
                if (files[i].time > files[j].time) {
                    file4 = files[i];
                    files[i] = files[j];
                    files[j] = file4;
                    key4 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key4;
                }
            }
        }
        start += n;

        n = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 5) {
                n++;
            }
        }
        for (i = start; i < start + n - 1; i++) {
            for (j = i + 1; j < start + n; j++) {
                if (files[i].time > files[j].time) {
                    file5 = files[i];
                    files[i] = files[j];
                    files[j] = file5;
                    key5 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key5;
                }
            }
        }
    }
}

/* VIEWS */

// Free the save buffer of the file menu and close its bitmap cache.

void memcard_free_file_menu(MemcardFileMenu *unused) {
    (void)unused;
    if (memcard_menu_buffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, memcard_menu_buffer, "memcard.c", MC_LINE(0x2ad4));
        memcard_menu_buffer = 0;
    }
    if (mode_current != MD_GAME) {
        bitmap_cache_close(2);
        bitmap_destroy_heap(2);
    }
}

/* a message table row: one string per language */

/* FILE-SCOPE */
#define MSG(row) (memcard_captions[MC_ROW(row)][main_language])

/* |sin| of the frame timer, scaled to a 16-bit angle */

#define WAVE(shift) PPC_FABS(mathutil_sin(memcard_file_menu_wave_frames << (shift)))

/* top of list row i: rows are 19 units apart */

#define ROW_Y(i) ((i) * 19 + 120)

/* the question above the Yes / No prompt */

static void memcard_draw_question(const char *question) {
    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
    }
#endif
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.02f);
    font_set_align(9);
    font_set_pos(320.0f, 220.0f);
    font_set_spacing(-1.0f, 8.0f);
    font_print(question);
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}

/* the Yes / No prompt drawn over the file list; the highlighted answer pulses */

static void memcard_draw_delete_confirm(f32 z) {
    GXColor pulse = color_pulse((GXColor){0xA0, 0x50, 0x50, 0x00}, (GXColor){0xA0, 0xA0, 0xA0, 0x00}, 1.0f);

    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(z);
    font_set_align(9);
    font_set_pos(288.0f, 270.0f);
    font_set_align(10);
    if (memcard_delete_cursor == 0) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", MSG(39));
        font_draw_highlight(pulse, VERSION_SELECT(z + 0.00005f, z + 0.00005f, z), 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", MSG(39));
    }
    font_set_pos(352.0f, 270.0f);
    font_set_align(8);
    if (memcard_delete_cursor == 0) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", MSG(40));
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", MSG(40));
        font_draw_highlight(pulse, VERSION_SELECT(z + 0.00005f, z + 0.00005f, z), 10.0f);
    }
    memcard_draw_question(MSG(102));
}

/* bubble-sort both cards' listings (and their keys) by save time, oldest first */

static inline void memcard_sort_files_by_time(void) {
    McFile *files;
    McFileKey *keys;
    s32 card;
    McFile swap;
    McFileKey swap_key;
    s32 i;
    s32 j;
    s32 count;

    for (card = 0; card < 2; card++) {
        files = memcard_files[card];
        keys = memcard_file_keys[card];

        count = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].size != 0) {
                count++;
            }
        }
        for (i = 0; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (files[i].time > files[j].time) {
                    swap = files[i];
                    files[i] = files[j];
                    files[j] = swap;
                    swap_key = keys[i];
                    keys[i] = keys[j];
                    keys[j] = swap_key;
                }
            }
        }
    }
}

/* pulse a colour's red and green with the frame timer */

static inline GXColor memcard_pulse_red_green(GXColor c) {
    c.r = 255.0 * WAVE(9);
    c.g = 255.0 * WAVE(9);
    return c;
}

void memcard_draw_file_menu(MemcardFileMenu *menu) {
    char text[VERSION_SELECT(0x104, 0xFC, 0x104)];
    FontDrawPacket packet;
    OSCalendarTime date;
    GXColor tab_on = {0x32, 0x00, 0x00, 0x00};
    GXColor tab_off = {0x00, 0x32, 0x00, 0x00};
    GXColor frame = {0x00, 0x00, 0x00, 0x00};
    GXColor lit;
    McFile *file;
    s32 index;
    u8 busy;
    s8 state;
    McFile *list;
    GXColor *tab;
    s32 i;
    s32 first;
#if VERSION == VERSION_JPN
    s16 *top;
#endif
    s32 y;
    u32 shown;
    s32 ok;
    McGhostA *ghost_a;
    McGhostB *ghost_b;
    McFileKey *key;
#if VERSION != VERSION_JPN
    s16 *top;
#endif

    busy = 0;
    if (memcard_slots[0].mode != 0xFF) {
        busy |= 1;
    }
    if (memcard_slots[1].mode != 0xFF) {
        busy |= 2;
    }
    if (memcard_pending_request.mode != 0xFF) {
        busy |= 4;
    }
    if (busy) {
        return;
    }

    state = menu->state;
    if (state == 2) {
        memcard_file_menu_space_warning = memcard_draw_space_warning(menu->card);
        return;
    }
    if (menu->hidden & 1) {
        return;
    }
    if (state == 3) {
        return;
    }
    if (state == 7) {
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            sprite_draw_window(&white, 320.0f, 240.0f, 300.0f, 200.0f, 0.021f);
        }
        memcard_draw_delete_confirm(0.0204999987f);
    }

    /* re-sort both cards' listings by time when the sort mode changes */
    if (menu->sort != menu->sort_request) {
        menu->sort = menu->sort_request;
        switch (menu->sort) {
        default:
            memcard_sort_files_by_type(menu);
            break;
        case 1:
            memcard_sort_files_by_time();
            break;
        }
    }

    list = memcard_files[menu->card];
    if (menu->card == 0) {
        top = &menu->top[0];
    } else {
        top = &menu->top[1];
    }

    /* header: the two slot tabs */
    font_reset();
    font_enable_shadow();
    font_set_scale(0.75f, 0.75f);
    font_set_align(0);
    font_set_spacing(-2.0f, 0.0f);
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
        font_set_align(1);
        font_set_spacing(-1.0f, 0.0f);
    }
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_pos(95.0f, 80.0f);
    } else {
        font_set_pos(54.0f, 80.0f);
    }
#else
    font_set_pos(54.0f, 80.0f);
#endif
    if (menu->card == 0) {
        GXColor yellow = {0xFF, 0xFF, 0xA0, 0x00};
        font_set_color(yellow);
    } else {
        GXColor grey = {0x80, 0x80, 0x80, 0x00};
        font_set_color(grey);
    }
    font_printf_fit_width(73.0f, MSG(37));
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_pos(203.0f, 80.0f);
    } else {
        font_set_pos(164.0f, 80.0f);
    }
#else
    font_set_pos(164.0f, 80.0f);
#endif
    if (menu->card == 1) {
        GXColor yellow = {0xFF, 0xFF, 0xA0, 0x00};
        font_set_color(yellow);
    } else {
        GXColor grey = {0x80, 0x80, 0x80, 0x00};
        font_set_color(grey);
    }
    font_printf_fit_width(73.0f, MSG(38));
#if VERSION != VERSION_JPN
    font_set_align(0);
#endif
    font_set_scale(0.7f, 0.7f);

    /* free space on the selected card */
#if VERSION == VERSION_PAL
    if (menu->result[menu->card] == 0)
#else
    if (memcard_slots[menu->card].probe_result == 0)
#endif
    {
        s32 blocks;

        if (menu->options & 1) {
            if (menu->flags & 4) {
                blocks = 3;
            } else if (menu->flags & 0x10) {
                blocks = 3;
            } else if (menu->flags & 0x20) {
                rep_memcard_get_data(&blocks);
                blocks = (blocks + 0x405F) & ~0x1FFF;
                blocks = blocks / 0x2000;
                if (blocks < 3) {
                    blocks = 3;
                }
            }
            font_set_pos(280.0f, 80.0f);
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(white);
            }
            if (memcard_slots[menu->card].freeBlocks >= 0) {
#if VERSION == VERSION_JPN
                font_printf("%d\203u\203\215\203b\203N\225K\227v(\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N)", blocks, memcard_slots[menu->card].freeBlocks);
#else
                font_printf_fit_width(300.0f, MSG(110), blocks, memcard_slots[menu->card].freeBlocks);
#endif
            }
        } else {
            font_set_pos(300.0f, 80.0f);
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(white);
            }
            if (memcard_slots[menu->card].freeBlocks >= 0) {
#if VERSION == VERSION_JPN
                font_printf("\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N", memcard_slots[menu->card].freeBlocks);
#else
                font_printf_fit_width(300.0f, MSG(109), memcard_slots[menu->card].freeBlocks);
#endif
            }
        }
    }

    memcard_draw_tab(0x25, 0x46, 0x70, 0x23, (void *)&tab_on);
    memcard_draw_tab(0x93, 0x46, 0x70, 0x23, (void *)&tab_off);
    tab = menu->card == 0 ? &tab_on : &tab_off;
    memcard_draw_frame_left(0x25, 0x69, 0xDC, 0xD9, (void *)tab, menu->card);
    memcard_draw_frame_right(0x101, 0x69, 0x174, 0xD9, (void *)tab);

    /* a card error: show its message and nothing else */
    if (menu->result[menu->card] != 0) {
        ok = 0;
        if (memcard_slots[menu->card].probe_result != -1 && memcard_slots[menu->card].probe_result != -3) {
            ok = 1;
        }
        if (ok) {
            font_reset();
#if VERSION != VERSION_JPN
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_space_scale(0.5f);
                font_enable_flags(0x80000000);
            }
#endif
            font_enable_shadow();
            {
                GXColor yellow = {0xFF, 0xFF, 0xA0, 0x00};
                font_set_color(yellow);
            }
            font_set_scale(0.75f, 0.75f);
            font_set_pos(333.0f, 215.0f);
            font_set_align(9);
            font_set_spacing(0.0f, 8.0f);
            font_set_furigana_markup(1);
            font_set_furigana_offset_y(1.5f);
#if VERSION == VERSION_JPN
            if (menu->result[menu->card] == -2) {
                font_printf(memcard_captions[71][main_language]);
            } else {
                font_printf(memcard_captions[90][main_language]);
            }
#else
            if (menu->result[menu->card] == -2) {
                if (menu->card == 0) {
                    memcard_replace_text((void *)text, (void *)(MSG(75)), (void *)("SLOT"), (void *)(MSG(37)));
                } else if (menu->card == 1) {
                    memcard_replace_text((void *)text, (void *)(MSG(75)), (void *)("SLOT"), (void *)(MSG(38)));
                }
                font_printf(text);
            } else if (menu->result[menu->card] == -13 || menu->result[menu->card] == -126) {
                if (menu->card == 0) {
                    memcard_replace_text((void *)text, (void *)(MSG(34)), (void *)("SLOT"), (void *)(MSG(37)));
                } else if (menu->card == 1) {
                    memcard_replace_text((void *)text, (void *)(MSG(34)), (void *)("SLOT"), (void *)(MSG(38)));
                }
                font_printf(text);
            } else if (menu->result[menu->card] == -6) {
                if (menu->card == 0) {
                    memcard_replace_text((void *)text, (void *)(MSG(54)), (void *)("SLOT"), (void *)(MSG(37)));
                } else if (menu->card == 1) {
                    memcard_replace_text((void *)text, (void *)(MSG(54)), (void *)("SLOT"), (void *)(MSG(38)));
                }
                font_printf(text);
            } else {
                if (menu->card == 0) {
                    memcard_replace_text((void *)text, (void *)(MSG(31)), (void *)("SLOT"), (void *)(MSG(37)));
                } else if (menu->card == 1) {
                    memcard_replace_text((void *)text, (void *)(MSG(31)), (void *)("SLOT"), (void *)(MSG(38)));
                }
                font_printf(text);
            }
#endif
            font_set_furigana_markup(0);
            font_set_furigana_offset_y(0.0f);
            return;
        }
    }

    /* no card in the slot */
    if (menu->card == 0) {
        if (menu->prev_card_present[0] == 0 && menu->card_present[0] == 0) {
            font_reset();
#if VERSION != VERSION_JPN
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_space_scale(0.5f);
                font_enable_flags(0x80000000);
            }
#endif
            font_enable_shadow();
            {
                GXColor yellow = {0xFF, 0xFF, 0xA0, 0x00};
                font_set_color(yellow);
            }
            font_set_scale(0.75f, 0.75f);
            font_set_pos(333.0f, 215.0f);
            font_set_align(9);
            font_set_spacing(0.0f, 8.0f);
            font_set_furigana_markup(1);
            font_set_furigana_offset_y(1.5f);
#if VERSION == VERSION_JPN
            font_printf(MSG(89));
#else
            memcard_replace_text((void *)text, (void *)(MSG(89)), (void *)("SLOT"), (void *)(MSG(37)));
            font_printf(text);
#endif
            font_set_furigana_markup(0);
            font_set_furigana_offset_y(0.0f);
            return;
        }
    } else if (menu->card == 1) {
        if (menu->prev_card_present[1] == 0 && menu->card_present[1] == 0) {
            font_reset();
#if VERSION != VERSION_JPN
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_space_scale(0.5f);
                font_enable_flags(0x80000000);
            }
#endif
            font_enable_shadow();
            {
                GXColor yellow = {0xFF, 0xFF, 0xA0, 0x00};
                font_set_color(yellow);
            }
            font_set_scale(0.75f, 0.75f);
            font_set_pos(333.0f, 215.0f);
            font_set_align(9);
            font_set_spacing(0.0f, 8.0f);
            font_set_furigana_markup(1);
            font_set_furigana_offset_y(1.5f);
#if VERSION == VERSION_JPN
            font_printf(MSG(89));
#else
            memcard_replace_text((void *)text, (void *)(MSG(89)), (void *)("SLOT"), (void *)(MSG(38)));
            font_printf(text);
#endif
            font_set_furigana_markup(0);
            font_set_furigana_offset_y(0.0f);
            return;
        }
    }

    /* keep the cursor inside the ten visible rows */
    if (*top > menu->cursor) {
        *top = menu->cursor;
    } else if (*top + 10 <= menu->cursor) {
        *top = menu->cursor - 9;
    }
#if VERSION == VERSION_PAL
    menu->count[0] = 0;
    menu->count[1] = 0;
    for (index = 0; index < 127; index++) {
        if (memcard_files[0][index].size != 0) {
            menu->count[0]++;
        }
        if (memcard_files[1][index].size != 0) {
            menu->count[1]++;
        }
    }
    menu->count[0]++;
    menu->count[1]++;
#endif
    first = *top;
    font_disable_shadow();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);

    for (i = 0; i < 10; i++) {
#if VERSION != VERSION_JPN
        /* the US/PAL-only row block below reads the file first */
        file = &list[first] + i;
#endif
        index = i + first;
        if (index >= menu->count[menu->card]) {
            continue;
        }
#if VERSION != VERSION_JPN
        if (MC_CORRUPT(*file) != 0 && index < menu->count[menu->card] - 1) {
            if (menu->cursor == index) {
                if (menu->state != 6) {
                    lit.r = 112.0 + (f64)(64.0 * WAVE(9));
                    lit.g = 112.0 + (f64)(64.0 * WAVE(9));
                    lit.b = 112.0 + (f64)(64.0 * WAVE(9));
                    lit.a = 0;
                } else {
                    GXColor grey = {0x70, 0x70, 0x70, 0x00};
                    lit = grey;
                }
                memcard_draw_rect(0x3C, ROW_Y(i) - 3, 0x222, 0x18, (void *)&lit, 0.09f);
            }
            {
                GXColor pink = {0xA0, 0x80, 0x80, 0x00};
                font_set_color(pink);
            }
            font_set_pos(86.0f, ROW_Y(i));
            font_printf_fit_width(100.0f, MSG(111));
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                font_set_color(white);
            }
            if (file->type != 0) {
                font_set_align(9);
                font_set_pos(73.0f, ROW_Y(i) + 8.399999999999999);
                font_set_scale(0.99f, 0.9f);
                font_printf("\x81\xA0");
                font_set_pos(VERSION_SELECT(73.0f, 72.0f, 73.0f), ROW_Y(i) + 8.399999999999999);
                font_set_scale(0.54f, 0.54f);
                font_set_spacing(-4.0f, 0.0f);
                font_printf_fit_width(16.0f, "%d", (file->size + 0x1FFF) >> 13);
                font_set_spacing(-2.0f, 0.0f);
                font_set_align(0);
                font_set_scale(0.7f, 0.7f);
                if (main_language != LANGUAGE_JAPANESE) {
                    font_set_spacing(-1.0f, 0.0f);
                }
            }
            continue;
        }
#endif

        if (menu->state != 6) {
            lit.r = 112.0 + (f64)(64.0 * WAVE(9));
            lit.g = 112.0 + (f64)(64.0 * WAVE(9));
            lit.b = 112.0 + (f64)(64.0 * WAVE(9));
            lit.a = 0;
        } else {
            GXColor grey = {0x70, 0x70, 0x70, 0x00};
            lit = grey;
        }
        if (menu->state == 5) {
            if (i + first == menu->count[menu->card] - 1) {
                memcard_draw_rect(0x40, ROW_Y(i) - 3, 0x222, 0x18, (void *)&lit, 0.09f);
                {
                    GXColor yellow = {0xFF, 0xFF, 0x40, 0x00};
                    font_set_color(yellow);
                }
            } else if (menu->mark_index == index && menu->card == menu->mark_card) {
                GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                font_set_color(cyan);
            } else {
                GXColor grey = {0x80, 0x80, 0x80, 0x00};
                font_set_color(grey);
            }
        } else if (menu->cursor == index) {
            memcard_draw_rect(0x3C, ROW_Y(i) - 3, 0x222, 0x18, (void *)&lit, 0.09f);
            {
                GXColor yellow = {0xFF, 0xFF, 0x40, 0x00};
                font_set_color(yellow);
            }
        } else {
            GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(white);
        }

#if VERSION == VERSION_JPN
        file = &list[first] + i;
#endif
        OSTicksToCalendarTime(OS_TIMER_CLOCK * (OSTime)file->time, &date);
        font_set_pos(86.0f, ROW_Y(i));
        if (file->type == 2) {
            font_set_scale(0.7f, 0.7f);
            {
                GXColor tint = {0xFF, 0xFF, 0xA0, 0xFF};
                font_set_color(tint);
            }
            font_printf_fit_width(VERSION_SELECT(55.0f, 115.0f, 55.0f), MSG(83));
            if (mode_current == MD_GAME) {
                ghost_a = file->info;
                ghost_b = NULL;
            } else {
                ghost_a = NULL;
                ghost_b = file->info;
            }
            if (ghost_a != NULL) {
                memcard_draw_car_icon(ghost_a->car_type, 0, 1, VERSION_SELECT(0xBE, 220, 0xBE), ROW_Y(i) - 1, 0.3f, 0.3f, 0.08f);
                memcard_draw_course_name(ghost_a->course, VERSION_SELECT(0x152, 360, 0x152), ROW_Y(i) + 3, 0.8f, 0.08f);
                memcard_draw_list_car_name(VERSION_SELECT(0xD5, 243, 0xD5), ROW_Y(i) + 9, 0.55f, ghost_a->car_type, ghost_a->is_custom, ghost_a->body_id, ghost_a->cockpit_id, ghost_a->booster_id, 0.0600000024f);
            }
            if (ghost_b != NULL) {
                memcard_draw_car_icon(ghost_b->car_type, 0, 1, VERSION_SELECT(0xBE, 220, 0xBE), ROW_Y(i) - 1, 0.3f, 0.3f, 0.08f);
                memcard_draw_course_name(ghost_b->course, VERSION_SELECT(0x152, 360, 0x152), ROW_Y(i) + 3, 0.8f, 0.08f);
                memcard_draw_list_car_name(VERSION_SELECT(0xD5, 243, 0xD5), ROW_Y(i) + 9, 0.55f, ghost_b->car_type, ghost_b->is_custom, ghost_b->body_id, ghost_b->cockpit_id, ghost_b->booster_id, 0.0600000024f);
            }
        } else if (file->type == 4) {
            {
                GXColor tint = {0xA0, 0xA0, 0xFF, 0xFF};
                font_set_color(tint);
            }
            font_set_scale(0.7f, 0.7f);
            font_printf_fit_width(VERSION_SELECT(55.0f, 115.0f, 55.0f), MSG(82));
            if (file->info != NULL) {
                packet = sprite_default_packet;
                packet.x = VERSION_SELECT(190.0f, 220.0f, 190.0f);
                packet.y = ROW_Y(i) - 1;
                packet.z = 0.08f;
                packet.scale_x = 0.3f;
                packet.scale_y = 0.3f;
                sprite_add_pixels(&packet, 5, 0x40, 0x40, file->info);
            }
        } else if (file->type == 5) {
            font_set_scale(0.7f, 0.7f);
            {
                GXColor tint = {0xFF, 0xA0, 0xA0, 0xFF};
                font_set_color(tint);
            }
            font_printf_fit_width(VERSION_SELECT(55.0f, 115.0f, 55.0f), MSG(81));
            key = &memcard_file_keys[menu->card][index];
            memcard_draw_mode_difficulty(key->race_mode, key->difficulty, VERSION_SELECT(0xBE, 220, 0xBE), ROW_Y(i) + 2, 0.55f);
            memcard_draw_course_name(key->course, VERSION_SELECT(0x152, 360, 0x152), ROW_Y(i) + 3, 0.8f, 0.08f);
        } else {
            font_set_scale(0.7f, 0.7f);
            font_set_pos(64.0f, ROW_Y(i));
            if (!(menu->options & 1)) {
                if ((menu->options & 4) && menu->state == 5) {
                    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                    font_set_color(white);
                } else {
                    GXColor grey = {0x80, 0x80, 0x80, 0xFF};
                    font_set_color(grey);
                }
            } else {
                GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                font_set_color(white);
            }
#if VERSION == VERSION_JPN
            font_printf("\220V\213K\215\354\220\254");
#else
            font_printf(MSG(106));
#endif
        }

        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            font_set_color(white);
        }
        if (file->type != 0) {
            font_set_align(9);
            font_set_pos(73.0f, ROW_Y(i) + 8.399999999999999);
            font_set_scale(0.99f, 0.9f);
            font_printf("\x81\xA0");
            font_set_pos(VERSION_SELECT(73.0f, 72.0f, 73.0f), ROW_Y(i) + 8.399999999999999);
            font_set_scale(0.54f, 0.54f);
            font_set_spacing(VERSION_SELECT(-4.0f, -6.0f, -4.0f), 0.0f);
            font_printf_fit_width(VERSION_SELECT(16.0f, 13.0f, 16.0f), "%d", (file->size + 0x1FFF) >> 13);
            font_set_spacing(-2.0f, 0.0f);
            font_set_align(0);
            font_set_scale(0.7f, 0.7f);
#if VERSION != VERSION_JPN
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_spacing(-1.0f, 0.0f);
            }
#endif
        }
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            font_set_color(white);
        }
        font_set_pos(460.0f, ROW_Y(i) + 2);
        font_set_scale(1.0f, 0.65f);
        if (file->type != 0) {
            font_printf_fit_width(130.0f, "%04d/%02d/%02d %02d:%02d", date.year, date.mon + 1, date.mday, date.hour,
                       date.min);
        }
    }

    /* scroll arrows */
    font_reset();
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
    }
#endif
    font_set_scale(0.75f, 0.75f);
    font_set_align(0);
    font_disable_shadow();
    if (menu->count[menu->card] > 10) {
        if (*top != 0) {
            font_set_pos(60.0 - (f64)(6.0 * WAVE(9)), (110.0 - (f64)(10.0 * WAVE(10))));
            {
                GXColor black = {0x00, 0x00, 0x00, 0x00};

                font_set_color((memcard_pulse_red_green(black)));
            }
            font_set_scale(0.5 * WAVE(9), 0.5f);
            font_print("\x81\xA3");
        }
        if (*top != menu->count[menu->card] - 10) {
            font_set_pos(60.0 + (f64)(6.0 * WAVE(9)), (320.0 + (f64)(10.0 * WAVE(10))));
            {
                GXColor black = {0x00, 0x00, 0x00, 0x00};

                font_set_color((memcard_pulse_red_green(black)));
            }
            font_set_scale(0.5 * WAVE(9), 0.5f);
            font_set_rotation(-0x8000);
            font_print("\x81\xA3");
        }
    }

    font_reset();
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
    }
#endif
    font_enable_shadow();
    {
        GXColor yellow = {0xFF, 0xFF, 0xA0, 0x00};
        font_set_color(yellow);
    }
    font_set_scale(0.75f, 0.75f);
    font_set_align(0);

    /* the options panel of the selected file */
    if (menu->state == 6) {
        shown = 0;
        for (i = 0; i < 4; i++) {
            if (menu->options & (1 << i)) {
                shown++;
            }
        }
        if (shown > 1) {
            s32 panel_y = (menu->cursor - *top) * 19 + 120;
            s32 lit_panel;

            font_set_pos(380.0f, panel_y);
            if (mode_current == MD_GAME && ((menu->flags & 0x20) || (VERSION != VERSION_JPN && (menu->flags & 4)))) {
                lit_panel = 1;
            } else {
                lit_panel = 0;
            }
            y = panel_y;
            for (i = 0; i < 4; i++) {
                lit.r = 112.0 + (f64)(64.0 * WAVE(9));
                lit.g = 112.0 + (f64)(64.0 * WAVE(9));
                lit.b = 112.0 + (f64)(64.0 * WAVE(9));
                lit.a = 0;
#if VERSION == VERSION_JPN
                if (lit_panel) {
                    if (menu->action & (1 << i)) {
                        memcard_draw_rect(0x17A, y, 0x38, 0x12, (void *)&lit, 0.065f);
                        {
                            GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                            font_set_color(cyan);
                        }
                    } else {
                        GXColor grey = {0x80, 0x80, 0x80, 0x00};
                        font_set_color(grey);
                    }
                } else if (menu->action & (1 << i)) {
                    memcard_draw_rect(0x17A, y, 0x38, 0x12, (void *)&lit, 0.065f);
                    {
                        GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                        font_set_color(cyan);
                    }
                } else {
                    GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(white);
                }
#else
                if (lit_panel) {
                    if (menu->count[menu->card] - 1 != menu->cursor) {
                        if (menu->action & (1 << i)) {
                            memcard_draw_rect(0x17A, y, VERSION_SELECT(0x38, 78, 0x38), 0x12, (void *)&lit, 0.065f);
                            {
                                GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                                font_set_color(cyan);
                            }
                        } else if (MC_CORRUPT(memcard_files[menu->card][menu->cursor]) != 0 &&
                                   menu->cursor < menu->count[menu->card] - 1) {
                            GXColor grey = {0x80, 0x80, 0x80, 0x00};
                            font_set_color(grey);
                        } else if (mode_current == MD_GAME && (menu->flags & 0x20)) {
                            GXColor grey = {0x80, 0x80, 0x80, 0x00};
                            font_set_color(grey);
                        } else {
                            GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                            font_set_color(white);
                        }
                    } else if (menu->action & (1 << i)) {
                        memcard_draw_rect(0x17A, y, VERSION_SELECT(0x38, 78, 0x38), 0x12, (void *)&lit, 0.065f);
                        {
                            GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                            font_set_color(cyan);
                        }
                    } else {
                        GXColor grey = {0x80, 0x80, 0x80, 0x00};
                        font_set_color(grey);
                    }
                } else
#if VERSION == VERSION_PAL
                if (menu->count[menu->card] - 1 != menu->cursor) {
                    if (menu->action & (1 << i)) {
                        memcard_draw_rect(0x17A, y, 78, 0x12, (void *)&lit, 0.065f);
                        {
                            GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                            font_set_color(cyan);
                        }
                    } else if (MC_CORRUPT(memcard_files[menu->card][menu->cursor]) != 0) {
                        GXColor grey = {0x80, 0x80, 0x80, 0x00};
                        font_set_color(grey);
                    } else {
                        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                        font_set_color(white);
                    }
                } else if (menu->action & (1 << i)) {
                    memcard_draw_rect(0x17A, y, 78, 0x12, (void *)&lit, 0.065f);
                    {
                        GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                        font_set_color(cyan);
                    }
                } else {
                    GXColor grey = {0x80, 0x80, 0x80, 0x00};
                    font_set_color(grey);
                }
#else
                if (menu->action & (1 << i)) {
                    memcard_draw_rect(0x17A, y, VERSION_SELECT(0x38, 78, 0x38), 0x12, (void *)&lit, 0.065f);
                    {
                        GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
                        font_set_color(cyan);
                    }
                } else {
                    GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(white);
                }
#endif
#endif
                if (menu->options & (1 << i)) {
                    if ((1 << i) & 1) {
                        #if VERSION == VERSION_PAL
                        font_printf_fit_width(75.0f, "%s\n", MSG(90));
#else
                        font_printf("%s\n", MSG(90));
#endif
                    } else if ((1 << i) & 2) {
                        #if VERSION == VERSION_PAL
                        font_printf_fit_width(75.0f, "%s\n", MSG(91));
#else
                        font_printf("%s\n", MSG(91));
#endif
                    } else if ((1 << i) & 4) {
                        #if VERSION == VERSION_PAL
                        font_printf_fit_width(75.0f, "%s\n", MSG(92));
#else
                        font_printf("%s\n", MSG(92));
#endif
                    } else if ((1 << i) & 8) {
#if VERSION == VERSION_JPN
                        font_printf("%s\n", MSG(93));
#else
                        font_printf_fit_width(VERSION_SELECT(53.0f, 75.0f, 53.0f), "%s\n", MSG(93));
#endif
                    }
                    y += 18;
                }
            }
            memcard_draw_frame(0x174, panel_y - 6, VERSION_SELECT(0x44, 90, 0x44), shown * 18 + 12, (void *)&frame);
        }
    }

    /* scroll bar */
    memcard_draw_scroll_bar(0x268, 0x70, 0.07f, 16.0f, 204.0f, (f32)*top / menu->count[menu->card],
               10.0f / menu->count[menu->card]);

    /* details of the file under the cursor */
#if VERSION != VERSION_JPN
    if (MC_CORRUPT(memcard_files[menu->card][menu->cursor]) != 0 &&
        menu->cursor < menu->count[menu->card] - 1) {
        memcard_draw_frame(0x26, 0x14A, 0x24E, 0x50, (void *)&frame);
        font_reset();
#if VERSION != VERSION_JPN
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
            font_enable_flags(0x80000000);
        }
#endif
        font_enable_shadow();
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(white);
        }
        font_set_scale(0.75f, 0.75f);
        font_set_align(0);
        font_set_pos(64.0f, 340.0f);
        font_printf("%s\n", MSG(112));
    } else
#endif
    {
        memcard_draw_frame(0x26, 0x14A, 0x24E, 0x50, (void *)&frame);
        font_reset();
#if VERSION != VERSION_JPN
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
            font_enable_flags(0x80000000);
        }
#endif
        font_enable_shadow();
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(white);
        }
        font_set_scale(0.75f, 0.75f);
        font_set_align(0);
        font_set_pos(VERSION_SELECT(64.0f, 54.0f, 64.0f), 340.0f);
        if (memcard_files[menu->card][menu->cursor].type == 2) {
            if (mode_current == MD_GAME) {
                ghost_a = memcard_files[menu->card][menu->cursor].info;
                ghost_b = NULL;
            } else {
                ghost_a = NULL;
                ghost_b = memcard_files[menu->card][menu->cursor].info;
            }
#if VERSION == VERSION_PAL
            font_printf_fit_width(100.0f, MSG(83));
#else
            font_printf("%s\n", MSG(83));
#endif
            if (ghost_a != NULL) {
                memcard_draw_car_icon(ghost_a->car_type, 0, 1, 0x166, 0x14A, 1.2f, 1.2f, 0.0600000024f);
                memcard_draw_course_title(ghost_a->course, 0xFD, 0x15E, 0.75f, 0.0600000024f);
                memcard_draw_time(ghost_a->min, ghost_a->sec, ghost_a->ms, 0x214, 0x176, 1.0f, 0.0600000024f);
                if (mode_current == MD_GAME) {
                    memcard_draw_detail_car_name(0x214, 0x160, 0.6f, ghost_a->car_type, ghost_a->is_custom, ghost_a->body_id, ghost_a->cockpit_id, ghost_a->booster_id, 0.0600000024f);
                } else if (ghost_a->car_type >= 0x29 && ghost_a->is_custom != 0) {
                    sels_disp_car_name_by_parts(0x214, 0x160, 10, ghost_a->car_type, 0.65f, 0.65f,
                                main_language, ghost_a->body_id, ghost_a->cockpit_id, ghost_a->booster_id, 0.0600000024f);
                } else {
                    sels_disp_car_name_z(0x214, 0x160, 10, ghost_a->car_type, 0.65f, 0.65f, main_language, 0, 0, 0.0600000024f);
                }
            }
            if (ghost_b != NULL) {
                memcard_draw_car_icon(ghost_b->car_type, 0, 1, 0x166, 0x14A, 1.2f, 1.2f, 0.0600000024f);
                memcard_draw_course_title(ghost_b->course, 0xFD, 0x15E, 0.75f, 0.0600000024f);
                memcard_draw_time(ghost_b->min, ghost_b->sec, ghost_b->ms, 0x214, 0x176, 1.0f, 0.0600000024f);
                if (mode_current == MD_GAME) {
                    memcard_draw_detail_car_name(0x214, 0x160, 0.6f, ghost_b->car_type, ghost_b->is_custom, ghost_b->body_id, ghost_b->cockpit_id, ghost_b->booster_id, 0.0600000024f);
                } else if (ghost_b->car_type >= 0x29 && ghost_b->is_custom != 0) {
                    sels_disp_car_name_by_parts(0x214, 0x160, 10, ghost_b->car_type, 0.65f, 0.65f,
                                main_language, ghost_b->body_id, ghost_b->cockpit_id, ghost_b->booster_id, 0.0600000024f);
                } else {
                    sels_disp_car_name_z(0x214, 0x160, 10, ghost_b->car_type, 0.65f, 0.65f, main_language, 0, 0, 0.0600000024f);
                }
            }
        } else if (memcard_files[menu->card][menu->cursor].type == 4) {
            if (memcard_files[menu->card][menu->cursor].info != NULL) {
                packet = sprite_default_packet;
                packet.x = 308.0f;
                packet.y = 337.0f;
                packet.z = 0.0600000024f;
                packet.scale_x = 1.0714285f;
                packet.scale_y = 1.0714285f;
                sprite_add_pixels(&packet, 5, 0x40, 0x40, memcard_files[menu->card][menu->cursor].info);
#if VERSION == VERSION_PAL
                font_printf_fit_width(150.0f, MSG(82));
#else
                font_printf(MSG(82));
#endif
            }
        } else if (memcard_files[menu->card][menu->cursor].type == 5) {
#if VERSION == VERSION_PAL
            font_printf_fit_width(100.0f, MSG(81));
#else
            font_printf(MSG(81));
#endif
            key = &memcard_file_keys[menu->card][menu->cursor];
            memcard_draw_course_title(key->course, 0xFD, 0x15E, 0.75f, 0.0600000024f);
            memcard_draw_car_icon(key->car_type, i, 1, 0x16A, 0x14A, 1.2f, 1.2f, 0.0600000024f);
            if (mode_current == MD_GAME) {
                memcard_draw_detail_car_name(0x214, 0x172, 0.6f, key->car_type, key->is_custom, key->body_id, key->cockpit_id, key->booster_id, 0.0600000024f);
            } else if (key->car_type >= 0x29 && key->is_custom != 0) {
                sels_disp_car_name_by_parts(0x214, 0x172, 10, key->car_type, 0.65f, 0.65f,
                            main_language, key->body_id, key->cockpit_id, key->booster_id, 0.0600000024f);
            } else {
                sels_disp_car_name_z(0x214, 0x172, 10, key->car_type, 0.65f, 0.65f, main_language, 0, 0, 0.0600000024f);
            }
        } else if (!(menu->options & 1)) {
            if ((menu->options & 4) && menu->state == 5) {
                {
                    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                    font_set_color(white);
                }
#if VERSION == VERSION_JPN
                font_printf("\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\265\202\334\202\267\201B");
#else
                font_printf(MSG(107));
#endif
            } else {
                {
                    GXColor grey = {0x80, 0x80, 0x80, 0xFF};
                    font_set_color(grey);
                }
#if VERSION == VERSION_JPN
                font_printf("\220V\213K\202\311\203t\203@\203C\203\213\215\354\220\254\202\305\202\253\202\334\202\271\202\361\201B");
#else
                font_printf(MSG(108));
#endif
            }
        } else {
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                font_set_color(white);
            }
#if VERSION == VERSION_JPN
            font_printf("\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\265\202\334\202\267\201B");
#else
            font_printf(MSG(107));
#endif
        }
    }
    memcard_file_menu_wave_frames++;
}


#undef MSG
#undef WAVE
#undef ROW_Y

/* VIEWS */

/* Draws a 3x2 sliced frame: corner tiles of 8 pixels, stretched middle. */

void memcard_draw_tab(s32 x, s32 y, s32 width, s32 height, GXColor *color) {
    s32 w;
    s32 h;
    s32 right;
    f32 scaleW;
    f32 scaleH;
    FontDrawPacket pkt;

    w = width - 16;
    h = height - 8;
    if (w < 0) {
        w = 0;
    }
    if (h < 0) {
        h = 0;
    }
    pkt = sprite_default_packet;
    pkt.image = 12;
    pkt.color_add = *color;
    pkt.z = 0.11f;

    pkt.u0 = 0.0f;
    pkt.u1 = 0.33333334f;
    pkt.v0 = 0.0f;
    pkt.v1 = 0.33333334f;
    pkt.x = x;
    pkt.y = y;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    SprToBuf(&pkt);

    pkt.u0 = 0.33333334f;
    pkt.u1 = 0.6666667f;
    pkt.v0 = 0.0f;
    pkt.v1 = 0.33333334f;
    pkt.x = x + 8;
    pkt.y = y;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    scaleW = w / 8.0f;
    pkt.scale_x *= scaleW;
    SprToBuf(&pkt);

    pkt.u0 = 0.6666667f;
    pkt.u1 = 1.0f;
    pkt.v0 = 0.0f;
    pkt.v1 = 0.33333334f;
    right = (((x) + (8)) + w);
    pkt.x = right;
    pkt.y = y;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    SprToBuf(&pkt);

    pkt.u0 = 0.0f;
    pkt.u1 = 0.33333334f;
    pkt.v0 = 0.33333334f;
    pkt.v1 = 0.6666667f;
    pkt.x = x;
    pkt.y = y + 8;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    scaleH = h / 8.0f;
    pkt.scale_y *= scaleH;
    SprToBuf(&pkt);

    pkt.u0 = 0.33333334f;
    pkt.u1 = 0.6666667f;
    pkt.v0 = 0.33333334f;
    pkt.v1 = 0.6666667f;
    pkt.x = x + 8;
    pkt.y = y + 8;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    pkt.scale_x *= scaleW;
    pkt.scale_y *= scaleH;
    SprToBuf(&pkt);

    pkt.u0 = 0.6666667f;
    pkt.u1 = 1.0f;
    pkt.v0 = 0.33333334f;
    pkt.v1 = 0.6666667f;
    pkt.x = right;
    pkt.y = y + 8;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    pkt.scale_y *= scaleH;
    SprToBuf(&pkt);
}


/* MWCC may commute a constant to the left of a product; routing the product
 * through a helper keeps retail's operand order. */


/* Draws a nine-slice style frame: left edge, bottom-left corner, bottom edge, then the
 * two halves of the top edge, then the interior fill. */

void memcard_draw_frame_left(s32 x, s32 y, s32 width, s32 height, GXColor *color, s32 flip) {
    f32 inner_w;
    f32 half_w;
    FontDrawPacket packet;
    s32 bottom;
    s32 inner_width;
    s32 inner_height;

    inner_width = width - 8;
    inner_height = height - 8;
    if (inner_width < 0) {
        inner_width = 0;
    }
    if (inner_height < 0) {
        inner_height = 0;
    }
    packet = sprite_default_packet;
    packet.image = 0xC;
    packet.color_add = *color;
    packet.z = 0.11f;
    packet.u0 = 0.0f;
    packet.scale_y = 0.33333334f;
    packet.u1 = 0.33333334f;
    packet.v0 = 0.33333334f;
    packet.v1 = 0.6666667f;
    packet.x = x;
    packet.y = y;
    packet.scale_x = 0.33333334f;
    packet.scale_y *= inner_height / 8.0f;
    SprToBuf(&packet);

    bottom = y + inner_height;
    packet.u0 = 0.0f;
    packet.u1 = 0.33333334f;
    packet.v0 = 0.6666667f;
    packet.v1 = 1.0f;
    packet.x = x;
    packet.y = bottom;
    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    SprToBuf(&packet);

    packet.scale_x = 0.33333334f;
    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.6666667f;
    packet.v1 = 1.0f;
    packet.x = (x + 8);
    packet.y = bottom;
    inner_w = inner_width / 8.0f;
    packet.scale_y = 0.33333334f;
    packet.scale_x *= inner_w;
    SprToBuf(&packet);

    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.0f;
    packet.v1 = 0.33333334f;
    if (flip == 0) {
        packet.x = (x + (inner_width + 8) / 2 + 1);
    } else {
        packet.x = (x + 2);
    }
    packet.y = y;
    packet.z -= 0.01f;
    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    half_w = (inner_width + 8) / 8.0f / 2.0f;
    packet.scale_x *= half_w;
    SprToBuf(&packet);

    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.33333334f;
    packet.v1 = 0.6666667f;
    if (flip == 0) {
        packet.x = (x + 2);
    } else {
        packet.x = (x + (inner_width + 8) / 2 + 1);
    }
    packet.y = y;
    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    packet.scale_x *= half_w;
    SprToBuf(&packet);

    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.33333334f;
    packet.v1 = 0.6666667f;
    packet.x = (x + 8);
    packet.y = (y + 8);
    packet.scale_x *= inner_w;
    packet.scale_y *= (inner_height - 8) / 8.0f;
    packet.z = 0.11f;
    SprToBuf(&packet);
}

#undef GAME_MAIN_REL_MEMCARD_TYPES_H

/* VIEWS */


void memcard_draw_frame_right(s32 frame_x, s32 frame_y, s32 frame_width, s32 frame_height, GXColor *frame_color)
{
	s32 w = frame_width - 8;
	s32 x0 = frame_x;
	s32 y0 = frame_y;
	s32 h = frame_height - 16;
	f32 ws, hs;
	FontDrawPacket p;

	if (w < 0) {
		w = 0;
	}
	if (h < 0) {
		h = 0;
	}
	p = sprite_default_packet;

	p.image = 12;
	p.color_add = *frame_color;
	p.z = 0.11f;
	p.scale_x = 0.33333334;
	p.u0 = 0.33333334;
	p.u1 = 0.6666667;
	p.v0 = 0.0;
	p.v1 = 0.33333334;
	p.x = x0;
	p.y = y0;
	p.scale_y = 0.33333334;
	ws = w / 8.0f;
	p.scale_x *= ws;
	SprToBuf(&p);

	w = x0 + w;
	p.u0 = 0.6666667;
	p.u1 = 1.0;
	p.v0 = 0.0;
	p.v1 = 0.33333334;
	p.x = w;
	p.y = y0;
	p.scale_x = 0.33333334;
	p.scale_y = 0.33333334;
	SprToBuf(&p);

	p.u0 = 0.6666667;
	p.u1 = 1.0;
	p.scale_y = 0.33333334;
	p.v0 = 0.33333334;
	p.v1 = 0.6666667;
	p.x = w;
	p.y = (y0 + 8);
	p.scale_x = 0.33333334;
	hs = h / 8.0f;
	p.scale_y *= hs;
	SprToBuf(&p);

	h = (((y0) + (8)) + h);
	p.u0 = 0.6666667;
	p.u1 = 1.0;
	p.v0 = 0.6666667;
	p.v1 = 1.0;
	p.x = w;
	p.y = h;
	p.scale_x = 0.33333334;
	p.scale_y = 0.33333334;
	SprToBuf(&p);

	p.scale_x = 0.33333334;
	p.u0 = 0.33333334;
	p.u1 = 0.6666667;
	p.v0 = 0.6666667;
	p.v1 = 1.0;
{
	p.x = (f32)x0;
}
	p.y = h;
	p.scale_y = 0.33333334;
	p.scale_x *= ws;
	SprToBuf(&p);

	p.scale_x = 0.33333334;
	p.scale_y = 0.33333334;
	p.u0 = 0.33333334;
	p.u1 = 0.6666667;
	p.v0 = 0.33333334;
	p.v1 = 0.6666667;
	p.x = x0;
	p.y = (y0 + 8);
	p.scale_x *= ws;
	p.scale_y *= hs;
	SprToBuf(&p);
}


void memcard_draw_frame(s32 x, s32 y, s32 width, s32 height, u32 *tint) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = 0xC;
    packet.color_add = *(GXColor *)tint;
    packet.z = 0.07f;
    packet.x = x;
    packet.y = y;
    sprite_draw_nine_slice(&packet, width, height, 8.0f, 8.0f);
}

void memcard_draw_rect(s32 x, s32 y, s32 width, s32 height, u32 *color, f32 z) {
    FontDrawPacket data;
    f32 oneEighth;

    data = sprite_default_packet;
    data.image = 0xC;
    data.color_add = *(GXColor *)color;
    data.z = z;
    data.x = x;
    data.y = y;
    data.u0 = 0.3333333432674408f;
    data.u1 = 0.6666666865348816f;
    data.v0 = 0.3333333432674408f;
    data.v1 = 0.6666666865348816f;
    oneEighth = 0.125f;
    data.scale_x = 0.3333333432674408f * width * oneEighth;
    data.scale_y = 0.3333333432674408f * height * oneEighth;
    SprToBuf(&data);
}

/* VIEWS */

void memcard_draw_car_icon(s32 index, s32 cell, s32 mode, s32 x, s32 y, f32 scale_x, f32 scale_y, f32 z) {
    FontDrawPacket packet;
    s32 n;
    s32 col;
    s32 row;
    s16 state = mode_current;

    if (state != MD_REPLAY && (u16)(state - MD_GAME) > MD_OPTION - MD_GAME) {
        return;
    }
    if (state == MD_GAME && bitmap_is_loaded(0x97) == 0) {
        return;
    }
    n = index >= 41 ? 41 : index;
    packet = sprite_default_packet;
    if (mode_current == MD_OPTION || mode_current == MD_REPLAY) {
        packet.image = 0x9012;
    } else {
        packet.image = VERSION_SELECT(0x973A, 0x973A, 0x9739);
    }
    row = n / 6;
    col = n - row * 6;
    packet.u0 = 0.16666667f * col;
    packet.u1 = 0.16666667f * (col + 1);
    packet.v0 = 0.14285715f * row;
    packet.v1 = 0.14285715f * (row + 1);
    packet.x = x;
    packet.y = y;
    packet.scale_x = 0.16666667f * scale_x;
    packet.scale_y = 0.14285715f * scale_y;
    packet.z = z;
    if (mode == 2 && cell == 1) {
        cell = 3;
    }
    if (mode >= 2) {
        packet.scale_x = packet.scale_x / 2.0f;
        packet.scale_y = packet.scale_y / 2.0f;
        packet.x = packet.x + ((cell % 2) * 38);
        packet.y = packet.y + ((cell / 2) * 38);
    }
    SprToBuf(&packet);
}


static const f32 C_1C8 = 0.0f;

static const f32 C_1E0 = 1.0f;

static const f32 C_23C = 0.5f;

static const f32 C_540 = 16.0f;

static const f32 C_5D4 = 22.0f;

static const f32 C_5D8 = 24.0f;

static const f32 C_5DC = 2.0f;

static const f32 C_5E0 = 38.0f;

void memcard_draw_course_title(s32 course, s32 x, s32 y, f32 text_scale, f32 z) {
    f32 size;
    f32 font_scale;

    size = C_5D4 * text_scale;
    font_reset();
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(C_23C);
        font_enable_flags(0x80000000);
    }
#endif
    font_set_type(8);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(C_1C8);
    font_enable_flags(0x80000000);
    font_set_align(1);
    font_scale = size / C_5D8;
    font_set_scale(font_scale, font_scale);
    font_set_spacing(C_5DC, C_1C8);
    font_set_pos(x, y);
    font_set_z(z);
    font_print(background_venue_names[background_index_by_course[course]]);

    size = C_540 * text_scale;
    font_reset();
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(C_23C);
        font_enable_flags(0x80000000);
    }
#endif
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(C_1E0);
    font_enable_flags(0x80000000);
    font_set_align(1);
    font_set_spacing(C_5DC, C_1C8);
    font_scale = size / C_5D8;
    font_set_scale(font_scale, font_scale);
    size = C_5E0 * text_scale;
    font_set_pos(x, y + size);
    font_set_z(z);
    font_print(background_course_names_by_language[course][main_language]);
}

/* VIEWS */

/* parameter order from the callers (BC310 passes the two ints in r4/r5 and the floats in f1/f2) */
void memcard_draw_course_name(s32 course, s32 x, s32 y, f32 text_scale, f32 z)
{
    GXColor color = {0xB0, 0xFF, 0xB0, 0x00};

    font_set_color(&color);

    font_set_scale(16.0f * text_scale / 24.0f, 16.0f * text_scale / 24.0f);

    font_set_pos(x, y);

    font_set_z(z);

    font_print_fit_width(VERSION_SELECT(100.0f, 70.0f, 100.0f),
               (const char *)background_course_names_by_language[course][main_language]);
}

/* VIEWS */
void memcard_draw_time(s32 min, s32 sec, s32 ms, s32 x, s32 y, f32 text_scale, f32 z) {
    font_reset();

#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags((s32)0x80000000);
    }
#endif

    font_set_type(6);
    font_enable_flags((s32)0x80000000);
    font_set_align(1);
    font_set_scale(0.9f * text_scale, (1.2 * text_scale));
    font_set_spacing(2.0f, 0.0f);
    font_set_pos(x, y);
    font_set_z(z);
    font_printf("%02d'%02d\"%03d", min, sec, ms);
}

/* VIEWS */

#define CLAMP01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))

#define X (4.0f + track_height * CLAMP01(scroll_ratio))

void memcard_draw_scroll_bar(s32 x, s32 y, f32 z, f32 width, f32 height, f32 scroll_ratio, f32 visible_ratio) {
    FontDrawPacket dst;
    s32 bar_left;
    s32 bar_top;
    f32 track_bottom;
    f32 track_height;
    f32 thumb_height;
    f32 thumb_offset;

    bar_left = x;
    bar_top = y;
    track_bottom = height - 4.0f;
    track_height = track_bottom - 4.0f;
    dst = sprite_default_packet;
    dst.image = 12;
    dst.x = (s16)bar_left;
    dst.y = (s16)bar_top;
    dst.z = z;
    dst.flags = 6;
    sprite_draw_nine_slice_margins(&dst, width, height, 7.0f, 7.0f, 7.0f, 7.0f);

    thumb_height = track_height * CLAMP01(visible_ratio);
    dst = sprite_default_packet;
    dst.image = 0;
    dst.x = (s16)bar_left;
    thumb_offset = (X < 4.0f) ? 4.0f : ((X > (track_bottom - thumb_height)) ? (track_bottom - thumb_height) : X);
    dst.y = (s16)bar_top + thumb_offset;
    dst.z = z - 0.01f;
    dst.flags = 6;
    sprite_draw_nine_slice(&dst, 12.0f, thumb_height, 5.0f, 5.0f);
}

/* memcard.c's .data objects this function uses, at their retail offsets, so MWCC addresses them off one section
 * base; the fzgx_pool_gap_ objects span the retail objects in between */

/* per language: "VS BATTLE", "GRAND PRIX", "TIME ATTACK" */

/* per language: "Novice", "Standard", "Expert", "Master" */

void memcard_draw_mode_difficulty(u8 a, u8 b, s32 x, s32 y, f32 scale) {
    /* PAL shows the English names for its four other languages; Japan only has the Japanese ones */
    static char *memcard_race_mode_names[6][3] = {
#if VERSION == VERSION_JPN
        {"", "", ""},
        {"", "", ""},
        {"", "", ""},
        {"", "", ""},
        {"", "", ""},
#else
        {"VS BATTLE", "GRAND PRIX", "TIME ATTACK"},
#if VERSION == VERSION_PAL
        {"VS BATTLE", "GRAND PRIX", "TIME ATTACK"},
        {"VS BATTLE", "GRAND PRIX", "TIME ATTACK"},
        {"VS BATTLE", "GRAND PRIX", "TIME ATTACK"},
        {"VS BATTLE", "GRAND PRIX", "TIME ATTACK"},
#else
        {"", "", ""},
        {"", "", ""},
        {"", "", ""},
        {"", "", ""},
#endif
#endif
        {"VS\203o\203g\203\213", "\203O\203\211\203\223\203v\203\212", "\203^\203C\203\200\203A\203^\203b\203N"},
    };
    static char *memcard_class_names[6][4] = {
#if VERSION == VERSION_JPN
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
#else
        {"Novice", "Standard", "Expert", "Master"},
#if VERSION == VERSION_PAL
        {"Novice", "Standard", "Expert", "Master"},
        {"Novice", "Standard", "Expert", "Master"},
        {"Novice", "Standard", "Expert", "Master"},
        {"Novice", "Standard", "Expert", "Master"},
#else
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
#endif
#endif
        {"\203m\201[\203r\203X", "\203X\203^\203\223\203_\201[\203h", "\203G\203L\203X\203p\201[\203g", "\203}\203X\203^\201["},
    };
    if (a <= 2 && b <= 3) {
        font_set_pos(x, y);
        {
            GXColor color = {0xFF, 0xB0, 0xB0, 0xFF};
            font_set_color(&color);
        }
        font_set_scale(scale, scale);
        if (a == 1) {
            font_printf_fit_width(VERSION_SELECT(117.0f, 97.0f, 117.0f), VERSION_SELECT("%s(%s)", "%s (%s)", "%s(%s)"), memcard_race_mode_names[main_language][a], memcard_class_names[main_language][b]);
        } else {
            font_printf_fit_width(VERSION_SELECT(117.0f, 97.0f, 117.0f), memcard_race_mode_names[main_language][a]);
        }
    }
}


#undef CLAMP01
#undef X

void memcard_draw_list_car_name(s32 a, s32 b, f32 value, s32 c, s32 d, s32 e, s32 f, s32 g, f32 unused) {
    GXColor color = {0xFF, 0xFF, 0xA0, 0xFF};
    MemcardCarNameBuf name_buf;

    font_set_color(&color);
    font_set_align(8);
    font_set_pos(a, b);
    font_set_scale(value, value);
    font_set_z((0.0600000024f));

    if ((u8)c >= 0x29 && (u8)d != 0) {
        parts_get_car_name(e, f, g, name_buf.w, main_language);
        font_printf_fit_width(VERSION_SELECT(100.0f, 95.0f, 100.0f), (void *)name_buf.w);
    } else {
        car_get_name(c, main_language, name_buf.w);
        font_printf_fit_width(VERSION_SELECT(100.0f, 92.0f, 100.0f), (void *)name_buf.w);
    }
}

/* VIEWS */

void memcard_draw_detail_car_name(s32 x, s32 y, f32 value, u32 car_type, u32 is_custom, u32 body_id, u32 cockpit_id, u32 booster_id, f32 unused) {
    u8 buffer[0x40];

    font_reset();

#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale((0.5f));
        font_enable_flags(-2147483648);
    }
#endif

    font_disable_shadow();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param((1.0f));
    {
        GXColor color = {0xFF, 0xFF, 0xA0, 0xFF};
        font_set_color(&color);
    }
    font_set_align(9);
    font_set_pos(x, y);
    font_set_scale(value, value);
    font_set_spacing((-2.0f), (0.0f));

#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_spacing((-1.0f), (0.0f));
    }
#endif

    font_set_z((0.0600000024f));

    if ((u8)car_type >= 0x29 && (u8)is_custom != 0) {
        parts_get_car_name((u8)body_id, (u8)cockpit_id, (u8)booster_id, (void *)buffer, main_language);
        font_printf_fit_width(120.0f, (void *)buffer);
    } else {
        car_get_name((u8)car_type, main_language, (void *)buffer);
        font_printf_fit_width(120.0f, (void *)buffer);
    }
}

void memcard_start_file_action(MemcardFileMenu *obj) {
    u64 time;
    void *first;
    void *second;

    time = OSGetTime();
    memcard_saved_file_time = (s64)time / OS_TIMER_CLOCK;

    if (obj->card != -1 && obj->cursor != -1) {
        first = (u8 *)memcard_files + obj->card * sizeof(memcard_files[0]) + obj->cursor * sizeof(McFile);
    } else {
        first = 0;
    }

    if (obj->mark_card != -1 && obj->mark_index != -1) {
        second = (u8 *)memcard_files + obj->mark_card * sizeof(memcard_files[0]) + obj->mark_index * sizeof(McFile);
    } else {
        second = 0;
    }

    switch (obj->action) {
    case 1:
        memcard_start_file_save((void *)obj, (void *)first, (void *)second);
        break;
    case 2:
        memcard_load_selected_file((void *)obj, first, second);
        break;
    case 4:
        memcard_start_file_copy((void *)obj, (void *)first, (void *)second);
        break;
    case 8:
        memcard_start_file_delete((void *)obj, (void *)first, (void *)second);
        break;
    }
}

/* VIEWS */
void memcard_start_file_save(MemcardFileMenu *menu, McFile *first, McFile *second) {
    u8 *buf;
    u32 size2;
    u8 small;
    s32 size;
    void *icon;
    char date[0x100];
    FileInfo file;
    MemcardRequest request;
    CalTime ct;
    char name[0x20];

    size = (menu->size + 0x405F) & ~0x1FFF;
    if (size >= 0x6000) {
        small = 0;
        memcard_menu_buffer = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, size, (void *)((const char *)"memcard.c"), MC_LINE(0x316F)));
    } else {
        small = 1;
        memcard_menu_buffer = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, 0x6000, (void *)((const char *)"memcard.c"), MC_LINE(0x3172)));
    }
    buf = memcard_menu_buffer;
    OSTicksToCalendarTime(OSGetTime(), (void *)&ct);

    switch (menu->file_type) {
    case 2:
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        if (menu->count[menu->mark_card] - 1 != menu->mark_index) {
            strcpy((void *)name, (void *)memcard_files[menu->mark_card][menu->mark_index].name);
        } else {
            sprintf(name, (const char *)"%08x%08x", (u32)(OSGetTime() >> 32), (u32)OSGetTime());
        }
        size2 = 0x3EA8;
        { char **names = ((char **)memcard_ghost_file_paths);
        if (load_open(names[main_language], &file) != 0) {
            load_read(&file, buf + 0x60, 0x2000, 0);
            load_close(&file);
        }}
        break;
    case 4:
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        size2 = menu->size;
        if (menu->count[menu->mark_card] - 1 != menu->mark_index) {
            strcpy((void *)name, (void *)memcard_files[menu->mark_card][menu->mark_index].name);
        } else {
            sprintf(name, (const char *)"%05X%05X%06X%08X", size2, size2, (u32)(((OSGetTime() >> 32) << 2) >> 2), OSGetTick());
        }
        { char **names = ((char **)memcard_emblem_file_paths);
        if (load_open(names[main_language], &file) != 0) {
            load_read(&file, buf + 0x60, 0x2000, 0);
            load_close(&file);
        }}
        icon = memcard_scale_texture((void *)menu->buffer, 0x40, 0x40, 0.5f);
        memcard_blit_texture((void *)(buf + 0x60), 0x60, 0x20, (void *)icon, 0x20, 0x20, 0x40, 0);
        mem_util_copy(buf + 0x1860, icon, 0x800);
        alloc_free_to_heap(__OSCurrHeap, icon, (const char *)"memcard.c", MC_LINE(0x31A3));
        break;
    case 5:
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        sprintf(name, (const char *)"%08X", menu->size);
        if (small) {
            size2 = 0x3F80;
        } else {
            size2 = menu->size;
        }
        sprintf(name, (const char *)"%s%05X%08X", name, (u32)(((OSGetTime() >> 32) << 12) >> 12), OSGetTick());
        { char **names = ((char **)memcard_replay_file_paths);
        if (load_open(names[main_language], &file) != 0) {
            load_read(&file, buf + 0x60, 0x2000, 0);
            load_close(&file);
        }}
        break;
    }

    strncpy((void *)((char *)(buf + 0x24)), (void *)date, 0x20);
    sprintf(memcard_saved_file_name, (const char *)"%s", name);
    memcard_saved_file_type = second->type;
    memcard_saved_file_size = (size2 + 0x405F) & ~0x1FFF;
    mem_util_copy(buf + 0x2060, menu->buffer, menu->size);
    mem_util_set(&request, 0, sizeof(request));
    request.file_type = menu->file_type;
    request.size = size2;
    request.buffer = memcard_menu_buffer;
    request.name = memcard_saved_file_name;
    request.comment = date;
    memcard_start_request(0, menu->card, &request);
}

/* VIEWS */
// Parses the entry's hexadecimal size field and reallocates the request buffer.

void memcard_load_selected_file(MemcardFileMenu *menu, void *unused1, void *unused2) {
    McFile *entry;

    entry = &memcard_files[menu->mark_card][menu->mark_index];
    if (entry->type == 2) {
        menu->size = 0x3ea8;
    } else if (entry->type == 4) {
        menu->size = memcard_parse_hex((u8 *)entry->name, 5);
    } else if (entry->type == 5) {
        menu->size = memcard_parse_hex((u8 *)entry->name, 8);
    }

    if (menu->buffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, menu->buffer, "memcard.c", MC_LINE(0x31ea));
        menu->buffer = 0;
    }
    if (entry->info != 0) {
        menu->buffer = alloc_zeroed_from_heap(__OSCurrHeap, menu->size, "memcard.c", MC_LINE(0x31ef));
        mem_util_copy(menu->buffer, entry->info, menu->size);
    } else {
        menu->buffer = 0;
    }
}

/* VIEWS */
void memcard_start_file_copy(MemcardFileMenu *menu, McFile *first, McFile *second) {
    void *icon;
    u32 c;
    s32 i;
    u32 size;
    u8 *buf;
    char name[0x100];
    char date[0x100];
    FileInfo file;
    MemcardRequest request;
    CalTime ct;

    size = second->size >= 0x6000 ? second->size : 0x6000;
    memcard_menu_buffer = buf = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, size, (void *)((const char *)"memcard.c"), MC_LINE(0x320C)));
    OSTicksToCalendarTime(OSGetTime(), (void *)&ct);

    if (second->type == 2) {
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        sprintf(name, (const char *)"%08x%08x", (u32)(OSGetTime() >> 32), (u32)OSGetTime());
        size = 0x3EA8;
        if (load_open(((char **)memcard_ghost_file_paths)[main_language], &file) != 0) {
            load_read(&file, buf + 0x60, 0x2000, 0);
            load_close(&file);
        }
    } else if (second->type == 4) {
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        size = 0;
        for (i = 0; i < 5; i++) {
            c = ((u8 *)second->name)[i];
            if (c >= 'A' && c <= 'F') {
                c -= 0x37;
            } else {
                c -= 0x30;
            }
            size += c << ((4 - i) * 4);
        }
        sprintf(name, (const char *)"%05X%05X%06X%08X", size, size, (u32)(((OSGetTime() >> 32) << 2) >> 2), OSGetTick());
        if (load_open(((char **)memcard_emblem_file_paths)[main_language], &file) != 0) {
            load_read(&file, buf + 0x60, 0x2000, 0);
            load_close(&file);
        }
        icon = memcard_scale_texture(second->info, 0x40, 0x40, 0.5f);
        memcard_blit_texture((void *)(buf + 0x60), 0x60, 0x20, (void *)icon, 0x20, 0x20, 0x40, 0);
        mem_util_copy(buf + 0x1860, icon, 0x800);
        alloc_free_to_heap(__OSCurrHeap, icon, (const char *)"memcard.c", MC_LINE(0x322E));
    } else {
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        strncpy((void *)name, (void *)((char *)second->name), 8);
        name[8] = 0;
        size -= 0x2060;
        sprintf(name, (const char *)"%s%05X%08X", name, (u32)(((OSGetTime() >> 32) << 12) >> 12), OSGetTick());
        if (load_open(((char **)memcard_replay_file_paths)[main_language], &file) != 0) {
            load_read(&file, buf + 0x60, 0x2000, 0);
            load_close(&file);
        }
    }

    strncpy((void *)((char *)(buf + 0x24)), (void *)date, 0x20);
    sprintf(memcard_saved_file_name, (const char *)"%s", name);
    memcard_saved_file_type = second->type;
    memcard_saved_file_size = (size + 0x405F) & ~0x1FFF;
    if (second->info != 0) {
        OSReport((const char *)"mem_size: %d\n", size);
        mem_util_copy(buf + 0x2060, second->info, size);
    }
    mem_util_set(&request, 0, sizeof(request));
    request.file_type = second->type;
    request.size = size;
    request.buffer = memcard_menu_buffer;
    request.name = name;
    request.comment = date;
    memcard_start_request(0, menu->card, &request);
}


void memcard_start_file_delete(MemcardFileMenu *object, McFile *data, void *unused2) {
    MemcardRequest local;

    mem_util_set(&local, 0, sizeof(local));
    local.file_type = data->type;
    local.name = data->name;
    memcard_start_request(5, (u8)object->card, &local);
}

/* VIEWS */
#define memcard_file_keys (*(McFileKeyWords (*)[2][127])&memcard_file_keys)
/* sort the used entries of one card by their unk_28 key (bubble sort), names alongside */

static inline void memcard_sort_slot_files_by_time(McFile *entries, McFileKeyWords *keys) {
    McFile swap_entry;
    McFileKeyWords swap_key;
    s32 j;
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 127; i++) {
        if (entries[i].size != 0) {
            count++;
        }
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (entries[i].time > entries[j].time) {
                swap_entry = entries[i];
                entries[i] = entries[j];
                entries[j] = swap_entry;
                swap_key = keys[i];
                keys[i] = keys[j];
                keys[j] = swap_key;
            }
        }
    }
}

void memcard_finish_file_action(MemcardFileMenu *state) {
    McFile *dst;
    McFile *src;
    u32 card;

    if (state->card != -1 && state->cursor != -1) {
        dst = &memcard_files[state->card][state->cursor];
    } else {
        dst = NULL;
    }
    if (state->mark_card != -1 && state->mark_index != -1) {
        src = &memcard_files[state->mark_card][state->mark_index];
    } else {
        src = NULL;
    }
    state->card = state->mark_card;
    state->cursor = 0;
    state->mark_card = -1;
    state->mark_index = -1;
    state->state = 3;

    if (memcard_menu_buffer != NULL) {
        alloc_free_to_heap(__OSCurrHeap, memcard_menu_buffer, "memcard.c", MC_LINE(0x3291));
        memcard_menu_buffer = NULL;
    }

    if ((s32)memcard_succeeded == 0) {
        OSReport("result_code: %d\n", memcard_last_result);
        if (memcard_last_result == -123) {
            memcard_clear_file_list(state->card);
            state->listed_cards &= ~(1 << state->card);
            if (state->card == 0) {
                state->card_present[0] = 0;
            }
            if (state->card == 1) {
                state->card_present[1] = 0;
            }
        }
        return;
    }

    switch (state->action) {
    case 1:
        memcard_finish_file_save((void *)state, (void *)dst, (void *)src);
        break;
    case 2:
        break;
    case 4:
        memcard_add_copied_file((void *)state, (void *)dst, (void *)src);
        break;
    case 8:
        memcard_remove_file_entry((uintptr_t)state, (void *)dst, (void *)src);
        break;
    }

    state->sort_request = state->sort = card = 0;
    if ((s32)state->sort != 1) {
        memcard_sort_files_by_type(state);
        return;
    }

    for (; (s32)card < 2; card++) {
        memcard_sort_slot_files_by_time(memcard_files[card], memcard_file_keys[card]);
    }
}
#undef memcard_file_keys

/* VIEWS */
// memcard_finish_file_save: empty in retail (single blr).

void memcard_finish_file_save(void *unused0, void *unused1, void *unused2) {
}

void memcard_add_copied_file(void *menu, McFile *file, McFile *src) {
	u32 val;

	file->type = memcard_saved_file_type;
	file->size = memcard_saved_file_size;
	file->time = memcard_saved_file_time;
	strncpy(file->name, (const char *)memcard_saved_file_name, 0x20);

	if (file->type == 2) {
		val = 0x3EA8;
	} else if (4 == file->type) {
		val = memcard_parse_hex((u8 *)file->name, 5);
	} else if (file->type == 5) {
		val = memcard_parse_hex((u8 *)file->name, 8);
	}

	if ((file->info) != 0) {
		alloc_free_to_heap(__OSCurrHeap, file->info, "memcard.c", MC_LINE(0x32E5));
		file->info = 0;
	}
	file->info = (void *)alloc_zeroed_from_heap(__OSCurrHeap, val, "memcard.c", MC_LINE(0x32E8));
	if (src->info != 0) {
		mem_util_copy((void *)file->info, (void *)src->info, val);
	}
}


/* VIEWS */
void memcard_remove_file_entry(uintptr_t menu, McFile *file, void *unused2) {
    int i;
    int idx;
    int which;

    if (file->info != 0) {
        alloc_free_to_heap(__OSCurrHeap, file->info, (void *)"memcard.c", MC_LINE(0x32F8));
        file->info = 0;
    }
    for (i = 0; i < 127; i++) {
        if (&memcard_files[0][i] == file) {
            idx = i;
            which = 0;
            break;
        }
        if (&memcard_files[1][i] == file) {
            idx = i;
            which = 1;
            break;
        }
    }
    for (i = idx; i < 126; i++) {
        memcard_files[which][i] =
            memcard_files[which][i + 1];
    }
    mem_util_set(&memcard_files[which][126], 0, sizeof(McFile));
}

/* VIEWS */
static inline u32 memcard_get_rgb5a3_alpha(s16 texel) { return (texel >> 12) & 7; }

/* Rescales an RGB5A3 tiled texture of w x h texels by scale (box filter). */

void *memcard_scale_texture(void *src, u32 h, u32 w, f32 scale) {
    u8 *linear_image;
    u8 *q;
    u32 c;
    u32 y;
    u32 *red;
    u32 *green;
    u32 n;
    u32 *blue;
    u32 by;
    u32 bx;
    u32 r;
    u32 x;
    u32 j;
    u32 k;
    u32 *alpha;
    u32 a;
    u8 *out;
    u32 i;
    u32 idx;
    u32 nh;
    u16 px;
    u8 *dst;
    u32 g;
    u32 b;
    u32 nw;
    u32 row;
    u32 size;
    u32 sr;
    u32 sg;
    u8 *p;
    u32 sb;
    u32 sa;

    n = h * w;
    size = scale * (scale * n);
    out = alloc_from_heap(__OSCurrHeap, size * 2, (void *)"memcard.c", MC_LINE(0x3328));
    linear_image = alloc_from_heap(__OSCurrHeap, size * 2, (void *)"memcard.c", MC_LINE(0x3329));
    red = alloc_from_heap(__OSCurrHeap, n * 4, (void *)"memcard.c", MC_LINE(0x332B));
    green = alloc_from_heap(__OSCurrHeap, n * 4, (void *)"memcard.c", MC_LINE(0x332C));
    blue = alloc_from_heap(__OSCurrHeap, n * 4, (void *)"memcard.c", MC_LINE(0x332D));
    alpha = alloc_from_heap(__OSCurrHeap, n * 4, (void *)"memcard.c", MC_LINE(0x332E));

    dst = linear_image;
    p = src;
    for (by = 0; by < h / 4; by++) {
        for (bx = 0; bx < w / 4; bx++) {
            for (k = 0; k < 16; k++) {
                memcpy(&px, p, 2);
                p += 2;
                c = px;
                if (c & 0x8000) {
                    row = by * 4 + k / 4;
                    idx = bx * 4 + k % 4 + row * w;
                    alpha[idx] = 255;
                    red[idx] = ((c & 0x7C00) >> 10) * 255 / 31;
                    green[idx] = ((c >> 5) & 0x1F) * 255 / 31;
                    blue[idx] = (c & 0x1F) * 255 / 31;
                } else {
                    row = by * 4 + k / 4;
                    idx = bx * 4 + k % 4 + row * w;
                    alpha[idx] = memcard_get_rgb5a3_alpha(c) * 255 / 7;
                    red[idx] = ((c & 0xF00) >> 8) * 255 / 15;
                    green[idx] = ((c & 0xF0) >> 4) * 255 / 15;
                    blue[idx] = (c & 0xF) * 255 / 15;
                }
            }
        }
    }

    for (y = 0; y < h * scale; y++) {
        for (x = 0; x < w * scale; x++) {
            sa = 0;
            sb = 0;
            sg = 0;
            sr = 0;
            for (j = 0; j < 1.0f / scale; j++) {
                for (i = 0; i < 1.0f / scale; i++) {
                    idx = ((u32)(y / scale) + j) * w + (i + (u32)(x / scale));
                    sr += red[idx];
                    sg += green[idx];
                    sb += blue[idx];
                    sa += alpha[idx];
                }
            }
            r = sr * (scale * scale);
            g = sg * (scale * scale);
            b = sb * (scale * scale);
            a = sa * (scale * scale);
            c = (((r >> 4) & 0xF) << 8) | (((g >> 4) & 0xF) << 4) | ((b >> 4) & 0xF) | (((a >> 5) & 7) << 12);
            if (a >= 0xE0) {
                c = (((r >> 3) & 0x1F) << 10) | (((g >> 3) & 0x1F) << 5) | ((b >> 3) & 0x1F) | 0x8000;
            }
            px = c;
            memcpy(dst, &px, 2);
            dst += 2;
        }
    }

    nw = w * scale;
    nh = h * scale;
    q = out;
    for (by = 0; by < nh; by += 4) {
        for (bx = 0; bx < nw; bx += 4) {
            p = linear_image + (by * nw + bx) * 2;
            memcpy(q, p, 8);
            p = linear_image + ((by + 1) * nw + bx) * 2;
            memcpy(q + 8, p, 8);
            p = linear_image + ((by + 2) * nw + bx) * 2;
            memcpy(q + 16, p, 8);
            p = linear_image + ((by + 3) * nw + bx) * 2;
            memcpy(q + 24, p, 8);
            q += 32;
        }
    }

    alloc_free_to_heap(__OSCurrHeap, alpha, (void *)"memcard.c", MC_LINE(0x3380));
    alloc_free_to_heap(__OSCurrHeap, blue, (void *)"memcard.c", MC_LINE(0x3381));
    alloc_free_to_heap(__OSCurrHeap, green, (void *)"memcard.c", MC_LINE(0x3382));
    alloc_free_to_heap(__OSCurrHeap, red, (void *)"memcard.c", MC_LINE(0x3383));
    alloc_free_to_heap(__OSCurrHeap, linear_image, (void *)"memcard.c", MC_LINE(0x3385));
    return out;
}

/* VIEWS */
void memcard_blit_texture(void *base0, u32 stride0, u32 dst_height, void *base1,
                u32 stride1, u32 height, u32 dst_x, u32 y) {
    s32 i;
    u32 size;
    u32 end;
    u32 p;

    i = y >> 2;
    size = (stride1 & 0x7FFFFFF) << 3;
    end = y + height;
    p = y;
    while (p < end) {
        mem_util_copy((void *)((u8 *)base0 + (((dst_x + i * stride0) & 0x7FFFFFF) << 3)),
                    (void *)((u8 *)base1 + (((i * stride1) & 0x7FFFFFF) << 3)),
                    size);
        i++;
        p += 4;
    }
}

void memcard_init_game_save(void) {
    memcard_game_save_started[0] = 0;
    memcard_game_save_warning_shown = 0;
    memcard_store_race_settings();
    memcard_game_save_delay_frames = 3;
    memcard_game_save_cancelled[0] = 0;
}

/* VIEWS */

static inline const char *memcard_get_caption_at_offset(u32 off) {
    u8 *address = (u8 *)&memcard_captions;
    address += main_language << 2;
    return *(const char **)(address + off);
}

#define STR(off) memcard_get_caption_at_offset(VERSION_SELECT(off, (off) + 0x78, MC_ROW_JPN((off) / 0x18) * 0x18))

s32 memcard_update_game_save(void) {
    f32 scale_or_phase;
    SaveRaceSelect *settings;
    u8 *serialized_data;
    struct { char text[256]; } comment;
    FontDrawPacket packet;
    MemcardRequest request;
    OSCalendarTime calendar;
    struct { char text[32]; } date;

    s32 condition_result;
    s32 y;
    f32 width;
    f32 x;

    if (memcard_game_save_cancelled[0] != 0) return 0;
    if (memcard_game_save_warning_shown != 0) {
        font_set_furigana_markup(1);
        font_set_furigana_offset_y(1.5f);
        font_begin_text_bounds();
        font_reset();
#if VERSION != VERSION_JPN
        if ((s32)main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
            font_enable_flags(0x80000000);
        }
#endif
        font_enable_shadow();
        font_set_spacing(0.0f, 8.0f);
        scale_or_phase = 0.7f;
        font_set_scale(scale_or_phase, scale_or_phase);
        font_set_z(0.02f);
        font_set_align(9);
        font_set_pos(320.0f, 240.0f);
        font_printf(STR(0x978));
        {
        font_draw_window_at_z((GXColor){0xFF, 0xFF, 0xFF, 0xFF}, 0.0201f, 40.0f);
        }
        font_set_furigana_markup(0);
        font_set_furigana_offset_y(0.0f);
        if (memcard_slots[0].probe_result != -3 && ((pad_buttons[0].pressed.buttons >> 8) & 1)) {
            memcard_game_save_warning_shown = 0;
        } else if ((pad_buttons[0].pressed.buttons >> 9) & 1) {
            memcard_game_save_warning_shown = 0;
            memcard_last_result = -125;
            memcard_game_save_cancelled[0] = 1;
            return 0;
        }
        return 1;
    }
    if (memcard_slots[0].probe_result == -3) {
        if (!is_game_progress_dirty()) return 0;
        if (memcard_game_slot == -1) {
            condition_result = 0;
        } else if (memcard_slots[memcard_game_slot].has_game_card_serial == 0) {
            condition_result = 0;
        } else {
            condition_result = 1;
        }
        if (!condition_result) return 0;
        if (memcard_last_result == -123) {
            memcard_game_save_warning_shown = 0;
            return 0;
        }
        memcard_game_save_warning_shown = 1;
        return 1;
    }
    if (memcard_game_save_started[0] == 0) {
        if (sync_game_progress_save()) {
            settings = memcard_race_settings;
            serialized_data = settings->balance;
            mem_util_copy(serialized_data, race_select.balance, 4);
            mem_util_copy(serialized_data + 4, &race_select.cup, 6);
            mem_util_copy(serialized_data + 10, race_select.players, 128);
            strncpy((void *)comment.text, (void *)memcard_slots[memcard_game_slot].game_comment, 32);
            OSTicksToCalendarTime(OSGetTime(), &calendar);
            sprintf(date.text, (const char *)"%02d/%02d/%02d ",
                calendar.year % 100, calendar.mon + 1, calendar.mday);
            strncpy((void *)comment.text, (void *)date.text, 8);
            memset(&request, 0, sizeof(request));
            request.flags = 4;
            request.file_type = 1;
            request.flags |= 0x2000;
            request.buffer = &memcard_game_data;
            request.comment = comment.text;
            memcard_start_request(0, 0, &request);
        }
        memcard_game_save_started[0] = 1;
        return 1;
    }
    condition_result = memcard_is_request_running(memcard_slots);
    if (!condition_result) {
        memcard_game_save_delay_frames = 3;
        return 0;
    }
    if (memcard_slots[0].submode == MEMCARD_SM_FORMAT_QUERY || memcard_slots[1].submode == MEMCARD_SM_FORMAT_QUERY) {
        memcard_game_save_delay_frames = 3;
        return 0;
    }
    if (memcard_game_save_delay_frames != 0) {
        memcard_game_save_delay_frames--;
        return 0;
    }
    if (mode_current == MD_STORY) y = 360;
    else if (mode_current == MD_CUSTOMIZE) y = 380;
    else y = 420;
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(560);
    scale_or_phase = (game_total_frame_count % 40) / 40.0f;
    packet = sprite_default_packet;
    packet.image = 1;
    packet.x = 580.0f;
    packet.y = y;
    packet.scale_x = 1.0f;
    packet.scale_y = 1.0f;
    packet.z = 0.05f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    {
    packet.image = 10;
    packet.x = 565.0f;
    packet.y = (y + 20);
    packet.scale_x = 0.7f;
    packet.scale_y = 0.5f;
    packet.color = (GXColor){127.0f * scale_or_phase, 127.0f * scale_or_phase, 0xFF, 0x00};
    packet.color_add = (GXColor){127.0f * scale_or_phase, 0xFF, 0xFF, 0x00};
    packet.vertex_callback = (FontVertexCallback)sprite_two_color_callback;
    packet.z = 0.05f;
    SprToBuf(&packet);
    }
    scale_or_phase += 0.2;
    if (scale_or_phase > 1.0f) scale_or_phase -= 1.0f;

    packet = sprite_default_packet;
    {
    packet.image = 9;
    packet.x = 555.0f;
    packet.y = (y + 20);
    packet.scale_x = 0.4f;
    packet.scale_y = 0.5f;
    packet.color = (GXColor){127.0f * scale_or_phase, 127.0f * scale_or_phase, 0xFF, 0x00};
    packet.color_add = (GXColor){127.0f * scale_or_phase, 0xFF, 0xFF, 0x00};
    packet.vertex_callback = (FontVertexCallback)sprite_two_color_callback;
    packet.alpha = 0.8f;
    packet.z = 0.05f;
    SprToBuf(&packet);
    }
    scale_or_phase += 0.2;
    if (scale_or_phase > 1.0f) scale_or_phase -= 1.0f;

    packet = sprite_default_packet;
    {
    packet.image = 9;
    packet.x = 545.0f;
    packet.y = (y + 20);
    packet.scale_x = 0.4f;
    packet.scale_y = 0.5f;
    packet.color = (GXColor){127.0f * scale_or_phase, 127.0f * scale_or_phase, 0xFF, 0x00};
    packet.color_add = (GXColor){127.0f * scale_or_phase, 0xFF, 0xFF, 0x00};
    packet.vertex_callback = (FontVertexCallback)sprite_two_color_callback;
    packet.alpha = 0.5f;
    packet.z = 0.05f;
    SprToBuf(&packet);
    }
    scale_or_phase += 0.2;
    if (scale_or_phase > 1.0f) scale_or_phase -= 1.0f;

    packet = sprite_default_packet;
    {
    packet.image = 9;
    packet.x = 535.0f;
    packet.y = (y + 20);
    packet.scale_x = 0.4f;
    packet.scale_y = 0.5f;
    packet.color = (GXColor){127.0f * scale_or_phase, 127.0f * scale_or_phase, 0xFF, 0x00};
    packet.color_add = (GXColor){127.0f * scale_or_phase, 0xFF, 0xFF, 0x00};
    packet.vertex_callback = (FontVertexCallback)sprite_two_color_callback;
    packet.alpha = 0.2f;
    packet.z = 0.05f;
    SprToBuf(&packet);
    }

    if ((game_total_frame_count & 63) < 48) {
        font_reset();
#if VERSION != VERSION_JPN
        if ((s32)main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
            font_enable_flags(0x80000000);
        }
#endif
        font_set_align(18);
        font_set_pos(577.0f, (y + 18));
        scale_or_phase = 0.7f;
        font_set_scale(scale_or_phase, scale_or_phase);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        font_set_spacing(-2.0f, 0.0f);
#if VERSION != VERSION_JPN
        if ((s32)main_language != LANGUAGE_JAPANESE) font_set_spacing(-1.0f, 0.0f);
#endif
        font_set_z(0.05f);
        font_printf(STR(0x900));
    }
    packet = sprite_default_packet;
    packet.image = 18;
    packet.x = 570.0f;
    packet.y = (y + 18);
    packet.flags = 10;
    packet.color = (GXColor){0x00, 0x00, 0x00, 0xFF};
    packet.alpha = 0.5f;
    sprite_draw_nine_slice(&packet, 120.0f, 50.0f, 2.0f, 2.0f);

    packet = sprite_default_packet;
    packet.image = 5;
    packet.x = 510.0f;
    packet.y = (y + 18);
    packet.flags = 11;
    packet.color = (GXColor){0x00, 0x00, 0x00, 0xFF};
    packet.scale_x *= 24.0f / bitmap_get_image_width(5);
    packet.scale_y *= 50.0f / bitmap_get_image_height(packet.image);
    packet.alpha = 0.5f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 5;
    packet.x = 654.0f;
    packet.y = (y + 18);
    packet.flags = 9;
    packet.rotation_z = (s16)-32768;
    packet.color = (GXColor){0x00, 0x00, 0x00, 0xFF};
    packet.scale_x *= 24.0f / bitmap_get_image_width(5);
    packet.scale_y *= 50.0f / bitmap_get_image_height(packet.image);
    packet.alpha = 0.5f;
    SprToBuf(&packet);
    sprite_restore_wide_anchor();
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(320);

    packet = sprite_default_packet;
    packet.image = 18;
    packet.x = 320.0f;
    packet.y = (y + 18);
    packet.flags = 10;
    packet.color = (GXColor){0x00, 0x00, 0x00, 0xFF};
    packet.alpha = 0.3f;
    sprite_draw_nine_slice(&packet, 1000.0f, 50.0f, 2.0f, 2.0f);
    font_reset();
#if VERSION != VERSION_JPN
    if ((s32)main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
    }
#endif
    font_set_align(8);
    scale_or_phase = 0.75f;
    font_set_scale(scale_or_phase, scale_or_phase);
    font_set_z(0.11f);
    {
    font_set_color((u32 *)&(GXColor){0xFF, 0xFF, 0x00, 0xFF});
    }
    width = font_get_max_width(STR(0x8E8));
    width += 30.0f;
    x = -width + (width - (game_frame_count % (u32)width));
    while (x < 640.0f) {
        font_set_pos(x, (y + 18));
        font_printf(((const char **)&memcard_captions)[main_language + MC_ROW(95) * 6]);
        x += width;
    }
    sprite_restore_wide_anchor();
    return 0;
}

#undef REL_MAIN_REL_DRIVER_H
#undef REL_MAIN_REL_GLOBALS_H
#undef STR

// Sets the save block's defaults: clears it, then copies in the game's controller options, the button settings

// after pad_reset_configs has put the stock ones back.

void memcard_reset_game_data(void) {
    static s16 memcard_default_car_ids[4] = {6, 2, 5, 4};
    RaceSelectPlayer *entry;
    u8 *bytes;
    s16 *src;
    s32 i;

    mem_util_set(&memcard_game_data, 0, 0x59E0);
    memcard_race_settings = (SaveRaceSelect *)memcard_game_data.race_settings;
    /* retail stores halfwords at 0x0, 0x6, 0x1A0 and 0x5520 (sth), though symbols.txt types memcard_game_data as
     * byte data */
    memcard_game_data.card_serial_0 = 0;
    memcard_game_data.card_serial_16 = 0;
    memcard_game_data.card_serial_32 = 0;
    memcard_game_data.card_serial_48 = 0;
    memcard_game_data.rumble_mask = 0xF;
    mem_util_copy(memcard_game_data.cal_gate, pad_main_stick_gates, 0x40);
    mem_util_copy(memcard_game_data.cal_stick_dead, pad_main_stick_dead_zones, 0x8);
    mem_util_copy(memcard_game_data.cal_wheel_max, pad_axis_max_ranges, 0x8);
    mem_util_copy(memcard_game_data.cal_wheel_dead, pad_axis_dead_zones, 0x8);
    memcard_game_data.screen_mode = VERSION_SELECT(screen_get_mode(), screen_get_mode(), 0);
    pad_reset_configs();
    mem_util_copy(memcard_game_data.pad_cfg, pad_configs, 0x150);
    mem_util_copy(memcard_game_data.wheel_steering_settings, pad_wheel_steering_settings, 0x4);

    bytes = memcard_race_settings->balance;
    for (i = 0; i < 4; i++) {
        bytes[i] = 50;
    }
    entry = memcard_race_settings->players;
    src = memcard_default_car_ids;
    for (i = 0; i < 4; i++, src++) {
        entry[i].car = *src;
        entry[i].color_bit = 1;
    }
}

// Apply the loaded game data: rumble, calibration, pads, screen mode, race settings, progress.

void memcard_apply_game_data(void) {
    SaveRaceSelect *settings;
    u8 *src;

    RumbleSetEnableMask(memcard_game_data.rumble_mask);
    mem_util_copy(pad_main_stick_gates, memcard_game_data.cal_gate, 0x40);
    mem_util_copy(pad_main_stick_dead_zones, memcard_game_data.cal_stick_dead, 0x8);
    mem_util_copy(pad_axis_max_ranges, memcard_game_data.cal_wheel_max, 0x8);
    mem_util_copy(pad_axis_dead_zones, memcard_game_data.cal_wheel_dead, 0x8);
    mem_util_copy(pad_configs, memcard_game_data.pad_cfg, 0x150);
    mem_util_copy(pad_wheel_steering_settings, memcard_game_data.wheel_steering_settings, 0x4);

    screen_set_mode(memcard_game_data.screen_mode <= 1 ? memcard_game_data.screen_mode : 1);

    settings = memcard_race_settings;
    src = settings->balance;
    mem_util_copy((void *)race_select.balance, (void *)src, 0x4);
    mem_util_copy((void *)&race_select.cup, (void *)(src + 0x4), 0x6);
    mem_util_copy((void *)race_select.players, (void *)(src + 0xA), 0x80);

    if ((u32)(src + 0x8A -
              memcard_race_settings->balance) != 0x8A) {
        OSPanic((void *)"memcard.c", MC_LINE(0x3532), (void *)"OKASII by tokieda\n");
    }
    load_game_progress_from_save();
}

u32 memcard_make_timestamp(void) {
    TimeParts parts;
    u64 time;
    u32 result;

    time = OSGetTime();
    OSTicksToCalendarTime(time, (OSCalendarTime *)&parts);
    result = (parts.min & 0x3F) + ((parts.hour & 0x1F) << 6);
    result += (parts.mday & 0x1F) << 11;
    result += (parts.mon & 0x0F) << 16;
    result += ((parts.year - 0x7D3) & 0x3F) << 20;
    return result;
}

// Copy balance, cup and players of race_select into the race settings.

void memcard_store_race_settings(void) {
    u8 *serialized_data = memcard_race_settings->balance;

    mem_util_copy((void *)serialized_data, (void *)race_select.balance, 4);
    mem_util_copy((void *)(serialized_data + 4), (void *)&race_select.cup, 6);
    mem_util_copy((void *)(serialized_data + 0xA), (void *)race_select.players, 0x80);

    if ((u32)(serialized_data + 0x8A -
              memcard_race_settings->balance) != 0x8A) {
        OSPanic((void *)"memcard.c", MC_LINE(0x3578), (void *)"OKASII by tokieda\n");
    }
}

// Unmount the memory card, repair its save-file names, and release its work area.

void memcard_recover_tmp_file(void) {
    CARDFileInfo_L_C3378 fileInfo;
    char file_name[32];
    char old_name[32];
    s32 chan;
    uintptr_t workArea;
    s32 res;

    if (memcard_saving_file_name[0] == 0) {
        return;
    }

    chan = memcard_last_slot;
    workArea = (uintptr_t)alloc_zeroed_from_heap(__OSCurrHeap, 0xA000, "memcard.c", MC_LINE(0x3594));

    do {
        res = ((s32)CARDGetResultCode(chan));
    } while (res == -1);

    do {
        res = CARDUnmount(chan);
    } while (res == -1);

    do {
        res = ((int)CARDMount(chan, (void *)workArea, 0));
    } while (res == -1);

    if (res != 0) {
        if (workArea != 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)workArea, "memcard.c", MC_LINE(0x35ab));
        }
        memcard_saving_file_name[0] = 0;
        return;
    }

    strcpy(file_name, (const char *)memcard_saving_file_name);
    strcat(file_name, ".000");

    do {
        res = CARDOpen(chan, (const char *)file_name, (CARDFileInfo *)&fileInfo);
    } while (res == -1);

    if (res != 0) {
        do {
            res = CARDUnmount(chan);
        } while (res == -1);

        if (workArea != 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)workArea, "memcard.c", MC_LINE(0x35c2));
        }
        memcard_saving_file_name[0] = 0;
        return;
    }

    strcpy(file_name, (const char *)memcard_saving_file_name);
    strcat(file_name, ".dat");

    do {
        res = CARDOpen(chan, (const char *)file_name, (CARDFileInfo *)&fileInfo);
    } while (res == -1);

    if (res == 0) {
        strcpy(file_name, (const char *)memcard_saving_file_name);
        strcat(file_name, ".000");

        while (CARDDelete(chan, file_name) == -1) {
        }
    } else if (res == -4) {
        strcpy(old_name, (const char *)memcard_saving_file_name);
        strcat(old_name, ".000");

        while (CARDRename(chan, old_name, file_name) == -1) {
        }
    }

    do {
        res = CARDUnmount(chan);
    } while (res == -1);

    if (workArea != 0) {
        alloc_free_to_heap(__OSCurrHeap, (void *)workArea, "memcard.c", MC_LINE(0x35ef));
    }
    memcard_saving_file_name[0] = 0;
}
