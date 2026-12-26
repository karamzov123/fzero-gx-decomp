#ifndef REL_MAIN_REL_REPLAY_API_H
#define REL_MAIN_REL_REPLAY_API_H

#include "game/pad_state.h"
#include "game/replay_state.h"
#include "types.h"

void replay_alloc(void);
void replay_free(void);
void replay_set_mode(u32 mode);
void replay_start(void);
void replay_pause(void);
void replay_resume(void);
s32 replay_is_playing(void);
s32 replay_is_recording(void);
void replay_init_recording(void);
void replay_add_goal_events(void);
void replay_init_playback(void);
void replay_pack(void);
void replay_write_bits(u8 *bits, u32 *position, u32 value, u32 count, u32 limit);
void replay_write_f32(u8 *out, u32 *pos, u32 limit, f32 value);
u32 replay_get_frame(void);
u32 replay_get_total_frames(void);
void replay_unpack_header(u8 *stream, u8 *course_id, u8 *cars, u8 *human_count, u8 *race_mode, u8 *class_id, u8 *racer_count,
    u8 *has_records, u8 *part_ids);
u8 replay_can_be_saved(void);
void replay_set_input_end(u16 value);
void replay_set_random_seed(u32 value);
u32 replay_pick_random_seed(void);
void replay_update_input(PadControl *inputs, u8 *out, u8 *mask);
void ReplayInfoEncode(ReplayState *state);
void ReplayInfoDecode(ReplayState *state);

u32 replay_read_bits(u8 *stream, u32 *bit_pos, u32 count);

#endif
