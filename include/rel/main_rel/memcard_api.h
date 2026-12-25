#ifndef REL_MAIN_REL_MEMCARD_API_H
#define REL_MAIN_REL_MEMCARD_API_H

#include "game/memcard_request.h"
#include "types.h"

void memcard_init(void);
void memcard_update(void);
void memcard_draw(void);
u8 memcard_get_busy_slots(void);
s32 memcard_get_result(void);
s32 memcard_get_probe_result(u32 chan);
int memcard_has_succeeded(void);
void memcard_make_file_comment(s32 file_type, char *comment);
void memcard_set_game_comment(void *comment);
s32 memcard_is_writing(void);
int memcard_is_card_inserted(s32 index);
s32 memcard_is_card_available(s32 index);
s32 memcard_has_error(void);
void memcard_forget_game_card(void);
int memcard_get_game_card_serial(s64 *serial);
u32 memcard_get_save_timestamp(void);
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
void memcard_request_file_list(s32 index, s32 flags);
void memcard_draw_scroll_bar(s32 x, s32 y, f32 z, f32 width, f32 height, f32 scroll_ratio, f32 visible_ratio);
void memcard_init_game_save(void);
s32 memcard_update_game_save(void);
void memcard_reset_game_data(void);
void memcard_apply_game_data(void);
u32 memcard_make_timestamp(void);
void memcard_recover_tmp_file(void);
void memcard_start_request(u8 mode, u8 slot, MemcardRequest *param);

extern s32 memcard_enabled;

#endif
